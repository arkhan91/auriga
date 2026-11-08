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
/*
Benchmark Testbench: core_perf_tb.sv
- Measures instructions per cycle (IPC), cycles per instruction (CPI), and throughput.
- Runs a finite RV32IM arithmetic and memory workload, then NOPs.
- Checks architectural results and counts valid writeback-stage instructions.
*/

import core_pkg::*;

module core_perf_tb;

    // Clock and reset
    logic clk;
    logic arst_ni;

    // Instruction memory interface
    logic         inst_req_o;
    logic         inst_grnt_i;
    logic [31:0]  inst_addr_o;
    logic [31:0]  inst_data_i;
    logic         inst_valid_i;

    // Data memory interface
    logic         data_mem_req_o;
    logic         data_mem_grnt_i;
    logic [31:0]  data_mem_addr_o;
    logic [31:0]  data_mem_rdata_i;
    logic [31:0]  data_mem_wdata_o;
    logic [3:0]   data_mem_wstrb_o;
    logic         data_mem_valid_o;
    logic         data_mem_ren_o;
    logic         data_mem_wen_o;

    core #(.DEBUG_REGFILE(1'b0)) uut (
        .clk_i(clk),
        .arst_ni(arst_ni),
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
        .inst_req_o(inst_req_o),
        .inst_grnt_i(inst_grnt_i),
        .inst_addr_o(inst_addr_o),
        .inst_data_i(inst_data_i),
        .inst_valid_i(inst_valid_i),

        .data_mem_req_o(data_mem_req_o),
        .data_mem_grnt_i(data_mem_grnt_i),
        .data_mem_addr_o(data_mem_addr_o),
        .data_mem_rdata_i(data_mem_rdata_i),
        .data_mem_wdata_o(data_mem_wdata_o),
        .data_mem_wstrb_o(data_mem_wstrb_o),
        .data_mem_valid_o(data_mem_valid_o),
        .data_mem_ren_o(data_mem_ren_o),
        .data_mem_wen_o(data_mem_wen_o)
    );

    // Instruction memory model
    logic [31:0] inst_mem [0:255];
    logic [31:0] data_mem [0:255];

    // Performance counters
    integer cycle_count;
    integer instruction_count;

    // Clock generation
    initial begin
        clk = 1'b0;
        forever #5 clk = ~clk;
    end

    // Reset
    initial begin
        arst_ni = 1'b0;
        #20;
        arst_ni = 1'b1;
    end

    // Always grant instruction fetch and data accesses
    assign inst_grnt_i = 1'b1;
    assign data_mem_grnt_i = 1'b1;

    // Initialize instruction memory
    initial begin
        // Arithmetic, M-extension, and memory benchmark.
        inst_mem[0] = 32'h00100093; // ADDI x1,x0,1
        inst_mem[1] = 32'h00200113; // ADDI x2,x0,2
        inst_mem[2] = 32'h002081b3; // ADD  x3,x1,x2
        inst_mem[3] = 32'h02218233; // MUL  x4,x3,x2 (x4 = 6)
        inst_mem[4] = 32'h00402023; // SW   x4,0(x0)
        inst_mem[5] = 32'h00002283; // LW   x5,0(x0)
        inst_mem[6] = 32'h02a00313; // ADDI x6,x0,42

        for (int i = 9; i < 256; i++)
            inst_mem[i] = 32'h00000013;

        // initialize data memory to known values
        for (int i = 0; i < 256; i++) begin
            data_mem[i] = i;
        end
    end

    assign inst_data_i = inst_mem[inst_addr_o[9:2]];
    assign inst_valid_i = inst_req_o;
    assign data_mem_rdata_i = data_mem[data_mem_addr_o[9:2]];

    always_ff @(posedge clk) begin
        if (arst_ni && data_mem_req_o && data_mem_grnt_i &&
            data_mem_valid_o && data_mem_wen_o) begin
            for (int lane = 0; lane < 4; lane++) begin
                if (data_mem_wstrb_o[lane])
                    data_mem[data_mem_addr_o[9:2]][lane * 8 +: 8]
                        <= data_mem_wdata_o[lane * 8 +: 8];
            end
        end
    end

    // Performance counter
    always_ff @(posedge clk) begin
        if (!arst_ni) begin
            cycle_count <= 0;
            instruction_count <= 0;
        end else begin
            cycle_count <= cycle_count + 1;
            if (uut.core_ctrl_wb.valid)
                instruction_count <= instruction_count + 1;
        end
    end

    // Reporting
    initial begin
        #10000; // run for a fixed number of cycles

        if (data_mem[0] !== 32'd6)
            $fatal(1, "Benchmark memory check failed: data_mem[0]=%h expected 00000006",
                   data_mem[0]);
        if (uut.u_core_decoder.u_core_regfile.regfile[6] !== 32'd42)
            $fatal(1, "ADDI check failed: x6 should equal 42");
        if (instruction_count == 0)
            $fatal(1, "No retired instructions were counted");

        $display("\n=== CORE PERFORMANCE BENCHMARK RESULTS ===");
        $display("Total cycles: %0d", cycle_count);
        $display("Instructions retired: %0d", instruction_count);
        $display("IPC: %0f", instruction_count / (cycle_count * 1.0));
        $display("CPI: %0f", cycle_count / (instruction_count * 1.0));

        $finish;
    end

endmodule : core_perf_tb
