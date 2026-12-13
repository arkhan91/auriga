// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91

// **************************************************************************************
// Module: fifo_scd
// Description:
//     Parameterized FIFO buffer with configurable data width, depth, and
//     programmable almost-full / almost-empty watermark thresholds, along with
//     `overflow_o` and `underflow_o` status indicators.
//
// Parameters:
//     WIDTH        - Width of each stored data word in bits (must be >= 1; default: 32).
//     DEPTH        - Number of storage entries in the FIFO (must be >= 1; default: 16).
//     ALMOST_FULL  - Occupancy threshold at which `fifo_almost_full_o` asserts
//                    (default: `DEPTH - 1`).
//     ALMOST_EMPTY - Occupancy threshold at which `fifo_almost_empty_o` asserts
//                    (default: 1).
//
// Ports:
//     wclk_i             [INPUT]  - Write clock signal.
//     warst_ni           [INPUT]  - Asynchronous active-low write reset.
//     wdata_i            [INPUT]  - Write data word.
//     wen_i              [INPUT]  - Write request strobe.
//     full_o             [OUTPUT] - Asserted when the FIFO is full (`count == DEPTH`).
//     fifo_almost_full_o [OUTPUT] - Asserted when `count >= ALMOST_FULL`.
//     overflow_o         [OUTPUT] - Asserted when a write is attempted while full
//                                   (without a concurrent read).
//     rclk_i             [INPUT]  - Read clock signal.
//     rarst_ni           [INPUT]  - Asynchronous active-low read reset.
//     ren_i              [INPUT]  - Read request strobe.
//     rdata_o            [OUTPUT] - Registered read data word.
//     empty_o            [OUTPUT] - Asserted when the FIFO is empty (`count == 0`).
//     fifo_almost_empty_o[OUTPUT] - Asserted when `count <= ALMOST_EMPTY`.
//     underflow_o        [OUTPUT] - Asserted when a read is attempted while empty.
//
// Notes:
//     - The original comment noted "SAME CLK DOMAIN", while the port list provides
//       separate `wclk_i`/`warst_ni` and `rclk_i`/`rarst_ni` pins. This rework
//       keeps `wptr_q` on `wclk_i` and `rptr_q` on `rclk_i`; if `wclk_i` and
//       `rclk_i` run asynchronously, add CDC pointer synchronizers.
// **************************************************************************************

module fifo_scd #(
    parameter int unsigned WIDTH        = 32,
    parameter int unsigned DEPTH        = 16,
    parameter int unsigned ALMOST_FULL  = DEPTH - 1,
    parameter int unsigned ALMOST_EMPTY = 1
) (
    input  logic              wclk_i,
    input  logic              warst_ni,
    input  logic [WIDTH-1:0]  wdata_i,
    input  logic              wen_i,
    output logic              full_o,
    output logic              fifo_almost_full_o,
    output logic              overflow_o,

    input  logic              rclk_i,
    input  logic              rarst_ni,
    input  logic              ren_i,
    output logic [WIDTH-1:0]  rdata_o,
    output logic              empty_o,
    output logic              fifo_almost_empty_o,
    output logic              underflow_o
);

    localparam int unsigned ADDR_WIDTH  = (DEPTH > 1) ? $clog2(DEPTH) : 1;
    localparam int unsigned COUNT_WIDTH = $clog2(DEPTH + 1);

    initial begin : p_param_check
        if (WIDTH < 1) begin
            $fatal(1, "fifo_scd: WIDTH must be >= 1 (got %0d)", WIDTH);
        end
        if (DEPTH < 1) begin
            $fatal(1, "fifo_scd: DEPTH must be >= 1 (got %0d)", DEPTH);
        end
        if (ALMOST_FULL > DEPTH) begin
            $fatal(1, "fifo_scd: ALMOST_FULL (%0d) must be <= DEPTH (%0d)", ALMOST_FULL, DEPTH);
        end
        if (ALMOST_EMPTY > DEPTH) begin
            $fatal(1, "fifo_scd: ALMOST_EMPTY (%0d) must be <= DEPTH (%0d)", ALMOST_EMPTY, DEPTH);
        end
    end

    logic [WIDTH-1:0]       mem_q [0:DEPTH-1];
    logic [ADDR_WIDTH-1:0]  wptr_q, rptr_q;
    logic [COUNT_WIDTH-1:0] count_q;
    logic [WIDTH-1:0]       rdata_q;
    logic                   overflow_q, underflow_q;

    logic valid_wr;
    logic valid_rd;

    function automatic logic [ADDR_WIDTH-1:0] ptr_next(
        input logic [ADDR_WIDTH-1:0] ptr
    );
        if (ptr == ADDR_WIDTH'(DEPTH - 1)) begin
            return '0;
        end
        return ptr + ADDR_WIDTH'(1);
    endfunction

    assign empty_o             = (count_q == '0);
    assign full_o              = (count_q == COUNT_WIDTH'(DEPTH));
    assign fifo_almost_full_o  = (count_q >= COUNT_WIDTH'(ALMOST_FULL));
    assign fifo_almost_empty_o = (count_q <= COUNT_WIDTH'(ALMOST_EMPTY));

    assign valid_wr = wen_i && (!full_o || ren_i);
    assign valid_rd = ren_i && !empty_o;

    assign rdata_o     = rdata_q;
    assign overflow_o  = overflow_q;
    assign underflow_o = underflow_q;

    // Write data into memory on valid write
    always_ff @(posedge wclk_i) begin
        if (valid_wr) begin
            mem_q[wptr_q] <= wdata_i;
        end
    end

    // Write pointer and overflow flag
    always_ff @(posedge wclk_i or negedge warst_ni) begin
        if (!warst_ni) begin
            wptr_q     <= '0;
            overflow_q <= 1'b0;
        end else begin
            overflow_q <= wen_i && !valid_wr;
            if (valid_wr) begin
                wptr_q <= ptr_next(wptr_q);
            end
        end
    end

    // Read pointer, registered read data, and underflow flag
    always_ff @(posedge rclk_i or negedge rarst_ni) begin
        if (!rarst_ni) begin
            rptr_q      <= '0;
            rdata_q     <= '0;
            underflow_q <= 1'b0;
        end else begin
            underflow_q <= ren_i && !valid_rd;
            if (valid_rd) begin
                rdata_q <= mem_q[rptr_q];
                rptr_q  <= ptr_next(rptr_q);
            end
        end
    end

    // Occupancy counter
    always_ff @(posedge wclk_i or negedge warst_ni) begin
        if (!warst_ni) begin
            count_q <= '0;
        end else if (valid_wr && !valid_rd) begin
            count_q <= count_q + COUNT_WIDTH'(1);
        end else if (valid_rd && !valid_wr) begin
            count_q <= count_q - COUNT_WIDTH'(1);
        end
    end

endmodule : fifo_scd