// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Retirement history: a ring buffer of the last DEPTH instructions the core retired
// (or trapped on), taken from the core's trace port. It keeps its contents while the
// core is halted, so a debugger can read the path the core took to a breakpoint, a
// halt request or a hang.
//
// Entry `i` counts back from the newest: entry 0 is the most recent record.
//
//   pc, insn   address and encoding of the instruction
//   info       [0] trap  [1] interrupt taken in place of it  [6:2] cause
//              [11:7] destination register written (0: none)
//              [15:12] load byte mask  [19:16] store byte mask
//   data       the memory address for a load or store, else the value written to rd
module auriga_trace_buffer #(
    parameter int unsigned DEPTH = 8                // power of two, 2 to 64
) (
    input  logic              clk_i,
    input  logic              arst_ni,
    input  logic              enable_i,
    input  logic              clear_i,
    input  core_pkg::trace_t  trace_i,
    input  logic [5:0]        read_index_i,
    output logic [31:0]       entry_pc_o,
    output logic [31:0]       entry_insn_o,
    output logic [31:0]       entry_info_o,
    output logic [31:0]       entry_data_o,
    output logic [6:0]        count_o,              // valid entries, up to DEPTH
    output logic [31:0]       total_o               // records captured since the last clear
);
    localparam int unsigned INDEX_WIDTH = $clog2(DEPTH);

    initial begin
        if (DEPTH < 2 || DEPTH > 64 || (DEPTH & (DEPTH - 1)) != 0)
            $fatal(1, "auriga_trace_buffer: DEPTH must be a power of two from 2 to 64");
    end

    logic [31:0] pc_q   [DEPTH];
    logic [31:0] insn_q [DEPTH];
    logic [31:0] info_q [DEPTH];
    logic [31:0] data_q [DEPTH];
    logic [INDEX_WIDTH-1:0] head_q;                 // next entry to write
    logic [DEPTH-1:0] written_q;                    // slots recorded since the last clear
    logic [6:0]  count_q;
    logic [31:0] total_q;

    logic [31:0] record_info;
    logic [31:0] record_data;
    logic [INDEX_WIDTH-1:0] read_slot;

    always_comb begin
        record_info = '0;
        record_info[0]     = trace_i.trap;
        record_info[1]     = trace_i.intr;
        record_info[6:2]   = trace_i.cause;
        record_info[11:7]  = trace_i.rd_addr;
        record_info[15:12] = trace_i.mem_rmask;
        record_info[19:16] = trace_i.mem_wmask;
        record_data = (trace_i.mem_rmask != 4'b0 || trace_i.mem_wmask != 4'b0) ?
                      trace_i.mem_addr : trace_i.rd_wdata;
    end

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            head_q <= '0;
            written_q <= '0;
            count_q <= '0;
            total_q <= '0;
        end else if (clear_i) begin
            head_q <= '0;
            written_q <= '0;
            count_q <= '0;
            total_q <= '0;
        end else if (enable_i && trace_i.valid) begin
            written_q[head_q] <= 1'b1;
            pc_q[head_q] <= trace_i.pc;
            insn_q[head_q] <= trace_i.insn;
            info_q[head_q] <= record_info;
            data_q[head_q] <= record_data;
            head_q <= head_q + 1'b1;
            if (count_q != 7'(DEPTH))
                count_q <= count_q + 7'd1;
            total_q <= total_q + 32'd1;
        end
    end

    assign read_slot = head_q - 1'b1 - read_index_i[INDEX_WIDTH-1:0];
    assign count_o = count_q;
    assign total_o = total_q;

    always_comb begin
        entry_pc_o = '0;
        entry_insn_o = '0;
        entry_info_o = '0;
        entry_data_o = '0;
        // A valid bit per slot rather than `read_index_i < count_q`: the comparison would
        // add a carry chain to the register read path, which is long on FPGAs.
        if ((7'(read_index_i) >> INDEX_WIDTH) == '0 && written_q[read_slot]) begin
            entry_pc_o = pc_q[read_slot];
            entry_insn_o = insn_q[read_slot];
            entry_info_o = info_q[read_slot];
            entry_data_o = data_q[read_slot];
        end
    end
endmodule : auriga_trace_buffer
