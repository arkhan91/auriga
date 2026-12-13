// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
/***************************************************************************************
File name     : core_regfile.sv
Project       : Auriga
Language      : SystemVerilog
Description   : Register file of the RISC-V core.
                - Two combinational read ports, one clocked write port, plus a debug
                  read and write port.
                - 32 registers (RV32I) or 16 registers (RV32E); x0 is hard-wired to zero.
                - Optionally cleared by the asynchronous reset (RESET = 1). Without reset
                  the array is a plain write-enabled register bank, which is smaller;
                  its contents after reset are then undefined until software writes them.
***************************************************************************************/

import core_pkg::*;

module core_regfile #(
    parameter int unsigned NUM_REGISTERS = 32,    // 32 (RV32I) or 16 (RV32E)
    parameter bit          RESET         = 1'b1   // Clear all registers on reset
)(
    input  logic        clk_i,           // Clock signal
    input  logic        arst_ni,         // Asynchronous reset (active low)
    input  logic        stall_i,         // stalling
    input  logic        rdes_we_i,       // Write enable signal
    input  logic [4:0]  rsrc0_addr_i,    // Address of source register 0
    input  logic [4:0]  rsrc1_addr_i,    // Address of source register 1
    input  logic [4:0]  rdes_addr_i,     // Address of destination register
    input  logic [31:0] rdes_data_i,     // Data to write to destination register
    output logic [31:0] rsrc0_data_o,    // Data read from source register 0
    output logic [31:0] rsrc1_data_o,    // Data read from source register 1
    input  logic        debug_we_i,
    input  logic [4:0]  debug_addr_i,
    input  logic [31:0] debug_data_i,
    output logic [31:0] debug_rdata_o
);

    logic [31:0] regfile [NUM_REGISTERS];

    // Reads of x0 and of registers that do not exist (RV32E) return zero.
    function automatic logic exists(input logic [4:0] address);
        return (address != 5'd0) && (int'(address) < NUM_REGISTERS);
    endfunction

    always_comb begin
        rsrc0_data_o  = exists(rsrc0_addr_i)  ? regfile[rsrc0_addr_i[$clog2(NUM_REGISTERS)-1:0]]  : '0;
        rsrc1_data_o  = exists(rsrc1_addr_i)  ? regfile[rsrc1_addr_i[$clog2(NUM_REGISTERS)-1:0]]  : '0;
        debug_rdata_o = exists(debug_addr_i)  ? regfile[debug_addr_i[$clog2(NUM_REGISTERS)-1:0]]  : '0;
    end

    // The debug write has priority; a register write is ignored while the pipeline is frozen.
    logic        write_en;
    logic [4:0]  write_addr;
    logic [31:0] write_data;

    always_comb begin
        write_en   = 1'b0;
        write_addr = rdes_addr_i;
        write_data = rdes_data_i;
        if (debug_we_i && exists(debug_addr_i)) begin
            write_en   = 1'b1;
            write_addr = debug_addr_i;
            write_data = debug_data_i;
        end else if (rdes_we_i && exists(rdes_addr_i) && !stall_i) begin
            write_en   = 1'b1;
        end
    end

    if (RESET) begin : gen_reset
        always_ff @(posedge clk_i or negedge arst_ni) begin
            if (!arst_ni) begin
                for (int i = 0; i < NUM_REGISTERS; i++)
                    regfile[i] <= '0;
            end else if (write_en) begin
                regfile[write_addr[$clog2(NUM_REGISTERS)-1:0]] <= write_data;
            end
        end
    end else begin : gen_no_reset
        always_ff @(posedge clk_i) begin
            if (write_en)
                regfile[write_addr[$clog2(NUM_REGISTERS)-1:0]] <= write_data;
        end
    end

endmodule : core_regfile
