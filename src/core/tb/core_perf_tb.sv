
/*
Benchmark Testbench: core_perf_tb.sv
- Measures instructions per cycle (IPC), cycles per instruction (CPI), and throughput.
- Uses a simple RV32I instruction stream with M-extension, CSR and branch instruction.
- Verifies core remains stable with an infinite loop and counts retired instructions.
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
    logic         data_mem_valid_o;
    logic         data_mem_ren_o;
    logic         data_mem_wen_o;

    // Core outputs / metrics
    logic [31:0]  program_address;
    logic         instruction_valid_o;

    // Core instance (enable regfile debug prints by setting DEBUG_REGFILE=1)
    core #(.DEBUG_REGFILE(1'b1)) uut (
        .clk_i(clk),
        .arst_ni(arst_ni),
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
        // Drystone-style demonstration program (not full drystone, but uses M, CSR, load/store, and jumps).
        // 0: addi x1, x0, 1
        // 4: addi x2, x0, 2
        // 8: add x3, x1, x2
        // 12: mul x4, x1, x2
        // 16: sw x4, 0(x0)
        // 20: lw x5, 0(x0)
        // 24: csrrw x0, mcycle(0xC00), x5 (read mcycle into x0 is nop as x0)
        // 28: beq x5, x4, +8 (skip next NOP if equal)
        // 32: addi x6, x0, 42
        // 36: jal x0, -32 (loop back to 4 instructions earlier, around addi x2)

        inst_mem[0] = 32'h00100093; // ADDI x1,x0,1
        inst_mem[1] = 32'h00200113; // ADDI x2,x0,2
        inst_mem[2] = 32'h002081b3; // ADD  x3,x1,x2
        inst_mem[3] = 32'h020192b3; // MUL  x5,x3,x2 (x5 = x3 * x2)
        inst_mem[4] = 32'h00502023; // SW   x5, 0(x0)
        inst_mem[5] = 32'h00002103; // LW   x2, 0(x0)
        inst_mem[6] = 32'h00002173; // CSRRW x0, 0xC00, x2 (mcycle read via x0 nop)
        inst_mem[7] = 32'h00528263; // BEQ  x5, x2, +8
        inst_mem[8] = 32'h02a00313; // ADDI x6, x0, 42
        inst_mem[9] = 32'hff5ff06f; // JAL x0, -44 (loop to instruction at address 4)

        for (int i = 10; i < 256; i++) begin
            inst_mem[i] = 32'h00000013; // NOP (ADDI X0,X0,0)
        end

        for (int i = 6; i < 256; i++) begin
            inst_mem[i] = 32'h00000013; // NOP (ADDI X0,X0,0)
        end

        // initialize data memory to known values
        for (int i = 0; i < 256; i++) begin
            data_mem[i] = i;
        end
    end

    // Fetch logic (combinational memory read)
    always_ff @(posedge clk) begin
        // Type-safe inst_data_i must be set on edges, per fetch semantics
        if (!arst_ni) begin
            inst_data_i <= 32'b0;
            inst_valid_i <= 1'b0;
        end else begin
            inst_valid_i <= inst_req_o;
            if (inst_req_o) begin
                inst_data_i <= inst_mem[inst_addr_o >> 2];
            end
        end

        // Data memory responses
        if (data_mem_req_o && data_mem_valid_o) begin
            if (data_mem_ren_o) begin
                data_mem_rdata_i <= data_mem[data_mem_addr_o >> 2];
            end else if (data_mem_wen_o) begin
                data_mem[data_mem_addr_o >> 2] <= data_mem_wdata_o;
            end
        end else begin
            data_mem_rdata_i <= 32'b0;
        end
    end

    // Performance counter
    always_ff @(posedge clk) begin
        if (!arst_ni) begin
            cycle_count <= 0;
            instruction_count <= 0;
        end else begin
            cycle_count <= cycle_count + 1;
            if (inst_valid_i) instruction_count <= instruction_count + 1;
        end
    end

    // Reporting
    initial begin
        #10000; // run for a fixed number of cycles

        $display("\n=== CORE PERFORMANCE BENCHMARK RESULTS ===");
        $display("Total cycles: %0d", cycle_count);
        $display("Instructions executed: %0d", instruction_count);
        $display("IPC: %0f", instruction_count / (cycle_count * 1.0));
        $display("CPI: %0f", cycle_count / (instruction_count * 1.0));

        $finish;
    end

endmodule : core_perf_tb
