// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// TileLink-UL RAM/ROM device: request checking in front of a memory array.
//
// The array is a separate, technology-replaceable primitive: auriga_ram_array
// for RAM (replaced by SRAM macros in an ASIC flow) and auriga_rom_array for
// READ_ONLY (always behavioral, initialized from INIT_FILE). This module knows
// nothing about the technology.
//
// One request is accepted at a time. A request is denied (response with `denied`
// set, no array access) if it is outside [BASE_ADDR, BASE_ADDR + 4 * DEPTH),
// misaligned, has an unsupported size or opcode, an inconsistent byte mask, or
// writes a READ_ONLY device. The response is returned the cycle after the
// request; read data comes straight from the array's registered output.
module tlul_ram #(
    parameter int unsigned DEPTH = 1024,
    parameter logic [31:0] BASE_ADDR = 32'h0000_0000,
    parameter bit READ_ONLY = 1'b0,
    parameter string INIT_FILE = ""
) (
    input  logic              clk_i,
    input  logic              arst_ni,
    input  tlul_pkg::tl_h2d_t host_i,
    output tlul_pkg::tl_d2h_t device_o
);
    import tlul_pkg::*;

    localparam int unsigned IndexWidth = $clog2(DEPTH);

    logic       d_valid_q;
    tl_d_chan_t d_q;
    logic [31:0] array_rdata;
    logic [IndexWidth-1:0] request_index;
    logic       request_fire;
    logic [3:0] expected_mask;
    logic       request_in_range;
    logic       request_aligned;
    logic       request_supported;
    logic       request_bad;
    logic       array_access;
    logic       array_write;

    assign device_o.a_ready = !d_valid_q;
    assign device_o.d_valid = d_valid_q;
    assign request_fire = host_i.a_valid && device_o.a_ready;

    always_comb begin
        request_index = IndexWidth'((host_i.a.address - BASE_ADDR) >> 2);
        expected_mask = 4'b0000;
        request_in_range = (host_i.a.address - BASE_ADDR) < DEPTH * 4;
        request_aligned = 1'b1;
        request_supported = 1'b1;

        case (host_i.a.size)
            2'd0: expected_mask = 4'b0001 << host_i.a.address[1:0];
            2'd1: begin
                expected_mask = 4'b0011 << {host_i.a.address[1], 1'b0};
                request_aligned = !host_i.a.address[0];
            end
            2'd2: begin
                expected_mask = 4'b1111;
                request_aligned = (host_i.a.address[1:0] == 2'b00);
            end
            default: request_supported = 1'b0;
        endcase

        request_bad = host_i.a.corrupt || !request_in_range ||
                      !request_aligned || !request_supported;
        if (host_i.a.opcode == TL_A_GET || host_i.a.opcode == TL_A_PUT_FULL)
            request_bad = request_bad || (host_i.a.mask != expected_mask);
        else if (host_i.a.opcode == TL_A_PUT_PARTIAL)
            request_bad = request_bad || (host_i.a.mask == 4'b0000) ||
                          ((host_i.a.mask & ~expected_mask) != 4'b0000);
        else
            request_bad = 1'b1;
        if (READ_ONLY && host_i.a.opcode != TL_A_GET)
            request_bad = 1'b1;
    end

    assign array_access = request_fire && !request_bad;
    assign array_write = host_i.a.opcode != TL_A_GET;

    generate
        if (READ_ONLY) begin : gen_rom
            auriga_rom_array #(
                .DEPTH(DEPTH),
                .INIT_FILE(INIT_FILE)
            ) u_array (
                .clk_i(clk_i),
                .ce_i(array_access),
                .addr_i(request_index),
                .rdata_o(array_rdata)
            );
        end else begin : gen_ram
            auriga_ram_array #(
                .DEPTH(DEPTH),
                .INIT_FILE(INIT_FILE)
            ) u_array (
                .clk_i(clk_i),
                .ce_i(array_access),
                .we_i(array_write),
                .be_i(host_i.a.mask),
                .addr_i(request_index),
                .wdata_i(host_i.a.data),
                .rdata_o(array_rdata)
            );
        end
    endgenerate

    always_comb begin
        device_o.d = d_q;
        if (d_q.opcode == TL_D_ACCESS_ACK_DATA && !d_q.denied)
            device_o.d.data = array_rdata;
    end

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
                d_q.opcode <= (host_i.a.opcode == TL_A_GET) ? TL_D_ACCESS_ACK_DATA
                                                            : TL_D_ACCESS_ACK;
                d_q.size <= host_i.a.size;
                d_q.source <= host_i.a.source;
                d_q.denied <= request_bad;
            end
        end
    end
endmodule : tlul_ram
