// SPDX-License-Identifier: MIT
// Copyright (c) 2026 arkhan91
//
// Sky130 implementation of the Auriga RAM array: four 256 x 32 SRAM macros
// (sram_1rw1r_32_256_8_sky130) form a 1024-word RAM. It replaces the behavioral
// auriga_ram_array of hw/memory in the ASIC filelist and keeps its interface and
// timing: a read returns data in the cycle after the access and holds it until
// the next read. Macro contents are undefined after power-up and cannot be
// preloaded, so INIT_FILE must be empty.
module auriga_ram_array #(
    parameter int unsigned DEPTH = 1024,
    parameter string INIT_FILE = ""
) (
    input  logic                       clk_i,
    input  logic                       ce_i,
    input  logic                       we_i,
    input  logic [3:0]                 be_i,
    input  logic [$clog2(DEPTH)-1:0]   addr_i,
    input  logic [31:0]                wdata_i,
    output logic [31:0]                rdata_o
);
    localparam int unsigned MacroBanks = 4;

    initial begin
        if (DEPTH != 1024)
            $fatal(1, "The Sky130 RAM array is built from four 256-word macros (DEPTH 1024)");
        if (INIT_FILE != "")
            $fatal(1, "Sky130 SRAM macros cannot be preloaded");
    end

    logic [31:0] macro_data [MacroBanks];
    logic [1:0]  read_bank_q;

    for (genvar bank = 0; bank < MacroBanks; bank++) begin : gen_bank
        sram_1rw1r_32_256_8_sky130 u_macro (
            .clk0(clk_i),
            .csb0(!(ce_i && addr_i[9:8] == 2'(bank))),
            .web0(!we_i),
            .wmask0(be_i),
            .addr0(addr_i[7:0]),
            .din0(wdata_i),
            .dout0(macro_data[bank]),
            .clk1(1'b0),
            .csb1(1'b1),
            .addr1(8'b0),
            .dout1()
        );
    end

    always_ff @(posedge clk_i) begin
        if (ce_i && !we_i)
            read_bank_q <= addr_i[9:8];
    end

    assign rdata_o = macro_data[read_bank_q];
endmodule : auriga_ram_array
