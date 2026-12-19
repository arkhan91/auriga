// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
// Core instruction and data ports to two TileLink-UL hosts, one request in flight on each.
//
// flush_i is high while the core is in reset (a software core reset leaves the fabric
// running). It drops a held response and discards the response of a request that is still
// in flight: the fabric completes every request it accepted, so the bridge must keep
// accepting that response even though the core that asked for it has been reset. Reset the
// bridge with the system reset, not the core reset, or an in-flight request leaves the
// fabric waiting for a response that nobody takes.
module tlul_core_bridge (
    input  logic              clk_i,
    input  logic              arst_ni,
    input  logic              flush_i,
    input  logic              inst_req_i,
    input  logic [31:0]       inst_addr_i,
    output logic              inst_busy_o,
    output logic              inst_grant_o,
    output logic [31:0]       inst_data_o,
    output logic              inst_valid_o,
    output logic              inst_error_o,
    output tlul_pkg::tl_h2d_t inst_tl_o,
    input  tlul_pkg::tl_d2h_t inst_tl_i,
    input  logic              data_req_i,
    input  logic [31:0]       data_addr_i,
    input  logic [31:0]       data_wdata_i,
    input  logic [3:0]        data_wstrb_i,
    input  logic              data_read_i,
    input  logic              data_write_i,
    output logic              data_grant_o,
    output logic [31:0]       data_rdata_o,
    output logic              data_error_o,
    output tlul_pkg::tl_h2d_t data_tl_o,
    input  tlul_pkg::tl_d2h_t data_tl_i
);
    import tlul_pkg::*;

    logic inst_wait_q;
    logic inst_response_q;
    logic inst_drop_q;
    logic [31:0] inst_saved_addr_q;
    logic [31:0] inst_data_q;
    logic inst_error_q;

    logic data_wait_q;
    logic data_response_q;
    logic data_drop_q;
    logic [31:0] data_saved_addr_q;
    logic [31:0] data_data_q;
    logic data_error_q;

    always_comb begin
        inst_tl_o = '0;
        inst_tl_o.a_valid = inst_req_i && !inst_wait_q && !inst_response_q && !flush_i;
        inst_tl_o.a.opcode = TL_A_GET;
        inst_tl_o.a.size = 2'd2;
        inst_tl_o.a.source = 4'd0;
        inst_tl_o.a.address = {inst_addr_i[31:2], 2'b00};
        inst_tl_o.a.mask = 4'b1111;
        inst_tl_o.d_ready = inst_wait_q;

        inst_grant_o = inst_response_q && (inst_addr_i == inst_saved_addr_q);
        inst_busy_o = inst_wait_q || inst_response_q;
        inst_valid_o = inst_grant_o;
        inst_error_o = inst_grant_o && inst_error_q;
        inst_data_o = inst_data_q;

        data_tl_o = '0;
        data_tl_o.a_valid = data_req_i && !data_wait_q && !data_response_q && !flush_i;
        data_tl_o.a.opcode = data_read_i ? TL_A_GET :
                             (data_wstrb_i == 4'b1111) ?
                             TL_A_PUT_FULL : TL_A_PUT_PARTIAL;
        data_tl_o.a.size = 2'd2;
        data_tl_o.a.source = 4'd1;
        data_tl_o.a.address = {data_addr_i[31:2], 2'b00};
        data_tl_o.a.mask = data_read_i ? 4'b1111 : data_wstrb_i;
        data_tl_o.a.data = data_wdata_i;
        data_tl_o.d_ready = data_wait_q;

        data_grant_o = data_response_q && data_req_i &&
                       (data_addr_i == data_saved_addr_q);
        data_rdata_o = data_data_q;
        data_error_o = data_grant_o && data_error_q;
    end

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            inst_wait_q <= 1'b0;
            inst_response_q <= 1'b0;
            inst_drop_q <= 1'b0;
            inst_saved_addr_q <= '0;
            inst_data_q <= '0;
            inst_error_q <= 1'b0;
            data_wait_q <= 1'b0;
            data_response_q <= 1'b0;
            data_drop_q <= 1'b0;
            data_saved_addr_q <= '0;
            data_data_q <= '0;
            data_error_q <= 1'b0;
        end else begin
            if (inst_tl_o.a_valid && inst_tl_i.a_ready) begin
                inst_wait_q <= 1'b1;
                inst_saved_addr_q <= inst_addr_i;
            end
            if (inst_wait_q && inst_tl_i.d_valid) begin
                inst_wait_q <= 1'b0;
                inst_drop_q <= 1'b0;
                if (!flush_i && !inst_drop_q && inst_tl_i.d.source == 4'd0 &&
                    inst_saved_addr_q == inst_addr_i) begin
                    inst_data_q <= inst_tl_i.d.denied ? 32'b0 : inst_tl_i.d.data;
                    inst_error_q <= inst_tl_i.d.denied;
                    inst_response_q <= 1'b1;
                end
            end
            if (inst_response_q && inst_addr_i != inst_saved_addr_q) begin
                inst_response_q <= 1'b0;
                inst_error_q <= 1'b0;
            end

            if (data_tl_o.a_valid && data_tl_i.a_ready) begin
                data_wait_q <= 1'b1;
                data_saved_addr_q <= data_addr_i;
            end
            if (data_wait_q && data_tl_i.d_valid) begin
                data_wait_q <= 1'b0;
                data_drop_q <= 1'b0;
                if (!flush_i && !data_drop_q && data_tl_i.d.source == 4'd1 &&
                    data_saved_addr_q == data_addr_i) begin
                    data_data_q <= data_tl_i.d.data;
                    data_error_q <= data_tl_i.d.denied;
                    data_response_q <= 1'b1;
                end
            end
            if (data_response_q &&
                (!data_req_i || data_addr_i != data_saved_addr_q))
                data_response_q <= 1'b0;

            // The core is in reset: forget held responses, and discard the response of a
            // request that is still in flight (it is taken, then dropped).
            if (flush_i) begin
                inst_response_q <= 1'b0;
                inst_error_q <= 1'b0;
                if (inst_wait_q && !inst_tl_i.d_valid)
                    inst_drop_q <= 1'b1;
                data_response_q <= 1'b0;
                data_error_q <= 1'b0;
                if (data_wait_q && !data_tl_i.d_valid)
                    data_drop_q <= 1'b1;
            end
        end
    end
endmodule
