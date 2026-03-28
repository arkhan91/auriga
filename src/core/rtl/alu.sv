/*
MIT License

Copyright (c) 2020 arkhan91

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

/***************************************************************************************
File name     : alu.sv
Project       : Auriga
Language      : SystemVerilog
Description   : Arithmetic Logic Unit (ALU) for RISC-V processor core.
                - Performs arithmetic, logical, shift, comparison, and branch operations.
                - Handles multiplication, division, and remainder operations.
                - Evaluates branch conditions and computes branch targets.
***************************************************************************************/

import core_pkg::*; // Import core package for data types and constants.

module alu(
    input  operands_t        operands_i,       // Input operands
    input  alu_ctrl_t        alu_ctrl_i,       // ALU control signals
    input  data_t            program_cnt_i,    // Program counter (using data_t from core_pkg)
    input  branch_ctrl_t     branch_ctrl_i,    // Branch control signals
    output alu_result_t      alu_result_o      // ALU results
);

    localparam int unsigned SHIFT_AMOUNT_WIDTH = $clog2(XLEN); // Dynamic shift amount width

    // Internal signals
    logic [DATA_WIDTH-1:0] alu_out;               // ALU operation output
    logic [DATA_WIDTH:0]   adder_result;          // Adder result (1 extra bit for carry)
    logic [DATA_WIDTH-1:0] mul_result;            // Multiplication result
    logic [DATA_WIDTH-1:0] div_result;            // Division result
    logic [DATA_WIDTH-1:0] rem_result;            // Remainder result
    logic                  branch_taken;          // Branch taken flag

    logic [DATA_WIDTH-1:0] srl_result;



    assign srl_result   = alu_ctrl_i.invert ? operands_i.op_a >> operands_i.op_b[SHIFT_AMOUNT_WIDTH-1:0] :  // Logical shift right
                                            $signed(operands_i.op_a) >>> operands_i.op_b[SHIFT_AMOUNT_WIDTH-1:0]; // Arithmetic shift right
    // Multiplication and Division (M extension)
    always_comb begin
        mul_result = operands_i.op_a * operands_i.op_b; // Multiplication
        if (operands_i.op_b == 0) begin
            div_result = '0; // Division by zero: return 0
            rem_result = '0; // Remainder by zero: return 0
        end else begin
            div_result = $signed(operands_i.op_a) / $signed(operands_i.op_b); // Signed division
            rem_result = $signed(operands_i.op_a) % $signed(operands_i.op_b); // Signed remainder
        end
    end

    // ----------------------------------------
    // ALU Operation Selection
    // ----------------------------------------
    always_comb begin
        unique case (alu_ctrl_i.alu_op)
            ADD_SUB   : alu_out = adder_result;                                                          // Addition/Subtraction
            SLL       : alu_out = operands_i.op_a << operands_i.op_b[SHIFT_AMOUNT_WIDTH-1:0];            // Logical shift left
            SLT       : alu_out = ($signed(operands_i.op_a) < $signed(operands_i.op_b)) ? 32'd1 : 32'd0; // Set less than (signed)
            SLTU      : alu_out = (operands_i.op_a < operands_i.op_b) ? 32'd1 : 32'd0;                   // Set less than (unsigned)
            XOR       : alu_out = operands_i.op_a ^ operands_i.op_b;                                     // Bitwise XOR
            SRL_SRA   : alu_out = srl_result;                                                            // Shift right logical/arithmetic
            OR        : alu_out = operands_i.op_a | operands_i.op_b;                                     // Bitwise OR
            AND       : alu_out = operands_i.op_a & operands_i.op_b;                                     // Bitwise AND
            MUL       : alu_out = mul_result;                                                            // Multiplication
            DIV       : alu_out = div_result;                                                            // Division
            REM       : alu_out = rem_result;                                                            // Remainder
            default   : alu_out = '0;                                                                    // Default to zero
        endcase
    end

    // ----------------------------------------
    // Branch Condition Evaluation
    // ----------------------------------------
    always_comb begin
        branch_taken = 1'b0; // Default: no branch
        if (branch_ctrl_i.branch_sel) begin
            unique case (branch_ctrl_i.branch_op)
                BEQ  : branch_taken = (operands_i.op_a == operands_i.op_b);    // Branch if equal
                BNE  : branch_taken = (operands_i.op_a != operands_i.op_b);    // Branch if not equal
                BLT  : branch_taken = ($signed(operands_i.op_a) < $signed(operands_i.op_b)); // Branch if less than (signed)
                BGE  : branch_taken = ($signed(operands_i.op_a) >= $signed(operands_i.op_b)); // Branch if greater or equal (signed)
                BLTU : branch_taken = (operands_i.op_a < operands_i.op_b);     // Branch if less than (unsigned)
                BGEU : branch_taken = (operands_i.op_a >= operands_i.op_b);    // Branch if greater or equal (unsigned)
                default: branch_taken = 1'b0;                                  // Default: no branch
            endcase
        end
    end

    // Arithmetic Adder/Subtractor
    assign adder_result = operands_i.op_a + (alu_ctrl_i.invert ? -operands_i.op_b : operands_i.op_b);

    logic [DATA_WIDTH-1:0] op_a_debug;
    logic [DATA_WIDTH-1:0] op_b_debug;
    assign op_a_debug = operands_i.op_a;
    assign op_b_debug = operands_i.op_b;

    // ALU Result Assignment
    assign alu_result_o.alu_out = alu_out;                                 // Main ALU operation output
    assign alu_result_o.adder   = adder_result;                            // Adder result
    assign alu_result_o.compare = (operands_i.op_a == operands_i.op_b);    // Equality comparison
    assign alu_result_o.zero    = (alu_out == '0);                         // Zero flag
    assign alu_result_o.branch_taken  = branch_taken;                      // Branch taken flag
    assign alu_result_o.branch_target = program_cnt_i + 
                                     (operands_i.sign_extended << 1);      // Branch target address

    // Optional: ALU op correctness is checked by testbenches and formal flows.
    // No dedicated clock input, so we avoid PLI assertions that require a clk net.

endmodule : alu
