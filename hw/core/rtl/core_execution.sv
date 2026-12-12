// SPDX-License-Identifier: MIT
// Copyright (c) 2026 arkhan91

/***************************************************************************************
File name     : core_execution.sv
Project       : Auriga
Language      : SystemVerilog
Description   : Core execution module for the RISC-V processor.
                - Integrates the ALU for executing arithmetic and logical operations.
                - Handles program counter and branching calculations.
                - Updates internal state and control signals on clock cycles.
***************************************************************************************/

import core_pkg::*; // Import package containing core-specific types and constants.

module core_execution #(
    parameter int unsigned DATA_WIDTH  = 32,    // Data width
    parameter int unsigned SHAMT_WIDTH = 5      // Shift amount width
)(
    input  logic                     clk_i,             // Clock signal
    input  logic                     arst_ni,           // Asynchronous reset (active low)
    input  logic                     stall_i,           // stalling
    input  logic                     flush_i,
    input  logic                     irq_take_i,        // Interrupt preempts the instruction in R1
    input  operands_t                operands_i,        // Operands for ALU operations
    input  logic [DATA_WIDTH-1:0]    program_cnt_i,     // Current program counter
    input  core_ctrl_t               core_ctrl_i,       // Input control signals
    output core_ctrl_t               core_ctrl_o,       // Output control signals
    output alu_result_t              alu_result_o,      // ALU result output
    output logic [31:0]               store_data_o,

    // CSR interface
    output logic                     csr_en_o,
    output csr_op_t                  csr_op_o,
    output logic [11:0]              csr_addr_o,
    output logic [31:0]              csr_wdata_o,
    input  logic [31:0]              csr_rdata_i,
    input  logic                     csr_valid_i,

    // M-extension busy indicator
    output logic                     mul_busy_o,

    // Trap control
    output logic                     exception_o,
    output logic                     branch_redirect_o,
    output exc_cause_t               exc_cause_o,
    output logic [31:0]              exc_pc_o,
    output logic [31:0]              exc_tval_o,
    output logic                     mret_o,
    output logic                     sret_o
);

    // Internal signals
    alu_result_t alu_result_d;                          // ALU result (combinational)
    logic        is_csr_instr;
    logic        is_ecall;
    logic        is_ebreak;
    logic        is_mret;
    logic        is_sret;
    logic        is_mul_instr;                          // M extension instruction
    logic [31:0] mul_result;                            // MUL result
    logic        mul_result_valid;                      // MUL result valid
    logic        mul_busy;                              // MUL unit busy

    // Decode system instructions. A wrong-path instruction being flushed by a taken
    // branch/jump must have no side effects, so every action is qualified by !flush_i.
    // An instruction that is preempted by an interrupt (irq_take_i) is squashed
    // before it does anything and is re-executed after the handler returns.
    // Traps and returns are acted on once, when the pipeline is not stalled.
    logic issue;
    assign issue = core_ctrl_i.valid && !flush_i && !irq_take_i;

    always_comb begin
        is_csr_instr = issue && (core_ctrl_i.csr_ctrl.csr_op != CSR_NOP);
        is_ecall     = issue && !stall_i && core_ctrl_i.sys_op == SYS_ECALL;
        is_ebreak    = issue && !stall_i && core_ctrl_i.sys_op == SYS_EBREAK;
        is_mret      = issue && !stall_i && core_ctrl_i.sys_op == SYS_MRET;
        is_sret      = issue && !stall_i && core_ctrl_i.sys_op == SYS_SRET;
        is_mul_instr = core_ctrl_i.mul_ctrl.mul_en;
    end

    // ALU Instantiation
    alu u_alu (
        .operands_i     (operands_i),                  // Operands for ALU
        .alu_ctrl_i     (core_ctrl_i.alu_ctrl),      // ALU control signals
        .branch_ctrl_i  (core_ctrl_i.branch_ctrl),     // Branch control signals
        .alu_result_o   (alu_result_d),               // ALU result
        .program_cnt_i  (program_cnt_i)               // Program counter input
    );

    // MUL/DIV Unit Instantiation
    mul_div_unit u_mul_div_unit (
        .clk_i          (clk_i),
        .arst_ni        (arst_ni),
        .operand_a_i    (operands_i.op_a),
        .operand_b_i    (operands_i.op_b),
        .mul_op_i       (core_ctrl_i.mul_ctrl.mul_op),
        .valid_i        (is_mul_instr && !stall_i && !flush_i && !irq_take_i),
        .result_o       (mul_result),
        .result_valid_o (mul_result_valid),
        .busy_o         (mul_busy)
    );

    // CSR operations
    assign csr_en_o    = is_csr_instr && !stall_i;
    assign csr_op_o    = core_ctrl_i.csr_ctrl.csr_op;
    assign csr_addr_o  = core_ctrl_i.csr_ctrl.csr_addr;
    assign csr_wdata_o = operands_i.op_a; // rs1 value for CSR write
    assign mul_busy_o  = mul_busy;

    // Exception handling
    assign branch_redirect_o = core_ctrl_o.branch_ctrl.branch_sel &&
                               alu_result_o.branch_taken;

    always_comb begin
        exception_o = 1'b0;
        exc_cause_o = EXC_ILL_INSTR;
        exc_pc_o    = program_cnt_i;
        exc_tval_o  = 32'h0;
        mret_o      = 1'b0;
        sret_o      = 1'b0;

        if (is_ecall) begin
            exception_o = 1'b1;
            exc_cause_o = EXC_ECALL_M; // TODO: determine actual privilege level
        end else if (is_ebreak) begin
            exception_o = 1'b1;
            exc_cause_o = EXC_BREAKPOINT;
        end else if (is_mret) begin
            mret_o = 1'b1;
        end else if (is_sret) begin
            sret_o = 1'b1;
        end
    end

    // Sequential Logic: Update outputs on positive clock edge or asynchronous reset.
    //
    // A taken branch/jump (flush_i) squashes the instruction moving out of the
    // decode register. While the pipeline is globally stalled the redirecting
    // instruction itself must stay in this register until it can advance, because a
    // JAL/JALR still has to write its link address.
    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            alu_result_o <= '0;
            core_ctrl_o  <= '0;
            store_data_o <= '0;
        end else if (!stall_i) begin
            if (flush_i || irq_take_i) begin
                alu_result_o <= '0;
                core_ctrl_o  <= '0;
                store_data_o <= '0;
            end else begin
                alu_result_o <= alu_result_d;
                // CSR instructions return the CSR read data.
                if (is_csr_instr && csr_valid_i)
                    alu_result_o.alu_out <= csr_rdata_i;
                core_ctrl_o  <= core_ctrl_i;
                store_data_o <= operands_i.store_data;
            end
        end else if (mul_result_valid && core_ctrl_o.mul_ctrl.mul_en) begin
            // The multiply/divide unit completes while the pipeline is frozen and
            // delivers its result into the instruction that launched it.
            alu_result_o.alu_out <= mul_result;
        end
    end

endmodule : core_execution
