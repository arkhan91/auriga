// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91

/***************************************************************************************
File name     : core.sv
Project       : Auriga
Language      : SystemVerilog
Description   : Auriga RISC-V core: configurable RV32I/RV32E base with optional Zicsr,
                Zicntr, M (or Zmmul), Xauriga and machine interrupts; machine mode,
                five-stage pipeline (fetch, decode, execute, memory, writeback).
                - Operand forwarding and load-use hazard detection.
                - Optional dynamic branch prediction (BTB with 2-bit counters), checked
                  in execute.
                - Without Zicsr (the smallest profile) there are no CSRs or trap return;
                  ECALL, EBREAK and illegal instructions stop the core in the debug halt
                  state at the faulting PC. With Zicsr they are machine-mode traps.
                - Hardware performance monitors, halt/resume debug interface and an
                  optional retirement trace port.
                - WFI sleeps until an enabled interrupt is pending or the debugger
                  halts the core; sleep_o lets the clock controller stop clk_i.
                - Separate instruction and data request/grant ports; no memory or
                  cache inside the core.
                PROFILE selects a preset (see core_pkg); every knob below is an integer
                where -1 (CFG_AUTO) takes the preset value and 0, 1, .. override it.
***************************************************************************************/

import core_pkg::*; // Import package containing core-specific types and constants.

module core #(
    parameter int          PROFILE        = PROFILE_FULL,
    parameter int          RV32E_EN       = 0,             // 1: 16 registers (RV32E)
    parameter int          ZICSR_EN       = CFG_AUTO,      // CSRs, MRET and software traps
    parameter int          ZICNTR_EN      = CFG_AUTO,      // mcycle, minstret and aliases
    parameter int          IRQ_EN         = CFG_AUTO,      // machine interrupts (needs Zicsr)
    parameter int          M_LEVEL        = CFG_AUTO,      // 0 none, 1 Zmmul, 2 full M
    parameter int          MULDIV_STYLE   = CFG_AUTO,      // 1 single-cycle, 0 serial (32 iterations),
                                                           // 2 DSP multiply + serial divide (FPGA)
    parameter int          XAURIGA_EN     = CFG_AUTO,      // custom-0 operations
    parameter int          HPM_COUNTERS   = CFG_AUTO,      // mhpmcounter3..(2+n), 0..29 (needs Zicsr)
    parameter int          REGFILE_RESET  = CFG_AUTO,      // clear the register file on reset
    parameter int          BTB_ENTRIES    = CFG_AUTO,      // branch predictor size: 0 none, or a power of two 2..256
    parameter logic [31:0] TRAP_ADDR      = 32'h0000_0000, // mtvec reset value: the trap handler address
    parameter logic [31:0] BOOT_ADDR      = 32'h0000_0000, // First instruction address after reset (word aligned)
    parameter logic [31:0] HART_ID        = 32'h0000_0000, // Value of mhartid
    parameter bit          TRACE_EN       = 1'b0           // Implement the retirement trace port
)(
    input  logic         clk_i,
    input  logic         arst_ni,
    input  logic         debug_halt_req_i,
    input  logic         debug_resume_i,
    input  logic [31:0]  debug_resume_pc_i,
    input  logic         debug_step_i,          // Resume executes exactly one instruction, then halts
    input  logic         debug_ebreakm_i,       // EBREAK halts into debug instead of trapping
    input  logic         debug_fetch_busy_i,
    output logic         debug_halted_o,
    output logic [31:0]  debug_pc_o,
    input  logic         debug_gpr_we_i,
    input  logic [4:0]   debug_gpr_addr_i,
    input  logic [31:0]  debug_gpr_wdata_i,
    output logic [31:0]  debug_gpr_rdata_o,
    // CSR access while halted: a read probe (req only) returns the value and whether
    // the CSR exists; a write is a one-cycle req with we set (CSRRW semantics).
    input  logic         debug_csr_req_i,
    input  logic         debug_csr_we_i,
    input  logic [11:0]  debug_csr_addr_i,
    input  logic [31:0]  debug_csr_wdata_i,
    output logic [31:0]  debug_csr_rdata_o,
    output logic         debug_csr_exists_o,
    // Machine interrupt requests (level, active high)
    input  logic         irq_external_i,
    input  logic         irq_timer_i,
    input  logic         irq_software_i,
    // Instruction Memory Interface
    output logic         inst_req_o,
    input  logic         inst_grnt_i,
    output logic [31:0]  inst_addr_o,
    input  logic [31:0]  inst_data_i,
    input  logic         inst_valid_i,

    // Data Memory Interface
    output logic         data_mem_req_o,
    input  logic         data_mem_grnt_i,
    output logic [31:0]  data_mem_addr_o,
    input  logic [31:0]  data_mem_rdata_i,
    output logic [31:0]  data_mem_wdata_o,
    output logic [3:0]   data_mem_wstrb_o,
    output logic         data_mem_valid_o,
    output logic         data_mem_ren_o,
    output logic         data_mem_wen_o,

    // Retirement trace (all zero when TRACE_EN = 0)
    output trace_t       trace_o,

    // Asleep in WFI with the pipeline drained: clk_i may be stopped until sleep_o
    // falls. sleep_o falls without a clock when a wake-up event arrives.
    output logic         sleep_o
);

    // ------------------------------------------------------------------
    // Resolved configuration: explicit knob, else the PROFILE preset (core_pkg).
    // ------------------------------------------------------------------
    localparam bit          CFG_ZICSR   = cfg_zicsr(ZICSR_EN, PROFILE) != 0;
    localparam bit          CFG_ZICNTR  = cfg_zicntr(ZICNTR_EN, PROFILE) != 0;
    localparam bit          CFG_IRQ     = cfg_irq(IRQ_EN, PROFILE) != 0;
    localparam int unsigned CFG_M_LEVEL = cfg_m_level(M_LEVEL, PROFILE);
    localparam int unsigned CFG_STYLE   = cfg_muldiv_style(MULDIV_STYLE, PROFILE);
    localparam bit          CFG_XAURIGA = cfg_xauriga(XAURIGA_EN, PROFILE) != 0;
    localparam int unsigned CFG_HPM     = cfg_hpm(HPM_COUNTERS, PROFILE);
    localparam bit          CFG_REGRST  = cfg_regfile_reset(REGFILE_RESET, PROFILE) != 0;
    localparam int unsigned CFG_BTB     = cfg_btb_entries(BTB_ENTRIES, PROFILE);
    localparam bit          CFG_RV32E   = RV32E_EN != 0;

    if (PROFILE < PROFILE_SMALLEST || PROFILE > PROFILE_FULL) begin : gen_bad_profile
        $error("core: PROFILE must be 0 (smallest) .. 4 (full)");
    end
    if (CFG_M_LEVEL > 2 || CFG_HPM > HPM_MAX_COUNTERS) begin : gen_bad_range
        $error("core: M_LEVEL must be 0..2 and HPM_COUNTERS 0..%0d", HPM_MAX_COUNTERS);
    end
    if (CFG_STYLE > 2) begin : gen_bad_style
        $error("core: MULDIV_STYLE must be 0 (serial), 1 (single-cycle) or 2 (DSP + serial)");
    end
    if (CFG_BTB == 1 || CFG_BTB > BTB_MAX_ENTRIES || (CFG_BTB & (CFG_BTB - 1)) != 0) begin : gen_bad_btb
        $error("core: BTB_ENTRIES must be 0 or a power of two from 2 to %0d", BTB_MAX_ENTRIES);
    end
    if (!CFG_ZICSR && (CFG_IRQ || CFG_ZICNTR || CFG_HPM != 0)) begin : gen_bad_zicsr
        $error("core: interrupts, Zicntr and performance counters need Zicsr");
    end
    if (TRAP_ADDR[1:0] != 2'b00) begin : gen_bad_trap_addr
        $error("core: TRAP_ADDR must be word aligned");
    end

    // Pipeline Registers and Control Signals
    logic [31:0] pc_fetch, pc_dec;
    logic [31:0] instruction_pc;
    logic [31:0] instruction;
    logic [31:0] instruction_dec;    // Encoding of the instruction in R1
    logic        instruction_valid;

    // Pipeline control
    logic        pipeline_stall;     // Global freeze (memory wait, M-extension busy, debug halt)
    logic        load_use_stall;     // Front-end hold with a bubble into the decode register
    logic        fetch_stall;
    logic        memory_stall;
    logic        branch_redirect;    // Execute found fetch on the wrong path
    logic [31:0] redirect_pc;
    prediction_t     prediction_fetch,  // For the address being fetched
                     prediction_instr,  // For the instruction in the fetch register
                     prediction_dec;    // For the instruction in R1
    branch_resolve_t branch_resolve;
    logic        debug_fetch_enable;
    logic        debug_resume_fetch;
    logic        debug_gpr_write_enable;
    logic        debug_stepping;
    logic        fetch_accept;
    logic        debug_csr_active;

    logic [4:0]  rs1_hazard_addr;    // Registers read by the instruction in the fetch register
    logic [4:0]  rs2_hazard_addr;
    logic [31:0] result_memory_stage;// R3 forwarding value: load data for loads, else ALU result

    operands_t operands_dec_q,
               operands_fwd;

    // M-extension busy indicator
    logic mul_busy;

    // Pipeline Registers
    alu_result_t alu_result_exe;
    logic [31:0] alu_result_mem, alu_result_wb;
    logic [31:0] store_data_exe;
    logic [31:0] rd_mem_data;

    core_ctrl_t core_ctrl_dec,
                core_ctrl_exe,
                core_ctrl_mem,
                core_ctrl_wb;

    assign fetch_stall = pipeline_stall | load_use_stall | wfi_hold;
    // Loads forward their data from R3; every other producer forwards its ALU result.
    assign result_memory_stage = core_ctrl_mem.mem_ctrl.mem_sel ? rd_mem_data : alu_result_mem;

    // CSR signals
    logic        csr_en;
    csr_op_t     csr_op;
    logic [11:0] csr_addr;
    logic        csr_write;
    logic [31:0] csr_wdata;
    logic [31:0] csr_rdata;
    logic        csr_illegal;
    logic        exception;          // Synchronous trap raised by the instruction in R1
    exc_cause_t  exc_cause;
    logic [31:0] exc_pc;
    logic [31:0] exc_tval;
    logic        mret;
    logic        retire;             // The instruction in R1 completes
    logic [31:0] trap_vector;
    logic [31:0] csr_mepc;

    // Interrupts and trap redirection. An interrupt preempts the instruction in
    // R1 when it is valid and the pipeline is neither frozen nor being redirected
    // by an older instruction. The preempted instruction is squashed and its address is
    // saved in mepc, so it executes once the handler returns.
    logic        irq_pending;
    logic [4:0]  irq_code;
    logic        irq_take;
    logic        trap_redirect;
    logic        wfi_armed;          // An interrupt is enabled in mie
    logic        wfi_irq_wake;       // An enabled interrupt is pending
    logic        wfi_wake;
    logic        wfi_hold;           // Front end held: nothing follows the WFI into R1
    logic        wfi_sleep_q;        // The WFI has left R1
    logic [31:0] trap_target;
    exc_cause_t  trap_cause;
    logic        exception_to_debug;
    logic        exception_hold;
    // Interrupts are masked while a single step is in flight (dcsr.stepie = 0).
    assign irq_take = irq_pending && core_ctrl_dec.valid &&
                      !pipeline_stall && !branch_redirect && !debug_stepping;
    assign trap_cause = irq_take ? exc_cause_t'(irq_code) : exc_cause;
    assign trap_redirect = exception || irq_take || mret;
    // A halting exception (see below) parks the pc at the faulting instruction.
    assign trap_target = (CFG_ZICSR && !exception_to_debug) ?
                         (mret ? csr_mepc : trap_vector) : exc_pc;

    assign debug_pc_o = pc_fetch;

    // An exception that reaches no handler stops the core in the debug halt state with
    // pc at the faulting instruction until the debugger resumes it. That is every
    // synchronous exception without Zicsr, and EBREAK when the debugger enabled
    // ebreak-to-debug (dcsr.ebreakm). Instructions older than the fault complete; younger
    // ones are squashed and the fetch of the sequential path is dropped.
    logic exception_halt_q;

    assign exception_to_debug = exception && !irq_take &&
                                (!CFG_ZICSR ||
                                 (debug_ebreakm_i && exc_cause == EXC_BREAKPOINT));

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni)
            exception_halt_q <= 1'b0;
        else if (debug_resume_fetch)
            exception_halt_q <= 1'b0;
        else if (exception_to_debug)
            exception_halt_q <= 1'b1;
    end

    assign exception_hold = exception_to_debug || exception_halt_q;

    // WFI. The hart sleeps once the WFI leaves R1: the next instruction waits in the
    // fetch register, bubbles go into R1 and older instructions drain. It wakes when an
    // enabled interrupt is pending (whatever mstatus.MIE) or the debugger asks for a
    // halt or step. With no interrupt enabled in mie nothing could wake it, so WFI is
    // then a no-op.
    assign wfi_wake = wfi_irq_wake || !wfi_armed || debug_halt_req_i || debug_stepping;
    assign wfi_hold = !wfi_wake &&
                      (wfi_sleep_q || (core_ctrl_dec.valid && !branch_redirect &&
                                       core_ctrl_dec.sys_op == SYS_WFI));

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni)
            wfi_sleep_q <= 1'b0;
        else if (!wfi_hold)
            wfi_sleep_q <= 1'b0;
        else if (!pipeline_stall)
            wfi_sleep_q <= 1'b1;
    end

    assign sleep_o = wfi_sleep_q && !wfi_wake && !core_ctrl_exe.valid &&
                     !core_ctrl_mem.valid && !core_ctrl_wb.valid && !trace_o.valid &&
                     !data_mem_req_o && !mul_busy;

    core_debug_control u_core_debug_control (
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .halt_req_i(debug_halt_req_i || exception_hold),
        .resume_i(debug_resume_i),
        .step_i(debug_step_i),
        .fetch_accept_i(fetch_accept),
        .fetch_busy_i(debug_fetch_busy_i),
        .instruction_valid_i(instruction_valid),
        .decode_valid_i(core_ctrl_dec.valid),
        .execute_valid_i(core_ctrl_exe.valid),
        .memory_valid_i(core_ctrl_mem.valid),
        .writeback_valid_i(core_ctrl_wb.valid),
        .memory_req_i(data_mem_req_o),
        .mul_div_busy_i(mul_busy),
        .halted_o(debug_halted_o),
        .fetch_enable_o(debug_fetch_enable),
        .fetch_resume_o(debug_resume_fetch),
        .gpr_write_enable_o(debug_gpr_write_enable),
        .stepping_o(debug_stepping)
    );

    // Branch predictor: looked up with the fetch address, trained from execute.
    if (CFG_BTB > 0) begin : gen_branch_predictor
        core_branch_predictor #(
            .ENTRIES(CFG_BTB)
        ) u_core_branch_predictor (
            .clk_i(clk_i),
            .arst_ni(arst_ni),
            .pc_i(pc_fetch),
            .prediction_o(prediction_fetch),
            .resolve_i(branch_resolve)
        );
    end else begin : gen_no_branch_predictor
        assign prediction_fetch = '0;
    end

    // Fetch Unit
    core_fetch #(
        .BOOT_ADDR(BOOT_ADDR)
    ) u_core_fetch (
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .stall_i(fetch_stall),
        .fetch_enable_i(debug_fetch_enable && !exception_hold),
        .fetch_pending_i(debug_fetch_busy_i && !exception_hold),
        .debug_resume_i(debug_resume_fetch),
        .debug_resume_pc_i(debug_resume_pc_i),
        .inst_req_o(inst_req_o),
        .inst_grnt_i(inst_grnt_i),
        .inst_addr_o(inst_addr_o),
        .inst_data_i(inst_data_i),
        .inst_valid_i(inst_valid_i),
        .flush_i(branch_redirect),
        .exception_i(trap_redirect),
        .branch_i(branch_redirect),
        .pc_next_i(trap_target),
        .branch_pc_i(redirect_pc),
        .prediction_i(prediction_fetch),
        .prediction_o(prediction_instr),
        .instruction_o(instruction),
        .instruction_valid_o(instruction_valid),
        .instruction_pc_o(instruction_pc),
        .program_cnt_o(pc_fetch),
        .fetch_accept_o(fetch_accept)
    );

    // Decode Unit - instruction decoder (register file read, immediate generation)
    core_decoder_rv32m #(
        .M_LEVEL(CFG_M_LEVEL),
        .XAURIGA_EN(CFG_XAURIGA),
        .RV32E_EN(CFG_RV32E),
        .ZICSR_EN(CFG_ZICSR),
        .REGFILE_RESET(CFG_REGRST)
    ) u_core_decoder (
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .stall_i(pipeline_stall),
        .bubble_i(load_use_stall || wfi_hold),
        .flush_i(branch_redirect || trap_redirect),
        .instruction_valid_i(instruction_valid),
        .instruction_i(instruction),
        .program_cnt_i(instruction_pc),
        .prediction_i(prediction_instr),
        .prediction_o(prediction_dec),
        .operands_o(operands_dec_q),
        .program_cnt_o(pc_dec),
        .instruction_o(instruction_dec),
        .rd_addr_i(core_ctrl_wb.operand_ctrl.rd_addr),
        .rd_data_i(alu_result_wb),
        .core_ctrl_i(core_ctrl_wb),
        .debug_gpr_we_i(debug_gpr_we_i && debug_gpr_write_enable),
        .debug_gpr_addr_i(debug_gpr_addr_i),
        .debug_gpr_wdata_i(debug_gpr_wdata_i),
        .debug_gpr_rdata_o(debug_gpr_rdata_o),
        .rs1_hazard_addr_o(rs1_hazard_addr),
        .rs2_hazard_addr_o(rs2_hazard_addr),
        .core_ctrl_o(core_ctrl_dec),
        .mul_div_req_o(),
        .mul_div_op_o(),
        .mul_div_valid_o()
    );

    // Forwarding Unit
    forwarding_unit u_forwarding (
        .decode_ctrl_i(core_ctrl_dec),
        .execute_ctrl_i(core_ctrl_exe),
        .memory_ctrl_i(core_ctrl_mem),
        .writeback_ctrl_i(core_ctrl_wb),
        .operands_i(operands_dec_q),
        .operands_o(operands_fwd),
        .result_execute_i(alu_result_exe.alu_out),
        .result_memory_i(result_memory_stage),
        .result_writeback_i(alu_result_wb)
    );

    // Stall Logic
    hazard_detection_unit u_hazard_detection (
        .rs1_id(rs1_hazard_addr),
        .rs2_id(rs2_hazard_addr),
        .rd_r1(core_ctrl_dec.operand_ctrl.rd_addr),
        .load_r1(core_ctrl_dec.mem_ctrl.load_sel),
        .mul_div_busy(mul_busy),
        .memory_stall(memory_stall),
        .debug_halted(debug_halted_o),
        .stall(pipeline_stall),
        .load_use_stall(load_use_stall)
    );

    // Execute Unit with Forwarding
    core_execution #(
        .M_LEVEL(CFG_M_LEVEL),
        .MULDIV_STYLE(CFG_STYLE),
        .XAURIGA_EN(CFG_XAURIGA),
        .PREDICT_EN(CFG_BTB > 0)
    ) u_core_execution (
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .stall_i(pipeline_stall),
        .flush_i(branch_redirect),
        .irq_take_i(irq_take),
        .operands_i(operands_fwd),
        .core_ctrl_i(core_ctrl_dec),
        .program_cnt_i(pc_dec),
        .instruction_i(instruction_dec),
        .core_ctrl_o(core_ctrl_exe),
        .alu_result_o(alu_result_exe),
        .store_data_o(store_data_exe),
        .csr_en_o(csr_en),
        .csr_op_o(csr_op),
        .csr_addr_o(csr_addr),
        .csr_write_o(csr_write),
        .csr_wdata_o(csr_wdata),
        .csr_rdata_i(csr_rdata),
        .csr_illegal_i(csr_illegal && !debug_csr_active),
        .mul_busy_o(mul_busy),
        .exception_o(exception),
        .branch_redirect_o(branch_redirect),
        .redirect_pc_o(redirect_pc),
        .prediction_i(prediction_dec),
        .resolve_o(branch_resolve),
        .exc_cause_o(exc_cause),
        .exc_pc_o(exc_pc),
        .exc_tval_o(exc_tval),
        .mret_o(mret),
        .retire_o(retire)
    );

    // Memory Unit
    core_mem u_core_mem (
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .stall_i(pipeline_stall),
        .core_ctrl_i(core_ctrl_exe),
        .alu_result_i(alu_result_exe.alu_out),
        .operands_b_i(store_data_exe),
        .core_ctrl_o(core_ctrl_mem),
        .alu_result_o(alu_result_mem),
        .mem_rdata_o(rd_mem_data),
        .data_mem_req_o(data_mem_req_o),
        .data_mem_grnt_i(data_mem_grnt_i),
        .data_mem_addr_o(data_mem_addr_o),
        .data_mem_rdata_i(data_mem_rdata_i),
        .data_mem_wdata_o(data_mem_wdata_o),
        .data_mem_wstrb_o(data_mem_wstrb_o),
        .data_mem_valid_o(data_mem_valid_o),
        .data_mem_ren_o(data_mem_ren_o),
        .data_mem_wen_o(data_mem_wen_o),
        .memory_stall_o(memory_stall)
    );

    // Writeback Unit
    core_writeback u_core_writeback (
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .stall_i(pipeline_stall),
        .mem_read_data_i(rd_mem_data),
        .alu_result_i(alu_result_mem),
        .core_ctrl_i(core_ctrl_mem),
        .core_ctrl_o(core_ctrl_wb),
        .wb_result_o(alu_result_wb)
    );

    // Performance-monitor events (see core_pkg EV_*). Instruction events fire when
    // the instruction leaves execute; stall events fire once per frozen cycle.
    logic [HPM_EVENTS-1:0] hpm_event;

    always_comb begin
        hpm_event = '0;
        hpm_event[EV_RETIRE]      = retire;
        hpm_event[EV_LOAD]        = retire && core_ctrl_dec.mem_ctrl.load_sel;
        hpm_event[EV_STORE]       = retire && core_ctrl_dec.mem_ctrl.store_sel;
        hpm_event[EV_BRANCH]      = retire && core_ctrl_dec.branch_ctrl.branch_sel &&
                                    !core_ctrl_dec.branch_ctrl.jump;
        hpm_event[EV_REDIRECT]    = core_ctrl_exe.branch_ctrl.branch_sel &&
                                    alu_result_exe.branch_taken && !pipeline_stall;
        hpm_event[EV_MISPREDICT]  = branch_redirect && !pipeline_stall;
        hpm_event[EV_MULDIV]      = retire && core_ctrl_dec.mul_ctrl.mul_en;
        hpm_event[EV_LOAD_USE]    = load_use_stall && !pipeline_stall;
        hpm_event[EV_DMEM_WAIT]   = memory_stall;
        hpm_event[EV_MULDIV_WAIT] = mul_busy;
        hpm_event[EV_IFETCH_WAIT] = inst_req_o && !(inst_grnt_i && inst_valid_i) && !fetch_stall;
        hpm_event[EV_EXCEPTION]   = exception;
        hpm_event[EV_INTERRUPT]   = irq_take;
        hpm_event[EV_CSR]         = retire && (core_ctrl_dec.csr_ctrl.csr_op != CSR_NOP);
    end

    // CSR Unit. While the hart is halted the debugger owns the CSR port: the
    // pipeline is empty, so no CSR instruction competes with it.
    assign debug_csr_active = debug_csr_req_i && debug_halted_o;
    assign debug_csr_rdata_o = csr_rdata;

    if (CFG_ZICSR) begin : gen_csr
        csr_unit #(
            .HART_ID(HART_ID),
            .M_LEVEL(CFG_M_LEVEL),
            .XAURIGA_EN(CFG_XAURIGA),
            .RV32E_EN(CFG_RV32E),
            .ZICNTR_EN(CFG_ZICNTR),
            .IRQ_EN(CFG_IRQ),
            .TRAP_ADDR(TRAP_ADDR),
            .HPM_COUNTERS(CFG_HPM)
        ) u_csr_unit (
            .clk_i(clk_i),
            .arst_ni(arst_ni),
            .csr_en_i(debug_csr_active || csr_en),
            .csr_op_i(debug_csr_active ? CSRRW : csr_op),
            .csr_addr_i(debug_csr_active ? debug_csr_addr_i : csr_addr),
            .csr_write_i(debug_csr_active ? debug_csr_we_i : csr_write),
            .csr_wdata_i(debug_csr_active ? debug_csr_wdata_i : csr_wdata),
            .csr_rdata_o(csr_rdata),
            .csr_illegal_o(csr_illegal),
            .exception_i((exception && !exception_to_debug) || irq_take),
            .exc_interrupt_i(irq_take),
            .exc_cause_i(trap_cause),
            .exc_pc_i(exc_pc),
            .exc_tval_i(exc_tval),
            .mret_i(mret),
            .trap_vector_o(trap_vector),
            .mepc_o(csr_mepc),
            .interrupt_pending_o(irq_pending),
            .interrupt_code_o(irq_code),
            .wfi_armed_o(wfi_armed),
            .wfi_wake_o(wfi_irq_wake),
            .ext_interrupt_i(irq_external_i),
            .timer_interrupt_i(irq_timer_i),
            .sw_interrupt_i(irq_software_i),
            .retire_i(retire),
            .hpm_event_i(hpm_event)
        );
        assign debug_csr_exists_o = !csr_illegal;
    end else begin : gen_no_csr
        assign csr_rdata = '0;
        assign csr_illegal = 1'b0;
        assign debug_csr_exists_o = 1'b0;
        assign trap_vector = '0;
        assign csr_mepc = '0;
        assign irq_pending = 1'b0;
        assign irq_code = '0;
        assign wfi_armed = 1'b0;
        assign wfi_irq_wake = 1'b0;
    end

    // Retirement trace
    core_trace #(
        .TRACE_EN(TRACE_EN)
    ) u_core_trace (
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .stall_i(pipeline_stall),
        .ex_valid_i(core_ctrl_dec.valid && !branch_redirect && !pipeline_stall),
        .ex_trap_i(exception),
        .ex_intr_i(irq_take),
        .ex_cause_i(irq_take ? irq_code : 5'(exc_cause)),
        .ex_pc_i(pc_dec),
        .ex_insn_i(instruction_dec),
        .mem_req_i(data_mem_req_o),
        .mem_ctrl_i(core_ctrl_exe.mem_ctrl),
        .mem_addr_i(data_mem_addr_o),
        .mem_wstrb_i(data_mem_wstrb_o),
        .mem_wdata_i(data_mem_wdata_o),
        .mem_rdata_i(data_mem_rdata_i),
        .wb_ctrl_i(core_ctrl_wb),
        .wb_result_i(alu_result_wb),
        .trace_o(trace_o)
    );

endmodule : core
