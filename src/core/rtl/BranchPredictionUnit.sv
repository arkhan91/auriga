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
File name     : .sv
Project       : Auriga
Language      : SystemVerilog
Description   : 

Functionality:
***************************************************************************************/

// Branch Prediction Unit for RISC-V32 5-Stage Processor
module BranchPredictionUnit (
    input  logic        clk_i,
    input  logic        arst_ni,
    input  logic [31:0] PC,             // Program counter of the instruction being fetched
    input  logic       exception_i,              // Exception signal
    input  logic        Branch,         // Indicates if the instruction is a branch
    input  logic        BranchTaken,    // Actual branch decision (from EX/MEM stage)
    input  logic [31:0] BranchTarget,   // Target address for taken branch 
    output logic [31:0] PredictedPC,    // The next PC value based on prediction
    output logic        Flush_IF,       // Flush signal for Fetch Stage if misprediction occurs 
    output logic        Flush_ID        // Flush signal for Decode Stage if misprediction occurs
);
    logic [1:0] BHT [0:255]; // Simple Branch History Table (256 entries, 2-bit per entry)
    logic [7:0] index;
    logic [1:0] state;
    
    assign index = PC[9:2];
    assign state = BHT[index];
    
    always_comb begin
        if (state[1]) PredictedPC = BranchTarget;
        else PredictedPC = PC + 4;
    end

    always_ff @(posedge clk_i or posedge arst_ni) begin
        if (arst_ni) begin
            for (int i = 0; i < 256; i++) BHT[i] = 2'b00;
        end else if (Branch) begin
            case (state)
                2'b00: BHT[index] <= BranchTaken ? 2'b01 : 2'b00;
                2'b01: BHT[index] <= BranchTaken ? 2'b11 : 2'b00;
                2'b10: BHT[index] <= BranchTaken ? 2'b11 : 2'b00;
                2'b11: BHT[index] <= BranchTaken ? 2'b11 : 2'b10;
            endcase
        end
    end
    
    always_comb begin
        Flush_IF = (BranchTaken != state[1]);
        Flush_ID = (BranchTaken != state[1]);
    end
endmodule
