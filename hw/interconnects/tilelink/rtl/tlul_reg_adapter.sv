// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// TileLink-UL device to simple register-bus adapter.
//
// Accepts one single-beat request at a time and turns it into a one-cycle
// register access. In the cycle where the request is accepted:
//
//   reg_we_o / reg_re_o   pulse for a protocol-valid write / read
//   reg_addr_o            word-aligned byte offset inside the register window
//   reg_wdata_o, reg_be_o write data and byte enables
//   reg_rdata_i           read data for reg_addr_o, sampled in the same cycle
//   reg_error_i           the register block rejects this offset or access
//
// The response is registered and returned in the following cycle. Reads of a
// register may therefore have side effects (for example claim-and-clear): they
// happen once, in the accept cycle, together with the data that is returned.
//
// reg_we_o / reg_re_o are gated only by TileLink protocol checks (opcode, size,
// alignment, mask, corrupt). The register block must gate its own side effects
// with the same condition it uses to drive reg_error_i, so a rejected access
// changes no state. Rejected accesses are answered with `denied` set and zero data.
module tlul_reg_adapter #(
    parameter int unsigned ADDR_WIDTH = 8,
    parameter bit ALLOW_PARTIAL_WRITE = 1'b1
) (
    input  logic                    clk_i,
    input  logic                    arst_ni,
    input  tlul_pkg::tl_h2d_t       host_i,
    output tlul_pkg::tl_d2h_t       device_o,
    output logic                    reg_we_o,
    output logic                    reg_re_o,
    output logic [ADDR_WIDTH-1:0]   reg_addr_o,
    output logic [31:0]             reg_wdata_o,
    output logic [3:0]              reg_be_o,
    input  logic [31:0]             reg_rdata_i,
    input  logic                    reg_error_i
);
    import tlul_pkg::*;

    logic       d_valid_q;
    tl_d_chan_t d_q;
    logic       request_fire;
    logic       is_get;
    logic       is_put_full;
    logic       is_put_partial;
    logic       protocol_ok;

    assign is_get = host_i.a.opcode == TL_A_GET;
    assign is_put_full = host_i.a.opcode == TL_A_PUT_FULL;
    assign is_put_partial = ALLOW_PARTIAL_WRITE &&
                            (host_i.a.opcode == TL_A_PUT_PARTIAL);

    assign protocol_ok =
        !host_i.a.corrupt &&
        host_i.a.size == 2'd2 &&
        host_i.a.address[1:0] == 2'b00 &&
        ((is_get && host_i.a.mask == 4'b1111) ||
         (is_put_full && host_i.a.mask == 4'b1111) ||
         (is_put_partial && host_i.a.mask != 4'b0000));

    assign device_o.a_ready = !d_valid_q;
    assign device_o.d_valid = d_valid_q;
    assign device_o.d = d_q;
    assign request_fire = host_i.a_valid && device_o.a_ready;

    assign reg_addr_o = host_i.a.address[ADDR_WIDTH-1:0];
    assign reg_wdata_o = host_i.a.data;
    assign reg_be_o = host_i.a.mask;
    assign reg_we_o = request_fire && protocol_ok && !is_get;
    assign reg_re_o = request_fire && protocol_ok && is_get;

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            d_valid_q <= 1'b0;
            d_q <= '0;
        end else begin
            if (d_valid_q && host_i.d_ready)
                d_valid_q <= 1'b0;

            if (request_fire) begin
                d_valid_q <= 1'b1;
                d_q <= '0;
                d_q.opcode <= is_get ? TL_D_ACCESS_ACK_DATA : TL_D_ACCESS_ACK;
                d_q.size <= host_i.a.size;
                d_q.source <= host_i.a.source;
                d_q.denied <= !protocol_ok || reg_error_i;
                if (protocol_ok && !reg_error_i && is_get)
                    d_q.data <= reg_rdata_i;
            end
        end
    end
endmodule : tlul_reg_adapter
