// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// TileLink-UL isolation cell between a requester (host_*) and a completer (device_*)
// whose clock may be stopped or whose reset may be asserted. It runs on the always-on
// clock and expects one request in flight, the profile every Auriga host and device uses.
//
// While isolate_i is high no new request passes. With ERROR_RESPONSE the cell answers
// the request itself with `denied`, so software sees an error instead of a hang; without
// it the request is held off (a_ready low) until the isolation ends. A request the
// completer has already accepted always completes: busy_o stays high until its response
// is taken, and neither the clock nor the reset of that side may change until then.
module auriga_tlul_isolate #(
    parameter bit ERROR_RESPONSE = 1'b1
) (
    input  logic              clk_i,
    input  logic              arst_ni,
    input  logic              isolate_i,
    input  tlul_pkg::tl_h2d_t host_i,
    output tlul_pkg::tl_d2h_t host_o,
    output tlul_pkg::tl_h2d_t device_o,
    input  tlul_pkg::tl_d2h_t device_i,
    output logic              busy_o,     // accepted by the completer, not yet answered
    output logic              active_o    // busy or presenting a request: clock needed
);
    import tlul_pkg::*;

    logic       busy_q;
    logic       error_q;
    tl_d_chan_t error_d_q;
    logic       error_accept;

    always_comb begin
        device_o = host_i;
        device_o.a_valid = host_i.a_valid && !isolate_i && !error_q;
        device_o.d_ready = host_i.d_ready && busy_q;

        host_o = device_i;
        host_o.d_valid = device_i.d_valid && busy_q;
        host_o.a_ready = device_i.a_ready && !isolate_i && !error_q;
        if (ERROR_RESPONSE) begin
            if (isolate_i)
                host_o.a_ready = !error_q && !busy_q;
            if (error_q) begin
                host_o.d_valid = 1'b1;
                host_o.d = error_d_q;
            end
        end
    end

    assign error_accept = ERROR_RESPONSE && isolate_i && host_i.a_valid && host_o.a_ready;
    assign busy_o = busy_q;
    assign active_o = busy_q || device_o.a_valid;

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            busy_q <= 1'b0;
            error_q <= 1'b0;
            error_d_q <= '0;
        end else begin
            if (device_o.a_valid && device_i.a_ready)
                busy_q <= 1'b1;
            else if (device_i.d_valid && device_o.d_ready)
                busy_q <= 1'b0;

            if (error_accept) begin
                error_q <= 1'b1;
                error_d_q <= '0;
                error_d_q.opcode <= (host_i.a.opcode == TL_A_GET) ? TL_D_ACCESS_ACK_DATA
                                                                  : TL_D_ACCESS_ACK;
                error_d_q.size <= host_i.a.size;
                error_d_q.source <= host_i.a.source;
                error_d_q.denied <= 1'b1;
            end else if (error_q && host_i.d_ready) begin
                error_q <= 1'b0;
            end
        end
    end
endmodule : auriga_tlul_isolate
