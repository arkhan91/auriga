// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
`timescale 1ns/1ps

// Compares the implementations of mul_div_unit (single-cycle STYLE = 1, serial STYLE = 0
// and DSP multiply + serial divide STYLE = 2) with a behavioral model of RV32M on every
// operation, for all pairs of corner-case operands plus random operands. Also checks the
// handshake: busy_o is high from the cycle after the request through the cycle with
// result_valid_o.
module mul_div_tb;
    import core_pkg::*;

    localparam int unsigned RANDOM_PER_OP = 1500;

    logic clk = 1'b0;
    logic arst_n = 1'b0;
    always #5 clk = ~clk;

    logic [31:0] a, b;
    mul_op_t     op;
    logic        start;

    logic [31:0] fast_result, serial_result, dsp_result;
    logic        fast_valid, serial_valid, dsp_valid, fast_busy, serial_busy, dsp_busy;

    mul_div_unit #(.STYLE(1)) u_fast (
        .clk_i(clk), .arst_ni(arst_n), .operand_a_i(a), .operand_b_i(b), .mul_op_i(op),
        .valid_i(start), .result_o(fast_result), .result_valid_o(fast_valid), .busy_o(fast_busy));

    mul_div_unit #(.STYLE(0)) u_serial (
        .clk_i(clk), .arst_ni(arst_n), .operand_a_i(a), .operand_b_i(b), .mul_op_i(op),
        .valid_i(start), .result_o(serial_result), .result_valid_o(serial_valid), .busy_o(serial_busy));

    mul_div_unit #(.STYLE(2)) u_dsp (
        .clk_i(clk), .arst_ni(arst_n), .operand_a_i(a), .operand_b_i(b), .mul_op_i(op),
        .valid_i(start), .result_o(dsp_result), .result_valid_o(dsp_valid), .busy_o(dsp_busy));

    function automatic logic [31:0] model(input mul_op_t o, input logic [31:0] x, input logic [31:0] y);
        logic [63:0] product;
        case (o)
            MUL:    begin product = {32'b0, x} * {32'b0, y};                       return product[31:0];  end
            MULH:   begin product = {{32{x[31]}}, x} * {{32{y[31]}}, y};          return product[63:32]; end
            MULHSU: begin product = {{32{x[31]}}, x} * {32'b0, y};                return product[63:32]; end
            MULHU:  begin product = {32'b0, x} * {32'b0, y};                       return product[63:32]; end
            DIV: begin
                if (y == 32'b0) return 32'hFFFF_FFFF;
                if (x == 32'h8000_0000 && y == 32'hFFFF_FFFF) return 32'h8000_0000;
                return 32'($signed(x) / $signed(y));
            end
            DIVU:   return (y == 32'b0) ? 32'hFFFF_FFFF : x / y;
            REM: begin
                if (y == 32'b0) return x;
                if (x == 32'h8000_0000 && y == 32'hFFFF_FFFF) return 32'b0;
                return 32'($signed(x) % $signed(y));
            end
            default: return (y == 32'b0) ? x : x % y;   // REMU
        endcase
    endfunction

    // Length of the last busy period of each unit: the pipeline freezes for this many cycles.
    int unsigned fast_run_q, serial_run_q, dsp_run_q, fast_last_q, serial_last_q, dsp_last_q;
    always @(posedge clk) begin
        if (fast_busy) fast_run_q <= fast_run_q + 1;
        else if (fast_run_q != 0) begin fast_last_q <= fast_run_q; fast_run_q <= 0; end
        if (serial_busy) serial_run_q <= serial_run_q + 1;
        else if (serial_run_q != 0) begin serial_last_q <= serial_run_q; serial_run_q <= 0; end
        if (dsp_busy) dsp_run_q <= dsp_run_q + 1;
        else if (dsp_run_q != 0) begin dsp_last_q <= dsp_run_q; dsp_run_q <= 0; end
    end
    initial begin
        fast_run_q = 0; serial_run_q = 0; dsp_run_q = 0;
        fast_last_q = 0; serial_last_q = 0; dsp_last_q = 0;
    end

    int unsigned checked = 0;

    task automatic run_case(input mul_op_t o, input logic [31:0] x, input logic [31:0] y);
        logic [31:0] expected;
        bit          fast_done, serial_done, dsp_done;
        int unsigned waited, dsp_expected;
        expected = model(o, x, y);
        dsp_expected = (o inside {MUL, MULH, MULHSU, MULHU}) ? 2 : 33;
        @(negedge clk);
        a = x; b = y; op = o; start = 1'b1;
        @(negedge clk);
        start = 1'b0;
        a = '0; b = '0;                       // operands are not held after the request
        fast_done = 1'b0; serial_done = 1'b0; dsp_done = 1'b0; waited = 0;
        while (!(fast_done && serial_done && dsp_done)) begin
            #1;
            if (!fast_done && fast_valid) begin
                if (fast_result !== expected)
                    $fatal(1, "MUL_DIV_FAIL fast op=%0d a=%08x b=%08x got=%08x expected=%08x",
                           o, x, y, fast_result, expected);
                if (!fast_busy) $fatal(1, "MUL_DIV_FAIL fast busy low with result_valid");
                fast_done = 1'b1;
            end
            if (!serial_done && serial_valid) begin
                if (serial_result !== expected)
                    $fatal(1, "MUL_DIV_FAIL serial op=%0d a=%08x b=%08x got=%08x expected=%08x",
                           o, x, y, serial_result, expected);
                if (!serial_busy) $fatal(1, "MUL_DIV_FAIL serial busy low with result_valid");
                serial_done = 1'b1;
            end
            if (!dsp_done && dsp_valid) begin
                if (dsp_result !== expected)
                    $fatal(1, "MUL_DIV_FAIL dsp op=%0d a=%08x b=%08x got=%08x expected=%08x",
                           o, x, y, dsp_result, expected);
                if (!dsp_busy) $fatal(1, "MUL_DIV_FAIL dsp busy low with result_valid");
                dsp_done = 1'b1;
            end
            if (!fast_done && !fast_busy) $fatal(1, "MUL_DIV_FAIL fast idle before the result");
            if (!serial_done && !serial_busy) $fatal(1, "MUL_DIV_FAIL serial idle before the result");
            if (!dsp_done && !dsp_busy) $fatal(1, "MUL_DIV_FAIL dsp idle before the result");
            @(negedge clk);
            if (++waited > 40) $fatal(1, "MUL_DIV_FAIL timeout op=%0d a=%08x b=%08x", o, x, y);
        end
        #1;
        if (fast_busy || serial_busy || dsp_busy) begin
            @(negedge clk);
            #1;
            if (fast_busy || serial_busy || dsp_busy)
                $fatal(1, "MUL_DIV_FAIL unit stays busy after the result");
        end
        @(negedge clk);
        if (fast_last_q != 1 || serial_last_q != 33 || dsp_last_q != dsp_expected)
            $fatal(1, "MUL_DIV_FAIL frozen cycles fast=%0d (expected 1) serial=%0d (expected 33) dsp=%0d (expected %0d)",
                   fast_last_q, serial_last_q, dsp_last_q, dsp_expected);
        checked++;
    endtask

    localparam int unsigned CORNERS = 12;
    logic [31:0] corner [CORNERS] = '{32'h0, 32'h1, 32'h2, 32'h3, 32'h7FFF_FFFF, 32'h8000_0000,
                                      32'h8000_0001, 32'hFFFF_FFFF, 32'hFFFF_FFFE, 32'h0000_FFFF,
                                      32'h1234_5678, 32'hDEAD_BEEF};

    initial begin
        a = '0; b = '0; op = MUL; start = 1'b0;
        repeat (3) @(negedge clk);
        arst_n = 1'b1;
        @(negedge clk);

        for (int o = 0; o < 8; o++)
            for (int i = 0; i < CORNERS; i++)
                for (int j = 0; j < CORNERS; j++)
                    run_case(mul_op_t'(o), corner[i], corner[j]);

        for (int o = 0; o < 8; o++)
            for (int n = 0; n < RANDOM_PER_OP; n++)
                run_case(mul_op_t'(o), $urandom, ($urandom % 4 == 0) ? 32'($urandom % 64) : $urandom);

        $display("MUL_DIV_PASS %0d operations: single-cycle (1 frozen cycle), serial (33), DSP + serial (mul 2, div 33)",
                 checked);
        $finish;
    end

    initial begin
        #(10 * 1000000);
        $fatal(1, "MUL_DIV_FAIL global timeout");
    end
endmodule : mul_div_tb
