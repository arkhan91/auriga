// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// TileLink link monitor: observes one request/response channel pair and keeps the
// information needed to debug it from software or a debugger. It never drives the
// link. Used by auriga_debug_monitor on every host port and every device port of
// the fabric.
//
// The monitored profile is the Auriga one: single beat, one request in flight.
//
//   last_addr    address of the most recent request
//   last_info    [0] write  [1] last response was denied  [3:2] log2(size)
//                [7:4] source  [8] a request is waiting for its response
//   accesses     requests accepted since the last clear
//   errors       denied responses since the last clear
//   error_addr / error_info  the first denied request since the last clear;
//                error_info [0] write  [3:2] log2(size)  [7:4] source  [8] valid
//   pending_age  cycles the outstanding request has waited (0 when none): a value
//                that keeps growing is a hung transaction
//   max_latency  longest request-to-response time seen since the last clear, in cycles
module auriga_link_monitor (
    input  logic              clk_i,
    input  logic              arst_ni,
    input  logic              clear_i,
    input  logic              clear_error_i,
    input  tlul_pkg::tl_h2d_t link_h2d_i,
    input  tlul_pkg::tl_d2h_t link_d2h_i,
    output logic [31:0]       last_addr_o,
    output logic [31:0]       last_info_o,
    output logic [31:0]       accesses_o,
    output logic [31:0]       errors_o,
    output logic [31:0]       error_addr_o,
    output logic [31:0]       error_info_o,
    output logic [31:0]       pending_age_o,
    output logic [31:0]       max_latency_o,
    output logic              error_sticky_o
);
    import tlul_pkg::*;

    logic        request_fire;
    logic        response_fire;
    logic        pending_q;
    logic [31:0] age_q;
    logic [31:0] last_addr_q;
    logic        last_write_q;
    logic        last_denied_q;
    logic [1:0]  last_size_q;
    logic [3:0]  last_source_q;
    logic [31:0] accesses_q;
    logic [31:0] errors_q;
    logic [31:0] max_latency_q;
    logic        error_valid_q;
    logic [31:0] error_addr_q;
    logic        error_write_q;
    logic [1:0]  error_size_q;
    logic [3:0]  error_source_q;
    logic        sticky_q;
    logic [31:0] latency;

    assign request_fire = link_h2d_i.a_valid && link_d2h_i.a_ready;
    assign response_fire = link_d2h_i.d_valid && link_h2d_i.d_ready;
    assign latency = age_q + 32'd1;

    assign last_addr_o = last_addr_q;
    assign last_info_o = {23'b0, pending_q, last_source_q, last_size_q,
                          last_denied_q, last_write_q};
    assign accesses_o = accesses_q;
    assign errors_o = errors_q;
    assign error_addr_o = error_addr_q;
    assign error_info_o = {23'b0, error_valid_q, error_source_q, error_size_q,
                           1'b0, error_write_q};
    assign pending_age_o = pending_q ? age_q : 32'b0;
    assign max_latency_o = max_latency_q;
    assign error_sticky_o = sticky_q;

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            pending_q <= 1'b0;
            age_q <= '0;
            last_addr_q <= '0;
            last_write_q <= 1'b0;
            last_denied_q <= 1'b0;
            last_size_q <= '0;
            last_source_q <= '0;
            accesses_q <= '0;
            errors_q <= '0;
            max_latency_q <= '0;
            error_valid_q <= 1'b0;
            error_addr_q <= '0;
            error_write_q <= 1'b0;
            error_size_q <= '0;
            error_source_q <= '0;
            sticky_q <= 1'b0;
        end else begin
            if (pending_q && age_q != '1)
                age_q <= age_q + 32'd1;

            if (response_fire && pending_q) begin
                pending_q <= 1'b0;
                last_denied_q <= link_d2h_i.d.denied;
                if (latency > max_latency_q)
                    max_latency_q <= latency;
                if (link_d2h_i.d.denied) begin
                    errors_q <= errors_q + 32'd1;
                    sticky_q <= 1'b1;
                    if (!error_valid_q) begin
                        error_valid_q <= 1'b1;
                        error_addr_q <= last_addr_q;
                        error_write_q <= last_write_q;
                        error_size_q <= last_size_q;
                        error_source_q <= last_source_q;
                    end
                end
            end

            if (request_fire) begin
                pending_q <= 1'b1;
                age_q <= '0;
                last_addr_q <= link_h2d_i.a.address;
                last_write_q <= link_h2d_i.a.opcode != TL_A_GET;
                last_size_q <= link_h2d_i.a.size;
                last_source_q <= link_h2d_i.a.source;
                accesses_q <= accesses_q + 32'd1;
            end

            if (clear_error_i)
                sticky_q <= 1'b0;
            if (clear_i) begin
                accesses_q <= '0;
                errors_q <= '0;
                max_latency_q <= '0;
                error_valid_q <= 1'b0;
                sticky_q <= 1'b0;
            end
        end
    end
endmodule : auriga_link_monitor
