
`timescale 1ns/1ps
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
module core_tb;
    localparam int CLK_PERIOD = 10;

    logic clk = 1'b0;
    logic arst_n = 1'b0;
    logic inst_req;
    logic inst_grnt = 1'b1;
    logic [31:0] inst_addr;
    logic [31:0] inst_data;
    logic inst_valid;
    logic data_req;
    logic data_grnt = 1'b1;
    logic [31:0] data_addr;
    logic [31:0] data_rdata;
    logic [31:0] data_wdata;
    logic [3:0] data_wstrb;
    logic data_valid;
    logic data_ren;
    logic data_wen;
    logic [31:0] instruction_memory [0:255];
    logic [31:0] data_memory [0:255];
    int accepted_loads = 0;
    int accepted_stores = 0;

    always #(CLK_PERIOD / 2) clk = ~clk;

    assign inst_valid = inst_req;
    assign inst_data = instruction_memory[inst_addr[9:2]];
    assign data_rdata = data_memory[data_addr[9:2]];

    core #(.DEBUG_REGFILE(1'b0)) u_core (
        .clk_i(clk),
        .arst_ni(arst_n),
        .debug_halt_req_i(1'b0),
        .debug_resume_i(1'b0),
        .debug_resume_pc_i(32'b0),
        .debug_fetch_busy_i(1'b0),
        .debug_halted_o(),
        .debug_pc_o(),
        .debug_gpr_we_i(1'b0),
        .debug_gpr_addr_i(5'b0),
        .debug_gpr_wdata_i(32'b0),
        .debug_gpr_rdata_o(),
        .inst_req_o(inst_req),
        .inst_grnt_i(inst_grnt),
        .inst_addr_o(inst_addr),
        .inst_data_i(inst_data),
        .inst_valid_i(inst_valid),
        .data_mem_req_o(data_req),
        .data_mem_grnt_i(data_grnt),
        .data_mem_addr_o(data_addr),
        .data_mem_rdata_i(data_rdata),
        .data_mem_wdata_o(data_wdata),
        .data_mem_wstrb_o(data_wstrb),
        .data_mem_valid_o(data_valid),
        .data_mem_ren_o(data_ren),
        .data_mem_wen_o(data_wen)
    );

    always_ff @(posedge clk) begin
        if (arst_n && data_req && data_grnt && data_valid) begin
            if (data_ren)
                accepted_loads <= accepted_loads + 1;
            if (data_wen) begin
                for (int lane = 0; lane < 4; lane++) begin
                    if (data_wstrb[lane])
                        data_memory[data_addr[9:2]][lane * 8 +: 8] <= data_wdata[lane * 8 +: 8];
                end
                accepted_stores <= accepted_stores + 1;
            end
        end
    end

    initial begin
        for (int i = 0; i < 256; i++) begin
            instruction_memory[i] = 32'h00000013;
            data_memory[i] = '0;
        end

        instruction_memory[0] = 32'h00500093; // ADDI x1, x0, 5
        instruction_memory[1] = 32'h00700113; // ADDI x2, x0, 7
        instruction_memory[2] = 32'h00202023; // SW x2, 0(x0)
        instruction_memory[3] = 32'h00002183; // LW x3, 0(x0)
        instruction_memory[4] = 32'h001000a3; // SB x1, 1(x0)
        instruction_memory[5] = 32'h00104203; // LBU x4, 1(x0)
        instruction_memory[6] = 32'h00108463; // BEQ x1, x1, +8
        instruction_memory[7] = 32'h06300293; // ADDI x5, x0, 99 (must be skipped)
        instruction_memory[8] = 32'h00001337; // LUI x6, 1
        instruction_memory[9] = 32'h00001397; // AUIPC x7, 1

        $dumpfile("wave.vcd");
        $dumpvars(0, core_tb);
        repeat (3) @(posedge clk);
        arst_n = 1'b1;
        repeat (40) @(posedge clk);
        #1;

        if (u_core.u_core_decoder.u_core_regfile.regfile[1] !== 32'd5)
            $fatal(1, "ADDI x1 failed: got %h",
                   u_core.u_core_decoder.u_core_regfile.regfile[1]);
        if (u_core.u_core_decoder.u_core_regfile.regfile[2] !== 32'd7)
            $fatal(1, "ADDI x2 failed: got %h",
                   u_core.u_core_decoder.u_core_regfile.regfile[2]);
        if (accepted_stores != 2 || accepted_loads != 2)
            $fatal(1, "Expected two accepted stores and loads, got stores=%0d loads=%0d",
                   accepted_stores, accepted_loads);
        if (data_memory[0] !== 32'h00000507)
            $fatal(1, "Store lane check failed: memory[0] got %h expected 00000507", data_memory[0]);
        if (u_core.u_core_decoder.u_core_regfile.regfile[3] !== 32'd7)
            $fatal(1, "LW x3 readback mismatch: got %h expected %h",
                   u_core.u_core_decoder.u_core_regfile.regfile[3], 32'd7);
        if (u_core.u_core_decoder.u_core_regfile.regfile[4] !== 32'd5)
            $fatal(1, "LBU x4 readback mismatch: got %h expected %h",
                   u_core.u_core_decoder.u_core_regfile.regfile[4], 32'd5);
        if (u_core.u_core_decoder.u_core_regfile.regfile[5] !== 32'd0)
            $fatal(1, "Taken branch failed: x5 should remain zero");
        if (u_core.u_core_decoder.u_core_regfile.regfile[6] !== 32'h00001000)
            $fatal(1, "LUI failed: got %h expected 00001000",
                   u_core.u_core_decoder.u_core_regfile.regfile[6]);
        if (u_core.u_core_decoder.u_core_regfile.regfile[7] !== 32'h00001024)
            $fatal(1, "AUIPC failed: got %h expected 00001024",
                   u_core.u_core_decoder.u_core_regfile.regfile[7]);

        $display("PASS: core arithmetic, byte/word memory, and branch checks");
        $finish;
    end

    initial begin
        #(CLK_PERIOD * 100);
        $fatal(1, "Core memory integration test timed out");
    end
endmodule : core_tb
