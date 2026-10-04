/*
MIT License

Copyright (c) 2020 arkhan91

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

/***************************************************************************************
File name     : hazard_detection_unit.sv
Project       : Auriga
Language      : SystemVerilog
Description   : Hazard Detection Unit (HDU) for the RISC-V pipeline processor.
                - Detects hazards caused by data dependencies in the pipeline.
                - Generates a stall signal to freeze the pipeline when a hazard is detected.
                - Specifically targets RAW (Read-After-Write) hazards caused by load
                  instructions in the Execute or Memory stages.

Functionality:
    - Compares destination registers of the Execute/Memory stages with source
      registers of the Decode stage to detect hazards.
    - Generates a `stall` signal to prevent the Fetch and Decode stages from advancing.
    - Ensures correctness by pausing instruction propagation during hazard resolution.
***************************************************************************************/

module hazard_detection_unit (
    input  logic [4:0] rs1_dec,        // Source register 1 in Decode stage
    input  logic [4:0] rs2_dec,        // Source register 2 in Decode stage
    input  logic [4:0] rd_exe,         // Destination register in Execute stage
    input  logic [4:0] rd_mem,         // Destination register in Memory stage
    input  logic       mem_read_exe,   // Memory read in Execute stage
    input  logic       mem_read_mem,   // Memory read in Memory stage
    input  logic       mul_div_busy,   // M-extension unit busy (stall pipeline)
    output logic       stall          // Stall signal
);

    // Internal Signals
    logic hazard_exe, hazard_mem;

    // Hazard Detection Logic
    always_comb begin
        // Default: No hazard
        hazard_exe = 1'b0;
        hazard_mem = 1'b0;

        // Detect hazards with the Execute stage
        if (mem_read_exe && rd_exe != 5'd0 && ((rd_exe == rs1_dec) || (rd_exe == rs2_dec))) begin
            hazard_exe = 1'b1;
        end

        // Detect hazards with the Memory stage
        if (mem_read_mem && rd_mem != 5'd0 && ((rd_mem == rs1_dec) || (rd_mem == rs2_dec))) begin
            hazard_mem = 1'b1;
        end

        // For stable simulation, stall on data hazards and M-extension execution.
        // This is the correct pipeline control behavior for RAW hazards and mul/div pipeline backpressure.
        stall = hazard_exe | hazard_mem | mul_div_busy;
    end

    // Optionally: Formal assertions are disabled for Verilator compatibility.
    // Keep logic simple and synthesizable; platform-level formal checks should be done using dedicated flows.

endmodule