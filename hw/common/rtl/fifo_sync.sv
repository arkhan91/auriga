// SPDX-License-Identifier: MIT
// Copyright (c) 2026 arkhan91
module sync_fifo #(
    parameter int DATA_WIDTH   = 8,
    parameter int DEPTH        = 16,
    localparam int COUNT_WIDTH = $clog2(DEPTH + 1)
) (
    input  logic                   clk,
    input  logic                   rst_n,

    // Write Interface
    input  logic                   wr_en,
    input  logic [DATA_WIDTH-1:0]  wr_data,
    output logic                   full,
    output logic                   overflow,   // wr_en rejected (full, no concurrent read)

    // Read Interface (registered output: rd_data valid 1 cycle after rd_en)
    input  logic                   rd_en,
    output logic [DATA_WIDTH-1:0]  rd_data,
    output logic                   empty,
    output logic                   underflow,  // rd_en while empty

    // Status Interface
    output logic [COUNT_WIDTH-1:0] fifo_count
);

    // ------------------------------------------------------------------
    // Parameter checks
    // ------------------------------------------------------------------
    if (DEPTH < 1)      $fatal(1, "sync_fifo: DEPTH must be >= 1");
    if (DATA_WIDTH < 1) $fatal(1, "sync_fifo: DATA_WIDTH must be >= 1");

    localparam int ADDR_WIDTH = (DEPTH > 1) ? $clog2(DEPTH) : 1;

    // ------------------------------------------------------------------
    // Storage and pointers
    // ------------------------------------------------------------------
    logic [DATA_WIDTH-1:0]  mem [0:DEPTH-1];
    logic [ADDR_WIDTH-1:0]  wr_ptr, rd_ptr;
    logic [COUNT_WIDTH-1:0] count;

    function automatic logic [ADDR_WIDTH-1:0] ptr_next(input logic [ADDR_WIDTH-1:0] ptr);
        return (ptr == ADDR_WIDTH'(DEPTH - 1)) ? '0 : ADDR_WIDTH'(ptr + 1'b1);
    endfunction

    // ------------------------------------------------------------------
    // Valid operation qualifiers
    // Write is allowed when full only if a read happens in the same cycle.
    // ------------------------------------------------------------------
    logic valid_wr, valid_rd;

    assign valid_wr = wr_en && (!full || rd_en);
    assign valid_rd = rd_en && !empty;

    // ------------------------------------------------------------------
    // Status flags
    // ------------------------------------------------------------------
    assign empty      = (count == '0);
    assign full       = (count == COUNT_WIDTH'(DEPTH));
    assign fifo_count = count;

    // ------------------------------------------------------------------
    // Memory write (no reset -> clean RAM inference)
    // ------------------------------------------------------------------
    always_ff @(posedge clk) begin
        if (valid_wr)
            mem[wr_ptr] <= wr_data;
    end

    // ------------------------------------------------------------------
    // Write pointer and overflow flag
    // ------------------------------------------------------------------
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            wr_ptr   <= '0;
            overflow <= 1'b0;
        end else begin
            overflow <= wr_en && !valid_wr;
            if (valid_wr)
                wr_ptr <= ptr_next(wr_ptr);
        end
    end

    // ------------------------------------------------------------------
    // Read pointer, registered read data, and underflow flag
    // Read-before-write: when full and wr/rd are simultaneous, rd_data
    // gets the old entry at rd_ptr while the new data overwrites it.
    // ------------------------------------------------------------------
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            rd_ptr    <= '0;
            rd_data   <= '0;
            underflow <= 1'b0;
        end else begin
            underflow <= rd_en && !valid_rd;
            if (valid_rd) begin
                rd_data <= mem[rd_ptr];
                rd_ptr  <= ptr_next(rd_ptr);
            end
        end
    end

    // ------------------------------------------------------------------
    // Occupancy counter
    // ------------------------------------------------------------------
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n)
            count <= '0;
        else if (valid_wr && !valid_rd)
            count <= count + 1'b1;
        else if (valid_rd && !valid_wr)
            count <= count - 1'b1;
    end

endmodule