// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
`timescale 1ns/1ps

// Self-checking RISC-V ISA test bench for the Auriga core.
//
// A single 256 KiB memory sits behind both core ports. The image is a text file
// of 32-bit words (one per line) loaded with $readmemh. The test ends when the
// program stores to the `tohost` word:
//   tohost == 1               -> every test case passed
//   tohost == (n << 1) | 1    -> test case n failed
//
// Plusargs
//   +firmware=<file>   word-per-line hex image (required)
//   +tohost=<hex>      byte address of `tohost` (required)
//   +maxcyc=<n>        timeout in clock cycles (default 200000)
//   +iwait=<n>         maximum extra wait states per instruction fetch
//   +dwait=<n>         maximum extra wait states per data access
//   +seed=<n>          seed for the wait-state generators
//   +vcd               dump waveforms (requires a --trace build)
//   +cfg=<hex>         expected packed configuration (scripts/core_profiles.py); the run fails
//                      if the RTL resolved a different one
//   +haltpc=<hex>      the program must stop the core in the debug halt state (the smallest
//                      profile's reaction to an exception) at this pc, after storing 600D600D
//                      to the word 64 bytes above tohost, and must not complete
//
// With iwait/dwait = 0 the memory answers in the same cycle. With a non-zero
// value each request waits a random 0..n extra cycles and the grant is then
// held until the core consumes it, mirroring tlul_core_bridge.
module tb_core_isa #(
    // Core configuration under test; also published to the program at CFG_BASE.
    parameter int          PROFILE       = core_pkg::PROFILE_FULL,
    parameter int          RV32E_EN      = 0,
    parameter int          ZICSR_EN      = -1,
    parameter int          ZICNTR_EN     = -1,
    parameter int          IRQ_EN        = -1,
    parameter int          M_LEVEL       = -1,
    parameter int          MULDIV_STYLE  = -1,
    parameter int          XAURIGA_EN    = -1,
    parameter int          HPM_COUNTERS  = -1,
    parameter int          REGFILE_RESET = -1,
    parameter int          BTB_ENTRIES   = -1,
    parameter logic [31:0] TRAP_ADDR     = 32'h0,
    parameter logic [31:0] BOOT_ADDR     = 32'h0,
    parameter logic [31:0] HART_ID       = 32'h0
);
    import core_pkg::*;

    // Resolved configuration, from the same preset functions the core uses.
    localparam bit          HAS_ZICSR   = cfg_zicsr(ZICSR_EN, PROFILE) != 0;
    localparam bit          HAS_ZICNTR  = cfg_zicntr(ZICNTR_EN, PROFILE) != 0;
    localparam bit          HAS_IRQ     = cfg_irq(IRQ_EN, PROFILE) != 0;
    localparam int unsigned HAS_M_LEVEL = cfg_m_level(M_LEVEL, PROFILE);
    localparam int unsigned HAS_STYLE   = cfg_muldiv_style(MULDIV_STYLE, PROFILE);
    localparam bit          HAS_XAUR    = cfg_xauriga(XAURIGA_EN, PROFILE) != 0;
    localparam int unsigned HAS_HPM     = cfg_hpm(HPM_COUNTERS, PROFILE);
    localparam bit          HAS_REGRST  = cfg_regfile_reset(REGFILE_RESET, PROFILE) != 0;
    localparam int unsigned HAS_BTB     = cfg_btb_entries(BTB_ENTRIES, PROFILE);
    localparam bit          HAS_RV32E   = RV32E_EN != 0;
    localparam int unsigned NUM_REGS_TB = HAS_RV32E ? 16 : 32;
    localparam logic [31:0] CFG_PACKED  = 32'(HAS_RV32E) | 32'(HAS_ZICSR) << 1 | 32'(HAS_ZICNTR) << 2 |
                                          32'(HAS_IRQ) << 3 | 32'(HAS_M_LEVEL) << 4 | 32'(HAS_XAUR) << 6 |
                                          32'(HAS_STYLE & 1) << 7 | 32'(HAS_HPM) << 8 |
                                          32'(HAS_REGRST) << 16 | 32'($clog2(HAS_BTB + 1)) << 20 |
                                          32'(HAS_STYLE >> 1) << 24;
    localparam int unsigned MEM_WORDS = 65536;

    // Configuration words for the program, written to memory before reset ends:
    //   +0 iwait  +4 dwait  +8 HART_ID  +12 M_LEVEL  +16 XAURIGA_EN
    //   +20 HPM_COUNTERS  +24 BOOT_ADDR  +28 magic CFG_MAGIC
    //   +32 RV32E_EN  +36 ZICSR_EN  +40 ZICNTR_EN  +44 IRQ_EN  +48 TRAP_ADDR  +52 MULDIV_STYLE
    //   +56 BTB_ENTRIES
    localparam logic [31:0] CFG_BASE  = 32'h0003_FF80;
    localparam logic [31:0] CFG_MAGIC = 32'h4346_4721;

    logic clk = 1'b0;
    logic arst_n = 1'b0;
    always #5 clk = ~clk;

    logic        inst_req, inst_grnt, inst_valid;
    logic [31:0] inst_addr, inst_data;
    logic        data_req, data_grnt, data_valid, data_ren, data_wen;
    logic [31:0] data_addr, data_rdata, data_wdata;
    logic [3:0]  data_wstrb;

    logic [31:0] mem [MEM_WORDS];

    string       firmware;
    logic [31:0] tohost_addr;
    int unsigned max_cycles;
    int unsigned iwait_max;
    int unsigned dwait_max;
    int unsigned cycle_q;
    logic [31:0] expected_cfg;
    logic [31:0] halt_pc;
    logic        expect_halt;

    logic        tohost_seen_q;
    logic [31:0] tohost_value_q;

    // ------------------------------------------------------------------
    // Interrupt model. Programs control three interrupt lines (external, timer,
    // software) by storing into a 64-byte window at IRQ_BASE; the stores are
    // also written to memory. For line n (0 external, 1 timer, 2 software):
    //   IRQ_BASE + 8n     store d: raise the line after d clock cycles
    //   IRQ_BASE + 8n + 4 store any value: lower the line (acknowledge)
    // ------------------------------------------------------------------
    localparam logic [31:0] IRQ_BASE = 32'h0003_FF00;
    logic [2:0]  irq_level_q;
    logic [2:0]  irq_arm_q;
    int unsigned irq_delay_q [3];
    logic        irq_cmd_toggle_q;
    logic        irq_cmd_seen_q;
    logic [1:0]  irq_cmd_line_q;
    logic        irq_cmd_clear_q;
    logic [31:0] irq_cmd_delay_q;

    function automatic logic [31:0] xorshift(input logic [31:0] state);
        logic [31:0] x;
        x = state;
        x = x ^ (x << 13);
        x = x ^ (x >> 17);
        x = x ^ (x << 5);
        return x;
    endfunction

    core_pkg::trace_t trace;
    logic        core_halted;
    logic [31:0] core_halt_pc;

    core #(
        .PROFILE(PROFILE),
        .RV32E_EN(RV32E_EN),
        .ZICSR_EN(ZICSR_EN),
        .ZICNTR_EN(ZICNTR_EN),
        .IRQ_EN(IRQ_EN),
        .M_LEVEL(M_LEVEL),
        .MULDIV_STYLE(MULDIV_STYLE),
        .XAURIGA_EN(XAURIGA_EN),
        .HPM_COUNTERS(HPM_COUNTERS),
        .REGFILE_RESET(REGFILE_RESET),
        .BTB_ENTRIES(BTB_ENTRIES),
        .TRAP_ADDR(TRAP_ADDR),
        .BOOT_ADDR(BOOT_ADDR),
        .HART_ID(HART_ID),
        .TRACE_EN(1'b1)
    ) u_core (
        .clk_i(clk),
        .arst_ni(arst_n),
        .debug_halt_req_i(1'b0),
        .debug_resume_i(1'b0),
        .debug_resume_pc_i(32'b0),
        .debug_step_i(1'b0),
        .debug_ebreakm_i(1'b0),
        .debug_fetch_busy_i(1'b0),
        .debug_halted_o(core_halted),
        .debug_pc_o(core_halt_pc),
        .debug_gpr_we_i(1'b0),
        .debug_gpr_addr_i(5'b0),
        .debug_gpr_wdata_i(32'b0),
        .debug_gpr_rdata_o(),
        .debug_csr_req_i(1'b0),
        .debug_csr_we_i(1'b0),
        .debug_csr_addr_i(12'b0),
        .debug_csr_wdata_i(32'b0),
        .debug_csr_rdata_o(),
        .debug_csr_exists_o(),
        .irq_external_i(irq_level_q[0]),
        .irq_timer_i(irq_level_q[1]),
        .irq_software_i(irq_level_q[2]),
        .inst_req_o(inst_req),
        .inst_grnt_i(inst_grnt),
        .inst_addr_o(inst_addr),
        .inst_data_i(inst_data),
        .inst_valid_i(inst_valid),
        .data_mem_req_o(data_req),
        .data_mem_grnt_i(data_grnt),
        .data_mem_addr_o(data_addr),
        .data_mem_rdata_i(data_rdata),
        .data_mem_wdata_o(data_wdata),
        .data_mem_wstrb_o(data_wstrb),
        .data_mem_valid_o(data_valid),
        .data_mem_ren_o(data_ren),
        .data_mem_wen_o(data_wen),
        .trace_o(trace)
    );

    core_tracer u_tracer (
        .clk_i(clk),
        .arst_ni(arst_n),
        .trace_i(trace)
    );

    // ------------------------------------------------------------------
    // Trace checker. Every record must describe the instruction that is in
    // memory at its pc, its pc must be the one the previous instruction leads to
    // (computed here from the shadow registers, so a wrong branch prediction that
    // is not corrected is caught), register writes must match the instruction's rd,
    // memory masks must match the opcode, and a shadow register file rebuilt from
    // the records must equal the core's register file once the pipeline has drained.
    // ------------------------------------------------------------------
    logic [31:0] shadow_regs [NUM_REGS_TB];
    logic [31:0] next_pc_q;
    logic        next_pc_known_q;
    int unsigned trace_retired_q;
    int unsigned trace_traps_q;
    int unsigned trace_irqs_q;

    // Traps, interrupts and MRET continue at an address the trace does not give.
    function automatic logic next_pc_unknown(input core_pkg::trace_t t);
        return t.trap || t.intr ||
               (t.insn[6:0] == 7'b1110011 && t.insn[14:12] == 3'b000 && t.insn[31:20] != 12'h105);
    endfunction

    function automatic logic [31:0] next_pc(input core_pkg::trace_t t);
        logic [31:0] a, b, imm_i, imm_b, imm_j;
        logic        cond;
        a = shadow_regs[t.insn[15 +: $clog2(NUM_REGS_TB)]];
        b = shadow_regs[t.insn[20 +: $clog2(NUM_REGS_TB)]];
        imm_i = {{20{t.insn[31]}}, t.insn[31:20]};
        imm_b = {{20{t.insn[31]}}, t.insn[7], t.insn[30:25], t.insn[11:8], 1'b0};
        imm_j = {{12{t.insn[31]}}, t.insn[19:12], t.insn[20], t.insn[30:21], 1'b0};
        case (t.insn[14:12])
            3'b000:  cond = a == b;
            3'b001:  cond = a != b;
            3'b100:  cond = $signed(a) < $signed(b);
            3'b101:  cond = $signed(a) >= $signed(b);
            3'b110:  cond = a < b;
            default: cond = a >= b;
        endcase
        case (t.insn[6:0])
            7'b1100011: return t.pc + (cond ? imm_b : 32'd4);
            7'b1101111: return t.pc + imm_j;
            7'b1100111: return (a + imm_i) & ~32'd1;
            default:    return t.pc + 32'd4;
        endcase
    endfunction

    task automatic trace_fail(input string why);
        $display("ISA_FAIL trace: %s pc=%08x insn=%08x", why, trace.pc, trace.insn);
        $fatal(1, "trace check failed: %s", why);
    endtask

    always @(posedge clk) begin
        if (!arst_n) begin
            for (int r = 0; r < NUM_REGS_TB; r++)
                shadow_regs[r] <= '0;
            next_pc_known_q <= 1'b0;
            next_pc_q <= '0;
            trace_retired_q <= 0;
            trace_traps_q <= 0;
            trace_irqs_q <= 0;
        end else if (trace.valid) begin
            if (trace.pc[31:18] == 14'b0 && mem[trace.pc[17:2]] !== trace.insn)
                trace_fail("record does not match the instruction at its pc");
            if (next_pc_known_q && trace.pc != next_pc_q)
                trace_fail("pc does not follow from the previous instruction");
            next_pc_known_q <= !next_pc_unknown(trace);
            next_pc_q <= next_pc(trace);
            if (trace.trap)
                trace_traps_q <= trace_traps_q + 1;
            if (trace.intr)
                trace_irqs_q <= trace_irqs_q + 1;
            if (!trace.trap && !trace.intr) begin
                trace_retired_q <= trace_retired_q + 1;
                if (trace.rd_addr != 5'd0 && trace.rd_addr != trace.insn[11:7])
                    trace_fail("register write does not match rd");
                if ((trace.mem_rmask != 4'b0) != (trace.insn[6:0] == 7'b0000011))
                    trace_fail("load mask does not match the opcode");
                if ((trace.mem_wmask != 4'b0) != (trace.insn[6:0] == 7'b0100011))
                    trace_fail("store mask does not match the opcode");
                if (trace.rd_addr != 5'd0)
                    shadow_regs[trace.rd_addr] <= trace.rd_wdata;
            end else if (trace.rd_addr != 5'd0 || trace.mem_rmask != 4'b0 ||
                         trace.mem_wmask != 4'b0) begin
                trace_fail("a trapped or preempted instruction had an effect");
            end
        end
    end

    task automatic check_final_state();
        for (int r = 1; r < NUM_REGS_TB; r++) begin
            if (shadow_regs[r] !== u_core.u_core_decoder.u_core_regfile.regfile[r]) begin
                $display("ISA_FAIL trace: x%0d shadow=%08x core=%08x", r, shadow_regs[r],
                         u_core.u_core_decoder.u_core_regfile.regfile[r]);
                $fatal(1, "shadow register file mismatch");
            end
        end
    endtask

    // minstret is compared with the trace unless the program wrote it or inhibited it.
    logic        minstret_written_q;
    logic [63:0] minstret_value;

    if (HAS_ZICNTR) begin : gen_minstret
        assign minstret_value = u_core.gen_csr.u_csr_unit.minstret_q;
        always @(posedge clk or negedge arst_n) begin
            if (!arst_n)
                minstret_written_q <= 1'b0;
            else if (u_core.gen_csr.u_csr_unit.do_write &&
                     (u_core.gen_csr.u_csr_unit.csr_addr_i == 12'hB02 ||
                      u_core.gen_csr.u_csr_unit.csr_addr_i == 12'hB82 ||
                      u_core.gen_csr.u_csr_unit.csr_addr_i == 12'h320))
                minstret_written_q <= 1'b1;
        end
    end else begin : gen_no_minstret
        assign minstret_value = 64'(trace_retired_q);
        assign minstret_written_q = 1'b0;
    end

    // ------------------------------------------------------------------
    // Instruction port
    // ------------------------------------------------------------------
    logic        i_busy_q;
    logic        i_ready_q;
    logic [31:0] i_addr_q;
    int unsigned i_cnt_q;
    logic [31:0] i_rng_q;
    int unsigned seed;

    always_comb begin
        if (iwait_max == 0)
            inst_grnt = inst_req;
        else
            inst_grnt = i_ready_q && (inst_addr == i_addr_q);
        inst_valid = inst_grnt;
        inst_data = (inst_addr[31:18] == 14'b0) ? mem[inst_addr[17:2]] : 32'b0;
    end

    always_ff @(posedge clk or negedge arst_n) begin
        if (!arst_n) begin
            i_busy_q <= 1'b0;
            i_ready_q <= 1'b0;
            i_addr_q <= '0;
            i_cnt_q <= 0;
        end else if (iwait_max != 0) begin
            if (i_ready_q && inst_addr != i_addr_q)
                i_ready_q <= 1'b0;
            if (i_busy_q) begin
                if (i_cnt_q == 0) begin
                    i_busy_q <= 1'b0;
                    if (inst_addr == i_addr_q)
                        i_ready_q <= 1'b1;
                end else begin
                    i_cnt_q <= i_cnt_q - 1;
                end
            end else if (!i_ready_q && inst_req) begin
                i_busy_q <= 1'b1;
                i_addr_q <= inst_addr;
                i_cnt_q <= int'(i_rng_q % (iwait_max + 1));
            end
        end
    end

    // The generator advances every cycle so back-to-back requests differ.
    always_ff @(posedge clk or negedge arst_n) begin
        if (!arst_n)
            i_rng_q <= (32'h1badf00d ^ seed) | 32'h1;
        else
            i_rng_q <= xorshift(i_rng_q);
    end

    // A memory port may keep returning the same word while the address is unchanged
    // (tlul_core_bridge does), so the core must never accept two words in a row from one
    // address: it would execute the old word even after memory changed.
    logic [31:0] accepted_addr_q;
    logic        accepted_held_q;

    always @(posedge clk) begin
        if (!arst_n) begin
            accepted_held_q <= 1'b0;
        end else if (u_core.fetch_accept) begin
            if (accepted_held_q && inst_addr == accepted_addr_q) begin
                $display("ISA_FAIL fetch: address %08x accepted twice in a row", inst_addr);
                $fatal(1, "instruction port protocol");
            end
            accepted_addr_q <= inst_addr;
            accepted_held_q <= 1'b1;
        end else if (inst_addr != accepted_addr_q) begin
            accepted_held_q <= 1'b0;
        end
    end

    // ------------------------------------------------------------------
    // Data port
    // ------------------------------------------------------------------
    logic        d_busy_q;
    logic        d_ready_q;
    logic [31:0] d_addr_q;
    logic [31:0] d_rdata_q;
    int unsigned d_cnt_q;
    logic [31:0] d_rng_q;
    logic        d_consume;

    assign d_consume = data_req && data_grnt && !u_core.pipeline_stall;

    always_comb begin
        if (dwait_max == 0) begin
            data_grnt = 1'b1;
            data_rdata = (data_addr[31:18] == 14'b0) ? mem[data_addr[17:2]] : 32'b0;
        end else begin
            data_grnt = d_ready_q && data_req && (data_addr == d_addr_q);
            data_rdata = d_rdata_q;
        end
    end

    task automatic apply_store();
        logic [31:0] word;
        if (data_addr[31:18] == 14'b0) begin
            word = mem[data_addr[17:2]];
            for (int lane = 0; lane < 4; lane++) begin
                if (data_wstrb[lane])
                    word[lane * 8 +: 8] = data_wdata[lane * 8 +: 8];
            end
            mem[data_addr[17:2]] <= word;
            if (data_addr[31:6] == IRQ_BASE[31:6] && data_addr[4:3] != 2'b11) begin
                irq_cmd_toggle_q <= ~irq_cmd_toggle_q;
                irq_cmd_line_q <= data_addr[4:3];
                irq_cmd_clear_q <= data_addr[2];
                irq_cmd_delay_q <= data_wdata;
            end
            if ({data_addr[31:2], 2'b00} == tohost_addr) begin
                tohost_seen_q <= 1'b1;
                tohost_value_q <= word;
            end
        end
    endtask

    always_ff @(posedge clk or negedge arst_n) begin
        if (!arst_n) begin
            d_busy_q <= 1'b0;
            d_ready_q <= 1'b0;
            d_addr_q <= '0;
            d_rdata_q <= '0;
            d_cnt_q <= 0;
            tohost_seen_q <= 1'b0;
            tohost_value_q <= '0;
            irq_cmd_toggle_q <= 1'b0;
            irq_cmd_line_q <= '0;
            irq_cmd_clear_q <= 1'b0;
            irq_cmd_delay_q <= '0;
        end else if (dwait_max == 0) begin
            if (data_req && data_valid && data_wen)
                apply_store();
        end else begin
            if (d_consume)
                d_ready_q <= 1'b0;
            if (d_busy_q) begin
                if (d_cnt_q == 0) begin
                    d_busy_q <= 1'b0;
                    if (data_req && data_addr == d_addr_q) begin
                        d_rdata_q <= (data_addr[31:18] == 14'b0) ?
                                     mem[data_addr[17:2]] : 32'b0;
                        if (data_wen)
                            apply_store();
                        d_ready_q <= 1'b1;
                    end
                end else begin
                    d_cnt_q <= d_cnt_q - 1;
                end
            end else if (!d_ready_q && data_req) begin
                d_busy_q <= 1'b1;
                d_addr_q <= data_addr;
                d_cnt_q <= int'(d_rng_q % (dwait_max + 1));
            end
        end
    end

    always_ff @(posedge clk or negedge arst_n) begin
        if (!arst_n)
            d_rng_q <= (32'hc0ffee11 ^ (seed * 32'h9e3779b1)) | 32'h1;
        else
            d_rng_q <= xorshift(d_rng_q);
    end

    always_ff @(posedge clk or negedge arst_n) begin
        if (!arst_n) begin
            irq_level_q <= '0;
            irq_arm_q <= '0;
            irq_cmd_seen_q <= 1'b0;
            for (int line = 0; line < 3; line++)
                irq_delay_q[line] <= 0;
        end else begin
            irq_cmd_seen_q <= irq_cmd_toggle_q;
            for (int line = 0; line < 3; line++) begin
                if (irq_cmd_seen_q != irq_cmd_toggle_q && int'(irq_cmd_line_q) == line) begin
                    if (irq_cmd_clear_q) begin
                        irq_level_q[line] <= 1'b0;
                        irq_arm_q[line] <= 1'b0;
                    end else begin
                        irq_arm_q[line] <= 1'b1;
                        irq_delay_q[line] <= int'(irq_cmd_delay_q);
                    end
                end else if (irq_arm_q[line]) begin
                    if (irq_delay_q[line] == 0) begin
                        irq_level_q[line] <= 1'b1;
                        irq_arm_q[line] <= 1'b0;
                    end else begin
                        irq_delay_q[line] <= irq_delay_q[line] - 1;
                    end
                end
            end
        end
    end

    // ------------------------------------------------------------------
    // Optional per-cycle pipeline trace (+itrace) for debugging failures.
    // ------------------------------------------------------------------
    logic trace_en = 1'b0;
    always @(posedge clk) begin
        if (trace_en && arst_n)
            $display("T %4d pc=%08x ifv=%b if=%08x stall=%b lus=%b brd=%b | dec=%b exe=%b mem=%b | wb v=%b we=%b x%0d=%08x | req=%b/%b a=%08x",
                     cycle_q, u_core.pc_fetch, u_core.instruction_valid,
                     u_core.instruction, u_core.pipeline_stall, u_core.load_use_stall,
                     u_core.branch_redirect, u_core.core_ctrl_dec.valid,
                     u_core.core_ctrl_exe.valid, u_core.core_ctrl_mem.valid,
                     u_core.core_ctrl_wb.valid, u_core.core_ctrl_wb.reg_write_en,
                     u_core.core_ctrl_wb.operand_ctrl.rd_addr, u_core.alu_result_wb,
                     data_req, data_grnt, data_addr);
    end

    // ------------------------------------------------------------------
    // Optional per-cycle bus trace (+bustrace): both ports, for waveform figures.
    // ------------------------------------------------------------------
    logic bustrace_en = 1'b0;
    always @(posedge clk) begin
        if (bustrace_en && arst_n)
            $display("B %4d | i req=%b grnt=%b val=%b a=%08x d=%08x | d req=%b grnt=%b r=%b w=%b a=%08x ws=%04b wd=%08x rd=%08x | stall=%b",
                     cycle_q, inst_req, inst_grnt, inst_valid, inst_addr, inst_data,
                     data_req, data_grnt, data_ren, data_wen, data_addr, data_wstrb,
                     data_wdata, data_rdata, u_core.pipeline_stall);
    end

    // ------------------------------------------------------------------
    // Control
    // ------------------------------------------------------------------
    initial begin
        trace_en = $test$plusargs("itrace");
        bustrace_en = $test$plusargs("bustrace");
        for (int unsigned i = 0; i < MEM_WORDS; i++)
            mem[i] = '0;
        if (!$value$plusargs("firmware=%s", firmware))
            $fatal(1, "ISA_ERROR +firmware=<file> is required");
        if (!$value$plusargs("tohost=%h", tohost_addr))
            $fatal(1, "ISA_ERROR +tohost=<hex address> is required");
        if (!$value$plusargs("maxcyc=%d", max_cycles))
            max_cycles = 200000;
        if (!$value$plusargs("iwait=%d", iwait_max))
            iwait_max = 0;
        if (!$value$plusargs("dwait=%d", dwait_max))
            dwait_max = 0;
        if (!$value$plusargs("seed=%d", seed))
            seed = 0;
        $readmemh(firmware, mem, int'(BOOT_ADDR >> 2));
        mem[int'(CFG_BASE >> 2) + 0] = 32'(iwait_max);
        mem[int'(CFG_BASE >> 2) + 1] = 32'(dwait_max);
        mem[int'(CFG_BASE >> 2) + 2] = HART_ID;
        mem[int'(CFG_BASE >> 2) + 3] = 32'(HAS_M_LEVEL);
        mem[int'(CFG_BASE >> 2) + 4] = 32'(HAS_XAUR);
        mem[int'(CFG_BASE >> 2) + 5] = 32'(HAS_HPM);
        mem[int'(CFG_BASE >> 2) + 6] = BOOT_ADDR;
        mem[int'(CFG_BASE >> 2) + 7] = CFG_MAGIC;
        mem[int'(CFG_BASE >> 2) + 8] = 32'(HAS_RV32E);
        mem[int'(CFG_BASE >> 2) + 9] = 32'(HAS_ZICSR);
        mem[int'(CFG_BASE >> 2) + 10] = 32'(HAS_ZICNTR);
        mem[int'(CFG_BASE >> 2) + 11] = 32'(HAS_IRQ);
        mem[int'(CFG_BASE >> 2) + 12] = TRAP_ADDR;
        mem[int'(CFG_BASE >> 2) + 13] = 32'(HAS_STYLE);
        mem[int'(CFG_BASE >> 2) + 14] = 32'(HAS_BTB);
        if ($value$plusargs("cfg=%h", expected_cfg) && expected_cfg != CFG_PACKED) begin
            $display("ISA_ERROR configuration mismatch: scripts/core_profiles.py expects %08x, RTL resolved %08x",
                     expected_cfg, CFG_PACKED);
            $fatal(1, "configuration mismatch");
        end
        expect_halt = $value$plusargs("haltpc=%h", halt_pc);
        if ($test$plusargs("vcd")) begin
            $dumpfile("isa.vcd");
            $dumpvars(0, tb_core_isa);
        end

        repeat (3) @(posedge clk);
        arst_n = 1'b1;

        cycle_q = 0;
        forever begin
            @(posedge clk);
            cycle_q++;
            if (core_halted && expect_halt) begin
                // Let the trace pipeline drain, then check where and why the core stopped.
                repeat (24) @(posedge clk);
                if (core_halt_pc !== halt_pc || mem[int'((tohost_addr + 32'd64) >> 2)] !== 32'h600D600D || tohost_seen_q) begin
                    $display("ISA_FAIL halt pc=%08x expected=%08x mark=%08x tohost_seen=%b", core_halt_pc, halt_pc,
                             mem[int'((tohost_addr + 32'd64) >> 2)], tohost_seen_q);
                    $fatal(1, "unexpected halt state");
                end
                check_final_state();
                $display("ISA_PASS halted pc=%08x cycles=%0d retired=%0d traps=%0d", core_halt_pc, cycle_q,
                         trace_retired_q, trace_traps_q);
                $finish;
            end else if (core_halted) begin
                $display("ISA_FAIL core halted unexpectedly at pc=%08x", core_halt_pc);
                $fatal(1, "unexpected halt");
            end
            if (tohost_seen_q) begin
                if (expect_halt) begin
                    $display("ISA_FAIL program completed but the core was expected to halt");
                    $fatal(1, "expected halt");
                end else if (tohost_value_q == 32'd1) begin
                    // Let the trace pipeline drain before comparing register state.
                    repeat (24) @(posedge clk);
                    check_final_state();
                    if (!minstret_written_q &&
                        (minstret_value < 64'(trace_retired_q) ||
                         minstret_value > 64'(trace_retired_q) + 64'd6))
                        $fatal(1, "ISA_FAIL minstret=%0d but %0d instructions were traced",
                               minstret_value, trace_retired_q);
                    $display("ISA_PASS cycles=%0d retired=%0d traps=%0d irqs=%0d",
                             cycle_q, trace_retired_q, trace_traps_q, trace_irqs_q);
                    $finish;
                end else begin
                    $display("ISA_FAIL testnum=%0d tohost=%08x cycles=%0d",
                             tohost_value_q >> 1, tohost_value_q, cycle_q);
                    $fatal(1, "ISA test case %0d failed", tohost_value_q >> 1);
                end
            end
            if (cycle_q >= max_cycles) begin
                $display("ISA_TIMEOUT cycles=%0d fetch_pc=%08x", cycle_q, inst_addr);
                $fatal(1, "ISA test timed out");
            end
        end
    end
endmodule
