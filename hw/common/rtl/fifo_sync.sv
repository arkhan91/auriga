// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91

// **************************************************************************************
// Module: sync_fifo
// Description:
//     Parameterized synchronous FIFO with registered read data (`rd_data` is
//     valid one clock cycle after an accepted `rd_en`), occupancy counter
//     (`fifo_count`), and single-cycle `overflow` / `underflow` error flags.
//
// Parameters:
//     DATA_WIDTH  - Width of each stored data word in bits (must be >= 1).
//     DEPTH       - Number of storage entries in the FIFO (must be >= 1).
//     COUNT_WIDTH - Local width of `fifo_count` (`$clog2(DEPTH + 1)`).
//
// Ports:
//     clk        [INPUT]  - System clock (rising-edge triggered).
//     rst_n      [INPUT]  - Asynchronous active-low reset.
//     wr_en      [INPUT]  - Write request strobe.
//     wr_data    [INPUT]  - Data word to write on an accepted write.
//     full       [OUTPUT] - Asserted when `fifo_count == DEPTH`.
//     overflow   [OUTPUT] - Pulsed high for one cycle when `wr_en` is asserted
//                           without an accepted write (full and not reading).
//     rd_en      [INPUT]  - Read request strobe.
//     rd_data    [OUTPUT] - Registered output data; updates one cycle after an
//                           accepted read (`rd_en && !empty`).
//     empty      [OUTPUT] - Asserted when `fifo_count == 0`.
//     underflow  [OUTPUT] - Pulsed high for one cycle when `rd_en` is asserted
//                           while `empty` is high.
//     fifo_count [OUTPUT] - Current number of unread entries stored in the FIFO.
//
// Notes:
//     - Simultaneous read and write is permitted:
//         * When not full and not empty, both `wr_ptr` and `rd_ptr` advance and
//           `fifo_count` remains unchanged.
//         * When `full` and `rd_en` are both high, the current entry at `rd_ptr`
//           is read out (`rd_data`), while `wr_data` is written into `wr_ptr`
//           and `fifo_count` stays at `DEPTH`.
//     - `mem` has no reset so synthesis tools can infer block RAM / distributed RAM.
// **************************************************************************************

module sync_fifo #(
    parameter  int          DATA_WIDTH  = 8,
    parameter  int          DEPTH       = 16,
    localparam int          COUNT_WIDTH = $clog2(DEPTH + 1)
) (
    input  logic                   clk,
    input  logic                   rst_n,

    // Write interface
    input  logic                   wr_en,
    input  logic [DATA_WIDTH-1:0]  wr_data,
    output logic                   full,
    output logic                   overflow,

    // Read interface (registered output: rd_data valid 1 cycle after rd_en)
    input  logic                   rd_en,
    output logic [DATA_WIDTH-1:0]  rd_data,
    output logic                   empty,
    output logic                   underflow,

    // Status interface
    output logic [COUNT_WIDTH-1:0] fifo_count
);

    initial begin : p_param_check
        if (DEPTH < 1) begin
            $fatal(1, "sync_fifo: DEPTH must be >= 1 (got %0d)", DEPTH);
        end
        if (DATA_WIDTH < 1) begin
            $fatal(1, "sync_fifo: DATA_WIDTH must be >= 1 (got %0d)", DATA_WIDTH);
        end
    end

    localparam int ADDR_WIDTH = (DEPTH > 1) ? $clog2(DEPTH) : 1;

    logic [DATA_WIDTH-1:0]  mem [0:DEPTH-1];
    logic [ADDR_WIDTH-1:0]  wr_ptr_q, rd_ptr_q;
    logic [COUNT_WIDTH-1:0] count_q;
    logic                   overflow_q, underflow_q;
    logic [DATA_WIDTH-1:0]  rd_data_q;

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

    assign empty      = (count_q == '0);
    assign full       = (count_q == COUNT_WIDTH'(DEPTH));
    assign fifo_count = count_q;

    assign valid_wr = wr_en && (!full || rd_en);
    assign valid_rd = rd_en && !empty;

    assign overflow  = overflow_q;
    assign underflow = underflow_q;
    assign rd_data   = rd_data_q;

    // Storage write (unreset for clean RAM inference)
    always_ff @(posedge clk) begin
        if (valid_wr) begin
            mem[wr_ptr_q] <= wr_data;
        end
    end

    // Write pointer and overflow flag
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            wr_ptr_q   <= '0;
            overflow_q <= 1'b0;
        end else begin
            overflow_q <= wr_en && !valid_wr;
            if (valid_wr) begin
                wr_ptr_q <= ptr_next(wr_ptr_q);
            end
        end
    end

    // Read pointer, registered read data, and underflow flag
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            rd_ptr_q    <= '0;
            rd_data_q   <= '0;
            underflow_q <= 1'b0;
        end else begin
            underflow_q <= rd_en && !valid_rd;
            if (valid_rd) begin
                rd_data_q <= mem[rd_ptr_q];
                rd_ptr_q  <= ptr_next(rd_ptr_q);
            end
        end
    end

    // Occupancy counter
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            count_q <= '0;
        end else if (valid_wr && !valid_rd) begin
            count_q <= count_q + COUNT_WIDTH'(1);
        end else if (valid_rd && !valid_wr) begin
            count_q <= count_q - COUNT_WIDTH'(1);
        end
    end

endmodule : sync_fifo