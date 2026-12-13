// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
module sync_fifo_formal #(
    parameter int DATA_WIDTH   = 8,
    parameter int DEPTH        = 16,
    localparam int COUNT_WIDTH = $clog2(DEPTH + 1),
    localparam int ADDR_WIDTH  = (DEPTH > 1) ? $clog2(DEPTH) : 1
) (
    input logic                   clk,
    input logic                   rst_n,
    input logic                   wr_en,
    input logic [DATA_WIDTH-1:0]  wr_data,
    input logic                   full,
    input logic                   overflow,
    input logic                   rd_en,
    input logic [DATA_WIDTH-1:0]  rd_data,
    input logic                   empty,
    input logic                   underflow,
    input logic [COUNT_WIDTH-1:0] fifo_count,
    // White-box visibility (needed for inductive invariants)
    input logic [ADDR_WIDTH-1:0]  wr_ptr,
    input logic [ADDR_WIDTH-1:0]  rd_ptr,
    input logic [DATA_WIDTH-1:0]  mem [0:DEPTH-1]
);

    default clocking cb @(posedge clk); endclocking
    default disable iff (!rst_n);

    // -------------------------------------------------------------------------
    // Initial reset constraint (flag must NOT be reset by rst_n)
    // -------------------------------------------------------------------------
    logic f_past_valid = 1'b0;
    always_ff @(posedge clk) f_past_valid <= 1'b1;

    assume_init_reset: assume property (@(posedge clk) disable iff (1'b0)
        !f_past_valid |-> !rst_n
    );

    // -------------------------------------------------------------------------
    // 1. Reset & status flag consistency
    // -------------------------------------------------------------------------
    a_reset_state: assert property (@(posedge clk) disable iff (1'b0)
        !rst_n |-> (empty && !full && !overflow && !underflow && (fifo_count == '0))
    );

    a_count_bounds:     assert property (fifo_count <= COUNT_WIDTH'(DEPTH));
    a_empty_flag:       assert property (empty == (fifo_count == '0));
    a_full_flag:        assert property (full  == (fifo_count == COUNT_WIDTH'(DEPTH)));
    a_mutex_full_empty: assert property (!(full && empty));

    // -------------------------------------------------------------------------
    // 2. Counter transitions & error flags
    // -------------------------------------------------------------------------
    logic valid_wr, valid_rd;
    assign valid_wr = wr_en && (!full || rd_en);
    assign valid_rd = rd_en && !empty;

    a_count_inc:  assert property ((valid_wr && !valid_rd) |=> fifo_count == $past(fifo_count) + 1'b1);
    a_count_dec:  assert property ((!valid_wr && valid_rd) |=> fifo_count == $past(fifo_count) - 1'b1);
    a_count_hold: assert property ((valid_wr == valid_rd)  |=> fifo_count == $past(fifo_count));

    a_overflow_check:     assert property ((wr_en && full && !rd_en)   |=> overflow);
    a_no_false_overflow:  assert property (!(wr_en && full && !rd_en)  |=> !overflow);
    a_underflow_check:    assert property ((rd_en && empty)            |=> underflow);
    a_no_false_underflow: assert property (!(rd_en && empty)           |=> !underflow);

    // rd_data only changes on an accepted read
    a_rd_data_stable: assert property (!valid_rd |=> $stable(rd_data));

    // -------------------------------------------------------------------------
    // 3. Two-packet tracking (data integrity + ordering)
    // -------------------------------------------------------------------------
    (* anyconst *) logic [DATA_WIDTH-1:0] f_data_1;
    (* anyconst *) logic [DATA_WIDTH-1:0] f_data_2;
    assume_stable_d1: assume property (@(posedge clk) disable iff (1'b0) $stable(f_data_1));
    assume_stable_d2: assume property (@(posedge clk) disable iff (1'b0) $stable(f_data_2));

    (* anyseq *) logic f_capture_1;
    (* anyseq *) logic f_capture_2;

    logic [COUNT_WIDTH-1:0] f_dist_1, f_dist_2;
    logic                   f_in_fifo_1, f_in_fifo_2;
    logic                   f_seen_1, f_seen_2;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            f_in_fifo_1 <= 1'b0;  f_in_fifo_2 <= 1'b0;
            f_seen_1    <= 1'b0;  f_seen_2    <= 1'b0;
            f_dist_1    <= '0;    f_dist_2    <= '0;
        end else begin
            // Packet 1
            if (valid_wr && (wr_data == f_data_1) && f_capture_1 && !f_seen_1) begin
                f_in_fifo_1 <= 1'b1;
                f_seen_1    <= 1'b1;
                f_dist_1    <= valid_rd ? (fifo_count - 1'b1) : fifo_count;
            end else if (f_in_fifo_1 && valid_rd) begin
                if (f_dist_1 == '0) f_in_fifo_1 <= 1'b0;
                else                f_dist_1    <= f_dist_1 - 1'b1;
            end

            // Packet 2 (strictly after packet 1 was captured)
            if (valid_wr && (wr_data == f_data_2) && f_capture_2 && f_seen_1 && !f_seen_2) begin
                f_in_fifo_2 <= 1'b1;
                f_seen_2    <= 1'b1;
                f_dist_2    <= valid_rd ? (fifo_count - 1'b1) : fifo_count;
            end else if (f_in_fifo_2 && valid_rd) begin
                if (f_dist_2 == '0) f_in_fifo_2 <= 1'b0;
                else                f_dist_2    <= f_dist_2 - 1'b1;
            end
        end
    end

    a_data_1_integrity: assert property (
        (f_in_fifo_1 && (f_dist_1 == '0) && valid_rd) |=> (rd_data == f_data_1)
    );
    a_data_2_integrity: assert property (
        (f_in_fifo_2 && (f_dist_2 == '0) && valid_rd) |=> (rd_data == f_data_2 && !f_in_fifo_1)
    );

    // -------------------------------------------------------------------------
    // 4. Helper invariants (make the proof inductive)
    // -------------------------------------------------------------------------
    function automatic int f_idx(input int unsigned dist);
        return (int'(rd_ptr) + int'(dist)) % DEPTH;
    endfunction

    a_inv_ptr_range: assert property (int'(wr_ptr) < DEPTH && int'(rd_ptr) < DEPTH);
    a_inv_ptr_count: assert property (int'(wr_ptr) == (int'(rd_ptr) + int'(fifo_count)) % DEPTH);

    a_inv_seen:      assert property ((f_in_fifo_1 |-> f_seen_1) && (f_in_fifo_2 |-> f_seen_2) &&
                                      (f_seen_2   |-> f_seen_1));
    a_inv_dist_1:    assert property (f_in_fifo_1 |-> f_dist_1 < fifo_count);
    a_inv_dist_2:    assert property (f_in_fifo_2 |-> f_dist_2 < fifo_count);
    a_inv_order:     assert property ((f_in_fifo_1 && f_in_fifo_2) |-> f_dist_1 < f_dist_2);

    a_inv_mem_1:     assert property (f_in_fifo_1 |-> mem[f_idx(f_dist_1)] == f_data_1);
    a_inv_mem_2:     assert property (f_in_fifo_2 |-> mem[f_idx(f_dist_2)] == f_data_2);

    // -------------------------------------------------------------------------
    // 5. Cover properties
    // -------------------------------------------------------------------------
    c_full:            cover property (full);
    c_empty_after_use: cover property (f_seen_1 ##[1:$] empty);
    c_overflow:        cover property (overflow);
    c_underflow:       cover property (underflow);
    c_full_simul_rw:   cover property ((full && wr_en && rd_en) ##1 (full && !overflow));
    c_two_packets_out: cover property (f_seen_2 && !f_in_fifo_1 && !f_in_fifo_2);

endmodule

bind sync_fifo sync_fifo_formal #(
    .DATA_WIDTH(DATA_WIDTH),
    .DEPTH(DEPTH)
) u_formal (.*);