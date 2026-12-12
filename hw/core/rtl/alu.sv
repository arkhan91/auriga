// SPDX-License-Identifier: MIT
// Copyright (c) 2026 arkhan91

/***************************************************************************************
File name     : alu.sv
Project       : Auriga
Language      : SystemVerilog
Description   : Arithmetic Logic Unit (ALU) for the Auriga RISC-V core.
                - Integer arithmetic, logic, shift and compare operations (RV32I).
                - Evaluates conditional branches and computes branch/jump targets.
                - For JAL/JALR the result is the link address (pc + 4).
                Multiply/divide live in mul_div_unit.
***************************************************************************************/

import core_pkg::*; // Import core package for data types and constants.

module alu(
    input  operands_t        operands_i,       // Input operands
    input  alu_ctrl_t        alu_ctrl_i,       // ALU control signals
    input  data_t            program_cnt_i,    // Address of the instruction being executed
    input  branch_ctrl_t     branch_ctrl_i,    // Branch/jump control signals
    output alu_result_t      alu_result_o      // ALU results
);

    localparam int unsigned ShiftAmountWidth = $clog2(XLEN);

    logic [DataWidth-1:0] alu_out;               // Selected ALU operation result
    logic [DataWidth:0]   adder_result;          // Adder result (1 extra bit for carry)
    logic [DataWidth-1:0] srl_result;            // Logical shift right
    logic [DataWidth-1:0] sra_result;            // Arithmetic shift right
    logic [DataWidth-1:0] shift_right_result;    // SRL or SRA, selected by `invert`
    logic [DataWidth-1:0] link_address;          // pc + 4 for JAL/JALR
    logic [ShiftAmountWidth-1:0] shift_amount;
    logic                 branch_taken;
    logic                 condition_met;         // Conditional-branch comparison result

    assign shift_amount = operands_i.op_b[ShiftAmountWidth-1:0];

    // The arithmetic shift is computed as a stand-alone signed expression. Placing
    // `$signed(x) >>> n` inside an unsigned `?:` would silently make it logical.
    assign srl_result = operands_i.op_a >> shift_amount;
    assign sra_result = $signed(operands_i.op_a) >>> shift_amount;
    // `invert` selects the arithmetic variant (SRA/SRAI, instruction bit 30).
    assign shift_right_result = alu_ctrl_i.invert ? sra_result : srl_result;

    // Adder/subtractor: `invert` selects subtraction (SUB, instruction bit 30).
    assign adder_result = {1'b0, operands_i.op_a} +
                          (alu_ctrl_i.invert ? {1'b0, -operands_i.op_b} :
                                               {1'b0, operands_i.op_b});

    // ----------------------------------------
    // ALU Operation Selection
    // ----------------------------------------
    always_comb begin
        case (alu_ctrl_i.alu_op)
            ADD_SUB : alu_out = adder_result[DataWidth-1:0];
            SLL     : alu_out = operands_i.op_a << shift_amount;
            SLT     : alu_out = ($signed(operands_i.op_a) < $signed(operands_i.op_b)) ? 32'd1 : 32'd0;
            SLTU    : alu_out = (operands_i.op_a < operands_i.op_b) ? 32'd1 : 32'd0;
            XOR     : alu_out = operands_i.op_a ^ operands_i.op_b;
            SRL_SRA : alu_out = shift_right_result;
            OR      : alu_out = operands_i.op_a | operands_i.op_b;
            AND     : alu_out = operands_i.op_a & operands_i.op_b;
            default : alu_out = '0;
        endcase
    end

    // ----------------------------------------
    // Branch Condition Evaluation
    // ----------------------------------------
    always_comb begin
        condition_met = 1'b0;
        unique case (branch_ctrl_i.branch_op)
            BEQ     : condition_met = (operands_i.op_a == operands_i.op_b);
            BNE     : condition_met = (operands_i.op_a != operands_i.op_b);
            BLT     : condition_met = ($signed(operands_i.op_a) < $signed(operands_i.op_b));
            BGE     : condition_met = ($signed(operands_i.op_a) >= $signed(operands_i.op_b));
            BLTU    : condition_met = (operands_i.op_a < operands_i.op_b);
            BGEU    : condition_met = (operands_i.op_a >= operands_i.op_b);
            default : condition_met = 1'b0;
        endcase
        branch_taken = branch_ctrl_i.branch_sel &&
                       (branch_ctrl_i.jump || condition_met);
    end

    assign link_address = program_cnt_i + 32'd4;

    // ----------------------------------------
    // Result Assignment
    // ----------------------------------------
    // Jumps write the link address to rd; everything else writes the ALU result.
    assign alu_result_o.alu_out      = (branch_ctrl_i.branch_sel && branch_ctrl_i.jump) ?
                                       link_address : alu_out;
    assign alu_result_o.adder        = adder_result;
    assign alu_result_o.compare      = (operands_i.op_a == operands_i.op_b);
    assign alu_result_o.zero         = (alu_result_o.alu_out == '0);
    assign alu_result_o.branch_taken = branch_taken;
    // JALR: (rs1 + imm) with bit 0 cleared; JAL and branches: pc + imm.
    assign alu_result_o.branch_target = branch_ctrl_i.jalr ?
                                        {adder_result[DataWidth-1:1], 1'b0} :
                                        (program_cnt_i + operands_i.sign_extended);

endmodule : alu
