// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
module tlul_rom #(
    parameter int unsigned DEPTH = 1024,
    parameter logic [31:0] BASE_ADDR = 32'h0000_0000,
    parameter string INIT_FILE = ""
) (
    input  logic              clk_i,
    input  logic              arst_ni,
    input  tlul_pkg::tl_h2d_t host_i,
    output tlul_pkg::tl_d2h_t device_o
);
    tlul_ram #(
        .DEPTH(DEPTH),
        .BASE_ADDR(BASE_ADDR),
        .READ_ONLY(1'b1),
        .INIT_FILE(INIT_FILE)
    ) u_rom (
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .host_i(host_i),
        .device_o(device_o)
    );
endmodule
