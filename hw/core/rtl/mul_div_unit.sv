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
File name     : mul_div_unit.sv
Project       : Auriga
Language      : SystemVerilog
Description   : Optimized Multiply/Divide Unit for RV32M Extension
                - Implements MUL, MULH, MULHSU, MULHU instructions
                - Implements DIV, DIVU, REM, REMU instructions
                - Pipelined architecture for improved throughput
                - Handles division by zero gracefully
                - Supports signed/unsigned operations
***************************************************************************************/

import core_pkg::*;

module mul_div_unit (
    input  logic                clk_i,
    input  logic                arst_ni,
    input  logic [31:0]         operand_a_i,      // First operand
    input  logic [31:0]         operand_b_i,      // Second operand
    input  mul_op_t             mul_op_i,         // Operation type
    input  logic                valid_i,          // Input valid
    output logic [31:0]         result_o,         // Result output
    output logic                result_valid_o,   // Result valid
    output logic                busy_o            // Unit busy
);

    // Pipeline stages
    logic [31:0] operand_a_q, operand_b_q;
    mul_op_t     mul_op_q;
    logic        valid_q;
    // Multiplication signals
    logic [63:0] mul_result_unsigned;
    logic [63:0] mul_result_signed;
    logic [63:0] mul_result_signed_unsigned;
    // Division signals
    logic [31:0] div_result, rem_result;
    logic        div_by_zero;
    logic        div_overflow;
    logic [31:0] extended_a, extended_b;
    // Stage 1: Register inputs
    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            operand_a_q <= 32'b0;
            operand_b_q <= 32'b0;
            mul_op_q    <= MUL;
            valid_q     <= 1'b0;
        end else begin
            operand_a_q <= operand_a_i;
            operand_b_q <= operand_b_i;
            mul_op_q    <= mul_op_i;
            valid_q     <= valid_i;
        end
    end
    // ========================
    // Multiplication Logic
    // ========================
    // Unsigned multiplication (64-bit result)
    assign mul_result_unsigned = operand_a_q * operand_b_q;
    // Signed multiplication (64-bit result)
    assign mul_result_signed = $signed(operand_a_q) * $signed(operand_b_q);
    // Signed x Unsigned multiplication: sign-extend rs1 and zero-extend rs2 to 64 bits
    // explicitly. `$signed(a) * b` would be an unsigned multiply, because mixing
    // signed and unsigned operands makes the whole expression unsigned.
    assign mul_result_signed_unsigned = {{32{operand_a_q[31]}}, operand_a_q} *
                                        {32'b0, operand_b_q};
    // ========================
    // Division Logic
    // ========================
    // Detect the special cases defined by the RISC-V M extension:
    //   x / 0        -> DIV = -1 (all ones),   REM = dividend
    //   INT_MIN / -1 -> DIV = INT_MIN,         REM = 0   (signed overflow)
    // They are decoded explicitly so the result does not depend on how a tool
    // evaluates an overflowing signed division.
    assign div_by_zero  = (operand_b_q == 32'b0);
    assign div_overflow = (operand_a_q == 32'h8000_0000) && (operand_b_q == 32'hFFFF_FFFF);
    // Signed division
    always_comb begin
        if (div_by_zero) begin
            div_result = 32'hFFFFFFFF;  // Division by zero: return -1
            rem_result = operand_a_q;   // Remainder is the dividend
        end else if (div_overflow) begin
            div_result = 32'h8000_0000; // Overflow: quotient is INT_MIN
            rem_result = 32'b0;         // Overflow: remainder is zero
        end else begin
            div_result = $signed(operand_a_q) / $signed(operand_b_q);
            rem_result = $signed(operand_a_q) % $signed(operand_b_q);
        end
    end
    logic [31:0] div_result_unsigned, rem_result_unsigned;
    // Unsigned division
    always_comb begin
        if (div_by_zero) begin
            div_result_unsigned = 32'hFFFFFFFF;  // Division by zero: return maximum value
            rem_result_unsigned = operand_a_q;
        end else begin
            div_result_unsigned = operand_a_q / operand_b_q;
            rem_result_unsigned = operand_a_q % operand_b_q;
        end
    end
    // ========================
    // Result Multiplexer
    // ========================
    always_comb begin
        case (mul_op_q)
            MUL:    result_o = mul_result_unsigned[31:0];      // Lower 32 bits of unsigned multiply
            MULH:   result_o = mul_result_signed[63:32];       // Upper 32 bits of signed x signed
            MULHSU: result_o = mul_result_signed_unsigned[63:32];
            MULHU:  result_o = mul_result_unsigned[63:32];     // Upper 32 bits, unsigned multiply
            DIV:    result_o = div_result;                     // Signed division
            DIVU:   result_o = div_result_unsigned;            // Unsigned division
            REM:    result_o = rem_result;                     // Signed remainder
            REMU:   result_o = rem_result_unsigned;            // Unsigned remainder
            default: result_o = 32'b0;
        endcase
    end
    // Output valid signal (pipelined by one cycle)
    assign result_valid_o = valid_q;
    // Unit busy when processing (can be extended for multi-cycle operations)
    assign busy_o = valid_q;

endmodule : mul_div_unit
