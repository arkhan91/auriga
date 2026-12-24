// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91

/***************************************************************************************
File name     : core_execution.sv
Project       : Auriga
Language      : SystemVerilog
Description   : Execute stage of the RISC-V core.
                - Runs the ALU (including the Xauriga operations), branch/jump
                  resolution and the multiply/divide unit.
                - Issues CSR accesses and receives their read data.
                - Detects synchronous traps (ECALL, EBREAK, illegal instruction and
                  illegal CSR access), MRET, and tells the pipeline when an
                  instruction retires.
***************************************************************************************/

import core_pkg::*; // Import package containing core-specific types and constants.

module core_execution #(
    parameter int unsigned DATA_WIDTH  = 32,    // Data width
    parameter int unsigned SHAMT_WIDTH = 5,     // Shift amount width
    parameter int unsigned M_LEVEL     = 2,     // 0 none, 1 multiply only (Zmmul), 2 full M
    parameter int unsigned MULDIV_STYLE = 1,    // 1 single-cycle, 0 serial, 2 DSP multiply + serial divide
    parameter bit          XAURIGA_EN  = 1'b1,  // Implement the Xauriga operations
    parameter bit          PREDICT_EN  = 1'b1   // A branch predictor steers fetch
)(
    input  logic                     clk_i,             // Clock signal
    input  logic                     arst_ni,           // Asynchronous reset (active low)
    input  logic                     stall_i,           // stalling
    input  logic                     flush_i,
    input  logic                     irq_take_i,        // Interrupt preempts the instruction in R1
    input  operands_t                operands_i,        // Operands for ALU operations
    input  logic [DATA_WIDTH-1:0]    program_cnt_i,     // Address of the instruction in R1
    input  logic [31:0]              instruction_i,     // Encoding of the instruction in R1
    input  core_ctrl_t               core_ctrl_i,       // Input control signals
    output core_ctrl_t               core_ctrl_o,       // Output control signals
    output alu_result_t              alu_result_o,      // ALU result output
    output logic [31:0]               store_data_o,

    // CSR interface
    output logic                     csr_en_o,
    output csr_op_t                  csr_op_o,
    output logic [11:0]              csr_addr_o,
    output logic                     csr_write_o,
    output logic [31:0]              csr_wdata_o,
    input  logic [31:0]              csr_rdata_i,
    input  logic                     csr_illegal_i,

    // M-extension busy indicator
    output logic                     mul_busy_o,

    // Trap control
    output logic                     exception_o,
    output logic                     branch_redirect_o, // Fetch is on the wrong path
    output logic [31:0]              redirect_pc_o,     // Where it has to continue
    output exc_cause_t               exc_cause_o,
    output logic [31:0]              exc_pc_o,
    output logic [31:0]              exc_tval_o,
    output logic                     mret_o,

    // Branch prediction
    input  prediction_t              prediction_i,      // Prediction made for the instruction in R1
    output branch_resolve_t          resolve_o,         // Trains the predictor

    // The instruction in R1 leaves execute and completes (no trap, not squashed)
    output logic                     retire_o
);

    // Internal signals
    alu_result_t alu_result_d;                          // ALU result (combinational)
    logic        is_csr_instr;
    logic        is_ecall;
    logic        is_ebreak;
    logic        is_mret;
    logic        is_mul_instr;                          // M extension instruction
    logic [31:0] mul_result;                            // MUL result
    logic        mul_result_valid;                      // MUL result valid
    logic        mul_busy;                              // MUL unit busy
    logic        decode_illegal;                        // Reserved or unsupported encoding
    logic        illegal_trap;                          // Illegal instruction or CSR access

    // A wrong-path instruction being flushed by a fetch redirect must have no
    // side effects, so every action is qualified by !flush_i. An instruction that
    // is preempted by an interrupt (irq_take_i) is squashed before it does anything
    // and is re-executed after the handler returns. An instruction that traps is
    // squashed as well (it never writes a register, memory or CSR). Traps and
    // returns are acted on once, when the pipeline is not stalled.
    logic issue;
    logic issue_legal;
    assign issue       = core_ctrl_i.valid && !flush_i && !irq_take_i;
    assign issue_legal = issue && !core_ctrl_i.illegal_inst;

    always_comb begin
        is_csr_instr = issue_legal && (core_ctrl_i.csr_ctrl.csr_op != CSR_NOP);
        is_ecall     = issue_legal && !stall_i && core_ctrl_i.sys_op == SYS_ECALL;
        is_ebreak    = issue_legal && !stall_i && core_ctrl_i.sys_op == SYS_EBREAK;
        is_mret      = issue_legal && !stall_i && core_ctrl_i.sys_op == SYS_MRET;
        is_mul_instr = (M_LEVEL > 0) && core_ctrl_i.mul_ctrl.mul_en;
        decode_illegal = issue && !stall_i && core_ctrl_i.illegal_inst;
    end

    assign illegal_trap = decode_illegal || csr_illegal_i;

    // ALU Instantiation
    alu #(
        .XAURIGA_EN     (XAURIGA_EN)
    ) u_alu (
        .operands_i     (operands_i),                  // Operands for ALU
        .alu_ctrl_i     (core_ctrl_i.alu_ctrl),      // ALU control signals
        .branch_ctrl_i  (core_ctrl_i.branch_ctrl),     // Branch control signals
        .alu_result_o   (alu_result_d),               // ALU result
        .program_cnt_i  (program_cnt_i)               // Program counter input
    );

    // MUL/DIV Unit Instantiation
    if (M_LEVEL > 0) begin : gen_mul_div
        mul_div_unit #(
            .STYLE          (MULDIV_STYLE)
        ) u_mul_div_unit (
            .clk_i          (clk_i),
            .arst_ni        (arst_ni),
            .operand_a_i    (operands_i.op_a),
            .operand_b_i    (operands_i.op_b),
            .mul_op_i       (core_ctrl_i.mul_ctrl.mul_op),
            .valid_i        (is_mul_instr && issue_legal && !stall_i),
            .result_o       (mul_result),
            .result_valid_o (mul_result_valid),
            .busy_o         (mul_busy)
        );
    end else begin : gen_no_mul_div
        assign mul_result       = '0;
        assign mul_result_valid = 1'b0;
        assign mul_busy         = 1'b0;
    end

    // CSR operations. The write operand is the forwarded rs1 value, or the
    // zero-extended literal for the immediate forms (the decoder selects it).
    assign csr_en_o    = is_csr_instr && !stall_i;
    assign csr_op_o    = core_ctrl_i.csr_ctrl.csr_op;
    assign csr_addr_o  = core_ctrl_i.csr_ctrl.csr_addr;
    assign csr_write_o = core_ctrl_i.csr_ctrl.csr_write;
    assign csr_wdata_o = operands_i.op_a;
    assign mul_busy_o  = mul_busy;

    // The branch or jump is resolved from the registered R2 instruction and compared
    // with what fetch assumed. Without a predictor fetch always assumes pc + 4, so
    // every taken branch or jump redirects.
    logic        taken;
    logic [31:0] program_cnt_q;                         // Address of the instruction in R2
    prediction_t prediction_q;                          // Prediction for the instruction in R2

    assign taken = core_ctrl_o.branch_ctrl.branch_sel && alu_result_o.branch_taken;
    assign branch_redirect_o = (taken != prediction_q.taken) ||
                               (taken && prediction_q.taken &&
                                prediction_q.target != alu_result_o.branch_target);
    assign redirect_pc_o = (!PREDICT_EN || taken) ? alu_result_o.branch_target :
                                                    program_cnt_q + 32'd4;

    assign resolve_o.valid  = !stall_i &&
                              (core_ctrl_o.branch_ctrl.branch_sel || prediction_q.taken);
    assign resolve_o.branch = core_ctrl_o.branch_ctrl.branch_sel;
    assign resolve_o.jump   = core_ctrl_o.branch_ctrl.jump;
    assign resolve_o.taken  = taken;
    assign resolve_o.pc     = program_cnt_q;
    assign resolve_o.target = alu_result_o.branch_target;

    always_comb begin
        exception_o = 1'b0;
        exc_cause_o = EXC_ILL_INSTR;
        exc_pc_o    = program_cnt_i;
        exc_tval_o  = 32'h0;
        mret_o      = 1'b0;

        if (illegal_trap) begin
            exception_o = 1'b1;
            exc_cause_o = EXC_ILL_INSTR;
            exc_tval_o  = instruction_i;
        end else if (is_ecall) begin
            exception_o = 1'b1;
            exc_cause_o = EXC_ECALL_M;
        end else if (is_ebreak) begin
            exception_o = 1'b1;
            exc_cause_o = EXC_BREAKPOINT;
        end else if (is_mret) begin
            mret_o = 1'b1;
        end
    end

    // ECALL, EBREAK and faulting instructions do not retire.
    assign retire_o = issue && !stall_i && !exception_o;

    // Sequential Logic: Update outputs on positive clock edge or asynchronous reset.
    //
    // A fetch redirect (flush_i) squashes the instruction moving out of the
    // decode register. While the pipeline is globally stalled the redirecting
    // instruction itself must stay in this register until it can advance, because a
    // JAL/JALR still has to write its link address.
    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            alu_result_o <= '0;
            core_ctrl_o  <= '0;
            store_data_o <= '0;
            program_cnt_q <= '0;
            prediction_q <= '0;
        end else if (!stall_i) begin
            if (flush_i || irq_take_i || illegal_trap) begin
                alu_result_o <= '0;
                core_ctrl_o  <= '0;
                store_data_o <= '0;
                program_cnt_q <= '0;
                prediction_q <= '0;
            end else begin
                alu_result_o <= alu_result_d;
                // CSR instructions return the CSR read data.
                if (is_csr_instr)
                    alu_result_o.alu_out <= csr_rdata_i;
                core_ctrl_o  <= core_ctrl_i;
                store_data_o <= operands_i.store_data;
                program_cnt_q <= program_cnt_i;
                prediction_q <= prediction_i;
            end
        end else if (mul_result_valid && core_ctrl_o.mul_ctrl.mul_en) begin
            // The multiply/divide unit completes while the pipeline is frozen and
            // delivers its result into the instruction that launched it.
            alu_result_o.alu_out <= mul_result;
        end
    end

endmodule : core_execution
