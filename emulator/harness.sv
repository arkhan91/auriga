// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
import core_pkg::*;

module auriga_harness #(
    parameter int MEM_KB = 4   // Size of each memory in KiB; the data memory starts at MEM_KB * 1024
) (
    input logic clk_i,         // Clock input, controlled by the C++ file
    input logic arst_ni,       // Asynchronous reset (active low), controlled by the C++ file

    // Core I/O signals
    output logic inst_req_o,          // Instruction request signal
    input  logic inst_grnt_i,         // Instruction grant signal
    output logic [31:0] inst_addr_o,  // Instruction address
    input  logic [31:0] inst_data_i,  // Instruction data
    input  logic inst_valid_i,        // Instruction valid signal

    output logic data_mem_req_o,      // Data memory request signal
    input  logic data_mem_grnt_i,     // Data memory grant signal
    output logic [31:0] data_mem_addr_o, // Data memory address
    input  logic [31:0] data_mem_rdata_i, // Data memory read data
    output logic [31:0] data_mem_wdata_o, // Data memory write data
    output logic [3:0] data_mem_wstrb_o, // Data memory byte enables
    output logic data_mem_valid_o,    // Data memory valid signal
    output logic data_mem_ren_o,      // Data memory read enable
    output logic data_mem_wen_o       // Data memory write enable
);

// Instruction and data memory arrays
localparam int MEM_WORDS = MEM_KB * 256;
localparam int IDX_W = $clog2(MEM_WORDS);
localparam logic [31:0] DMEM_BASE = 32'(MEM_KB * 1024);
localparam logic [31:0] CONSOLE_ADDR = 32'hF000_0000; // byte store = print a character

logic [31:0] instruction_memory [0:MEM_WORDS-1]; // program image at 0
logic [31:0] data_memory [0:MEM_WORDS-1];        // RAM at DMEM_BASE
integer max_cycles;
integer cycle;

always @(posedge clk_i) begin
    if (!arst_ni) cycle <= 0;
    else          cycle <= cycle + 1;
end


    // Mock signals for testing
logic mock_inst_grnt;
logic [31:0] mock_inst_data;
logic mock_inst_valid;

logic mock_data_mem_grnt;
logic [31:0] mock_data_mem_rdata;

// Assign mock signals to module inputs
//assign inst_grnt_i = mock_inst_grnt;
//assign inst_data_i = mock_inst_data;
//assign inst_valid_i = mock_inst_valid;
//
//assign data_mem_grnt_i = mock_data_mem_grnt;
//assign data_mem_rdata_i = mock_data_mem_rdata;





    // Instantiate the core module
trace_t trace;

core #(
  .TRACE_EN(1'b1)
) u_core (
  .clk_i(clk_i),
  .arst_ni(arst_ni),
  .debug_halt_req_i(1'b0),
  .debug_resume_i(1'b0),
  .debug_resume_pc_i(32'b0),
  .debug_step_i(1'b0),
  .debug_ebreakm_i(1'b0),
  .debug_fetch_busy_i(1'b0),
  .debug_halted_o(),
  .debug_pc_o(),
  .debug_gpr_we_i(1'b0),
  .debug_gpr_addr_i(5'b0),
  .debug_gpr_wdata_i(32'b0),
  .debug_gpr_rdata_o(),
  .debug_csr_req_i(1'b0),
  .debug_csr_we_i(1'b0),
  .debug_csr_addr_i(12'b0),
  .debug_csr_wdata_i(32'b0),
  .debug_csr_rdata_o(),
  .debug_csr_exists_o(),
  .irq_external_i(1'b0),
  .irq_timer_i(1'b0),
  .irq_software_i(1'b0),
  // Instruction memory interface
  .inst_req_o(inst_req_o),
  .inst_grnt_i(mock_inst_grnt),
  .inst_addr_o(inst_addr_o),
  .inst_data_i(mock_inst_data),
  .inst_valid_i(mock_inst_valid),
  // Data memory interface
  .data_mem_req_o(data_mem_req_o),
  .data_mem_grnt_i(mock_data_mem_grnt),
  .data_mem_addr_o(data_mem_addr_o),
  .data_mem_rdata_i(mock_data_mem_rdata),
  .data_mem_wdata_o(data_mem_wdata_o),
  .data_mem_wstrb_o(data_mem_wstrb_o),
  .data_mem_valid_o(data_mem_valid_o),
  .data_mem_ren_o(data_mem_ren_o),
  .data_mem_wen_o(data_mem_wen_o),
  .trace_o(trace)
);

    // Task to generate mock instructions
/*task mock_instructions(
  input [31:0] address,         // Address of the instruction
  input string instr_type,      // Instruction type (e.g., "addi", "add")
  input [4:0]  rd,              // Destination register
  input [4:0]  rs1,             // Source register 1
  input [31:0] immediate_or_rs2 // Immediate value or Source register 2
);
  begin
      case (instr_type)
          "addi": mock_inst_data = {immediate_or_rs2[11:0], rs1, 3'b000, rd, 7'b0010011}; // ADDI
          "add" : mock_inst_data = {7'b0000000, immediate_or_rs2[4:0], rs1, 3'b000, rd, 7'b0110011}; // ADD
          "ld"  : mock_inst_data = {immediate_or_rs2[11:0], rs1, 3'b011, rd, 7'b0000011}; // Load Word (LD)
          "st"  : mock_inst_data = {immediate_or_rs2[11:5], rd, rs1, 3'b010, immediate_or_rs2[4:0], 7'b0100011}; // Store Word (ST)
          default: mock_inst_data = 32'h00000000; // NOP
      endcase
      $display("Generated instruction: %b (type: %s)", mock_inst_data, instr_type);
      
  end
endtask
*/
// The core fetches synchronously through valid/grant, so the ROM model responds
// combinationally to the current address and writes RAM on the active clock edge.
always_comb begin
    mock_inst_grnt = 1'b1;
    mock_inst_valid = inst_req_o;
    mock_inst_data = instruction_memory[inst_addr_o[IDX_W+1:2]];

    mock_data_mem_grnt = 1'b1;
    if (data_mem_req_o && data_mem_ren_o) begin
        if (data_mem_addr_o < DMEM_BASE)
            mock_data_mem_rdata = instruction_memory[data_mem_addr_o[IDX_W+1:2]];
        else
            mock_data_mem_rdata = data_memory[data_mem_addr_o[IDX_W+1:2]];
    end else begin
        mock_data_mem_rdata = 32'h00000000;
    end
end

always_ff @(posedge clk_i) begin
    if (arst_ni && data_mem_req_o && data_mem_wen_o) begin
        for (int lane = 0; lane < 4; lane++) begin
            if (data_mem_wstrb_o[lane] && data_mem_addr_o != CONSOLE_ADDR) begin
                data_memory[data_mem_addr_o[IDX_W+1:2]][lane * 8 +: 8]
                    <= data_mem_wdata_o[lane * 8 +: 8];
            end
        end
        if ($test$plusargs("riscv_smoke") &&
            data_mem_addr_o == DMEM_BASE &&
            data_mem_wstrb_o == 4'b1111) begin
            if (data_mem_wdata_o == 32'h0000005a) begin
                $display("RISCV_SMOKE_PASS");
                $finish;
            end else begin
                $fatal(1, "RISCV_SMOKE_FAIL: unexpected result=%08h", data_mem_wdata_o);
            end
        end
        // Console: a byte store to CONSOLE_ADDR prints the character (puts/printf for programs)
        if (data_mem_addr_o == CONSOLE_ADDR && data_mem_wstrb_o[0])
            $write("%c", data_mem_wdata_o[7:0]);
        // +bench: the program fills a result block at DMEM_BASE (cycles, instret, value) and
        // then stores the status word 0x5A (pass) or another code (fail) to DMEM_BASE.
        if ($test$plusargs("bench") &&
            data_mem_addr_o == DMEM_BASE &&
            data_mem_wstrb_o == 4'b1111) begin
            if (data_mem_wdata_o == 32'h0000005a) begin
                $display("BENCH_PASS cycles=%0d instret=%0d value=%08h",
                         data_memory[1], data_memory[2], data_memory[3]);
                $finish;
            end else begin
                $fatal(1, "BENCH_FAIL: status=%08h value=%08h", data_mem_wdata_o, data_memory[3]);
            end
        end
    end
end

    // Task to load instructions into instruction memory
task load_instructions();
    string mem_file;
begin
    if ($value$plusargs("mem=%s", mem_file)) begin
        $display("Loading program: %0s", mem_file);
        $readmemh(mem_file, instruction_memory);
    end else if ($test$plusargs("riscv_smoke")) begin
        $readmemh("../sw/simple/core_smoke.mem", instruction_memory);
    end else if (!$test$plusargs("use_default_bench")) begin
        // Load the linker-script firmware image.
        $readmemh("../sw/simple/hello_world_ld.mem", instruction_memory);
    end else begin
        $readmemh("../sw/simple/drystone_nostd.mem", instruction_memory);
    end
end
endtask

    // Task to load data into data memory
task load_data();
begin
    data_memory[1] = 32'hDEADBEEF; // Example data
    data_memory[2] = 32'hCAFEBABE;
    data_memory[3] = 32'h12345678;
    data_memory[4] = 32'hFEDCBA98;
end
endtask

// Testbench initial block
initial begin
$display("Starting simulation...");

// Load instructions and data
load_instructions();
load_data();

// Wait for reset deassertion
@(posedge arst_ni);

// Run for +max_cycles=N clock cycles (default 1000) after reset
if (!$value$plusargs("max_cycles=%d", max_cycles)) max_cycles = 1000;
repeat (max_cycles) @(posedge clk_i);

if ($test$plusargs("riscv_smoke")) begin
    $fatal(1, "RISCV_SMOKE_FAIL: timed out waiting for the result store");
end

// End simulation
$display("Simulation complete.");
$finish;
end

// +monitor: raw bus activity on every signal change
initial begin
    if ($test$plusargs("monitor")) begin
        $display("Time\tClock\tReset\tPC\tInst\tALU Result");
        $monitor("%0t\t%b\t%b\t%h\t%h\t%h\t%b\t%b\t%h\t%h\t%b",
            $time, clk_i, arst_ni, inst_addr_o, mock_inst_data, data_mem_wdata_o,
            data_mem_req_o, data_mem_wen_o, data_mem_addr_o, data_mem_wdata_o,
            data_mem_wstrb_o);
    end
end

// +trace: one line per retired instruction, from the core's retirement trace port
always @(posedge clk_i) begin
    if ($test$plusargs("trace") && arst_ni && trace.valid) begin
        $write("[cycle %0d] pc=%08h insn=%08h", cycle, trace.pc, trace.insn);
        if (trace.trap)
            $write(" TRAP cause=%0d", trace.cause);
        else if (trace.intr)
            $write(" IRQ cause=%0d", trace.cause);
        else if (trace.rd_addr != 5'd0)
            $write(" x%0d<=%08h", trace.rd_addr, trace.rd_wdata);
        if (|trace.mem_rmask)
            $write(" load [%08h]=%08h", trace.mem_addr, trace.mem_rdata);
        if (|trace.mem_wmask)
            $write(" store [%08h]<=%08h mask=%b", trace.mem_addr, trace.mem_wdata, trace.mem_wmask);
        $write("\n");
    end
end

endmodule : auriga_harness
