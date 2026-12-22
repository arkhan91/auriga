// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91

/***************************************************************************************
File name     : mul_div_unit.sv
Project       : Auriga
Language      : SystemVerilog
Description   : Multiply/divide unit for the M extension (or Zmmul).
                STYLE = 1  single-cycle datapath: operands are registered and the
                           result is produced one cycle later (the pipeline freezes for
                           that one cycle). The divider is combinational: it is the
                           longest path of the core by far (about 100 ns in a 7-series
                           FPGA) and large in silicon.
                STYLE = 0  serial datapath: a shift-add multiplier and a restoring
                           divider that take 32 iterations. Small; the pipeline freezes
                           for 33 cycles per instruction.
                STYLE = 2  FPGA-friendly: multiply on DSP blocks with registered operands
                           and product (the pipeline freezes for 2 cycles), divide with
                           the serial restoring divider (33 cycles).
                All give the same results, including division by zero (quotient all
                ones, remainder = dividend) and INT_MIN / -1.
                Interface: `valid_i` starts an operation (one pulse, the unit is idle).
                `busy_o` is high from the next cycle until the cycle in which
                `result_valid_o` is high; `result_o` is valid in that last cycle.
***************************************************************************************/

import core_pkg::*;

module mul_div_unit #(
    parameter int unsigned STYLE = 1       // 1 single-cycle, 0 serial, 2 DSP multiply + serial divide
) (
    input  logic                clk_i,
    input  logic                arst_ni,
    input  logic [31:0]         operand_a_i,      // First operand
    input  logic [31:0]         operand_b_i,      // Second operand
    input  mul_op_t             mul_op_i,         // Operation type
    input  logic                valid_i,          // Start an operation
    output logic [31:0]         result_o,         // Result output
    output logic                result_valid_o,   // Result valid (last busy cycle)
    output logic                busy_o            // Unit busy
);

    if (STYLE == 1) begin : gen_single_cycle
        logic [31:0] operand_a_q, operand_b_q;
        mul_op_t     mul_op_q;
        logic        valid_q;
        logic [63:0] mul_result_unsigned;
        logic [63:0] mul_result_signed;
        logic [63:0] mul_result_signed_unsigned;
        logic [31:0] div_result, rem_result;
        logic        div_by_zero;
        logic        div_overflow;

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

        assign mul_result_unsigned = operand_a_q * operand_b_q;
        assign mul_result_signed   = $signed(operand_a_q) * $signed(operand_b_q);
        // Sign-extend rs1 and zero-extend rs2 explicitly: `$signed(a) * b` would be an
        // unsigned multiply, because mixing signed and unsigned operands makes the whole
        // expression unsigned.
        assign mul_result_signed_unsigned = {{32{operand_a_q[31]}}, operand_a_q} *
                                            {32'b0, operand_b_q};

        // Special cases defined by the M extension are decoded explicitly so the result
        // does not depend on how a tool evaluates an overflowing signed division.
        //   x / 0        -> DIV = -1 (all ones),   REM = dividend
        //   INT_MIN / -1 -> DIV = INT_MIN,         REM = 0
        assign div_by_zero  = (operand_b_q == 32'b0);
        assign div_overflow = (operand_a_q == 32'h8000_0000) && (operand_b_q == 32'hFFFF_FFFF);

        always_comb begin
            if (div_by_zero) begin
                div_result = 32'hFFFFFFFF;
                rem_result = operand_a_q;
            end else if (div_overflow) begin
                div_result = 32'h8000_0000;
                rem_result = 32'b0;
            end else begin
                div_result = $signed(operand_a_q) / $signed(operand_b_q);
                rem_result = $signed(operand_a_q) % $signed(operand_b_q);
            end
        end

        logic [31:0] div_result_unsigned, rem_result_unsigned;
        always_comb begin
            if (div_by_zero) begin
                div_result_unsigned = 32'hFFFFFFFF;
                rem_result_unsigned = operand_a_q;
            end else begin
                div_result_unsigned = operand_a_q / operand_b_q;
                rem_result_unsigned = operand_a_q % operand_b_q;
            end
        end

        always_comb begin
            case (mul_op_q)
                MUL:    result_o = mul_result_unsigned[31:0];
                MULH:   result_o = mul_result_signed[63:32];
                MULHSU: result_o = mul_result_signed_unsigned[63:32];
                MULHU:  result_o = mul_result_unsigned[63:32];
                DIV:    result_o = div_result;
                DIVU:   result_o = div_result_unsigned;
                REM:    result_o = rem_result;
                REMU:   result_o = rem_result_unsigned;
                default: result_o = 32'b0;
            endcase
        end

        assign result_valid_o = valid_q;
        assign busy_o         = valid_q;

    end else begin : gen_serial
        // STYLE 0: every operation is serial. STYLE 2: only divide / remainder are serial,
        // multiplications go to the DSP path below.
        localparam bit DSP_MUL = (STYLE == 2);

        typedef enum logic [1:0] {S_IDLE, S_RUN, S_DONE} state_t;

        state_t      state_q;
        logic [5:0]  count_q;
        mul_op_t     op_q;
        logic [31:0] a_q;           // original dividend (remainder of a division by zero)
        logic [31:0] m_q;           // multiplicand, or divisor magnitude
        logic [63:0] p_q;           // multiply: partial product; divide: {remainder, quotient}
        logic        neg_q;         // negate the product / quotient
        logic        rneg_q;        // negate the remainder
        logic        b_zero_q;

        logic        a_signed, b_signed, a_neg, b_neg;
        logic [31:0] a_abs, b_abs;

        assign a_signed = (mul_op_i == MULH) || (mul_op_i == MULHSU) ||
                          (mul_op_i == DIV)  || (mul_op_i == REM);
        assign b_signed = (mul_op_i == MULH) || (mul_op_i == DIV) || (mul_op_i == REM);
        assign a_neg    = a_signed && operand_a_i[31];
        assign b_neg    = b_signed && operand_b_i[31];
        assign a_abs    = a_neg ? (~operand_a_i + 32'd1) : operand_a_i;
        assign b_abs    = b_neg ? (~operand_b_i + 32'd1) : operand_b_i;

        // One multiply step: add the multiplicand when the low bit is set, shift right.
        logic [32:0] mul_sum;
        assign mul_sum = {1'b0, p_q[63:32]} + (p_q[0] ? {1'b0, m_q} : 33'b0);

        // One divide step: shift the remainder left bringing in the next dividend bit,
        // subtract the divisor when it fits.
        logic [32:0] div_shift;
        logic        div_fits;
        logic [32:0] div_diff;
        assign div_shift = p_q[63:31];
        assign div_fits  = (div_shift >= {1'b0, m_q});
        assign div_diff  = div_shift - {1'b0, m_q};

        always_ff @(posedge clk_i or negedge arst_ni) begin
            if (!arst_ni) begin
                state_q  <= S_IDLE;
                count_q  <= '0;
                op_q     <= MUL;
                a_q      <= '0;
                m_q      <= '0;
                p_q      <= '0;
                neg_q    <= 1'b0;
                rneg_q   <= 1'b0;
                b_zero_q <= 1'b0;
            end else begin
                case (state_q)
                    S_IDLE: begin
                        if (valid_i && !(DSP_MUL && !mul_op_i[2])) begin
                            state_q  <= S_RUN;
                            count_q  <= '0;
                            op_q     <= mul_op_i;
                            a_q      <= operand_a_i;
                            b_zero_q <= (operand_b_i == 32'b0);
                            neg_q    <= a_neg ^ b_neg;
                            rneg_q   <= a_neg;
                            if (mul_op_i[2]) begin          // divide / remainder
                                m_q <= b_abs;
                                p_q <= {32'b0, a_abs};
                            end else begin                  // multiply
                                m_q <= a_abs;
                                p_q <= {32'b0, b_abs};
                            end
                        end
                    end
                    S_RUN: begin
                        if (op_q[2])
                            p_q <= {div_fits ? div_diff[31:0] : div_shift[31:0], p_q[30:0], div_fits};
                        else
                            p_q <= {mul_sum, p_q[31:1]};
                        count_q <= count_q + 6'd1;
                        if (count_q == 6'd31)
                            state_q <= S_DONE;
                    end
                    default: state_q <= S_IDLE;     // S_DONE: result consumed
                endcase
            end
        end

        logic [63:0] product;
        logic [31:0] quotient, remainder;
        logic [31:0] serial_result;
        assign product   = neg_q  ? (~p_q + 64'd1) : p_q;
        assign quotient  = neg_q  ? (~p_q[31:0] + 32'd1) : p_q[31:0];
        assign remainder = rneg_q ? (~p_q[63:32] + 32'd1) : p_q[63:32];

        always_comb begin
            case (op_q)
                MUL:    serial_result = p_q[31:0];
                MULH,
                MULHSU,
                MULHU:  serial_result = product[63:32];
                DIV,
                DIVU:   serial_result = b_zero_q ? 32'hFFFF_FFFF : quotient;
                REM,
                REMU:   serial_result = b_zero_q ? a_q : remainder;
                default: serial_result = 32'b0;
            endcase
        end

        if (DSP_MUL) begin : gen_dsp_mul
            // Operand and product registers have no reset so that synthesis can absorb
            // them into the DSP blocks.
            logic signed [32:0] a_ext_q, b_ext_q;
            logic signed [65:0] product_q;
            mul_op_t            mul_op_q;
            logic               stage1_q, stage2_q;

            always_ff @(posedge clk_i) begin
                if (valid_i && !mul_op_i[2]) begin
                    a_ext_q  <= {a_signed && operand_a_i[31], operand_a_i};
                    b_ext_q  <= {b_signed && operand_b_i[31], operand_b_i};
                    mul_op_q <= mul_op_i;
                end
                product_q <= a_ext_q * b_ext_q;
            end

            always_ff @(posedge clk_i or negedge arst_ni) begin
                if (!arst_ni) begin
                    stage1_q <= 1'b0;
                    stage2_q <= 1'b0;
                end else begin
                    stage1_q <= valid_i && !mul_op_i[2];
                    stage2_q <= stage1_q;
                end
            end

            assign result_o       = stage2_q ? ((mul_op_q == MUL) ? product_q[31:0]
                                                                  : product_q[63:32])
                                             : serial_result;
            assign result_valid_o = stage2_q || (state_q == S_DONE);
            assign busy_o         = stage1_q || stage2_q || (state_q != S_IDLE);
        end else begin : gen_no_dsp_mul
            assign result_o       = serial_result;
            assign result_valid_o = (state_q == S_DONE);
            assign busy_o         = (state_q != S_IDLE);
        end
    end

endmodule : mul_div_unit
