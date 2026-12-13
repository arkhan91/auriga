// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Read-only memory array initialized from a $readmemh file. It is always
// behavioral: the contents come from the file at elaboration, so a boot image
// can be synthesized into logic. Interface and timing match auriga_ram_array
// (registered read, data valid the cycle after the access).
module auriga_rom_array #(
    parameter int unsigned DEPTH = 1024,
    parameter string INIT_FILE = ""
) (
    input  logic                       clk_i,
    input  logic                       ce_i,
    input  logic [$clog2(DEPTH)-1:0]   addr_i,
    output logic [31:0]                rdata_o
);
    logic [31:0] mem [DEPTH];
    logic [31:0] rdata_q;

    initial begin
        if (DEPTH < 2)
            $fatal(1, "auriga_rom_array DEPTH must be at least 2");
        if (INIT_FILE != "")
            $readmemh(INIT_FILE, mem);
    end

    always_ff @(posedge clk_i) begin
        if (ce_i)
            rdata_q <= mem[addr_i];
    end

    assign rdata_o = rdata_q;
endmodule : auriga_rom_array
