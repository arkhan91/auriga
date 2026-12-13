// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Behavioral 32-bit single-port RAM array with byte enables and a registered read.
//
// This is the technology-replaceable RAM primitive. Simulation and FPGA flows
// use this file; an ASIC flow replaces it with a module of the same name and
// ports that instantiates its SRAM macros (kept in the implementation repository,
// see doc/IMPLEMENTATION_INTERFACE.md). Keep
// the interface identical:
//
//   ce_i     access enable for one cycle
//   we_i     1 write (byte lanes selected by be_i), 0 read
//   rdata_o  data of the last read access; valid from the cycle after the access
//            and held until the next read
module auriga_ram_array #(
    parameter int unsigned DEPTH = 1024,
    parameter string INIT_FILE = ""      // simulation/FPGA only; macros cannot be preloaded
) (
    input  logic                       clk_i,
    input  logic                       ce_i,
    input  logic                       we_i,
    input  logic [3:0]                 be_i,
    input  logic [$clog2(DEPTH)-1:0]   addr_i,
    input  logic [31:0]                wdata_i,
    output logic [31:0]                rdata_o
);
    logic [31:0] mem [DEPTH];
    logic [31:0] rdata_q;

    initial begin
        if (DEPTH < 2)
            $fatal(1, "auriga_ram_array DEPTH must be at least 2");
        if (INIT_FILE != "")
            $readmemh(INIT_FILE, mem);
    end

    always_ff @(posedge clk_i) begin
        if (ce_i) begin
            if (we_i) begin
                for (int lane = 0; lane < 4; lane++)
                    if (be_i[lane])
                        mem[addr_i][lane*8 +: 8] <= wdata_i[lane*8 +: 8];
            end else begin
                rdata_q <= mem[addr_i];
            end
        end
    end

    assign rdata_o = rdata_q;
endmodule : auriga_ram_array
