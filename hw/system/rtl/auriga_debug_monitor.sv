// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Debug monitor: passive observation of the SoC fabric and the core, readable from
// software or, through system bus access, from a JTAG debugger without stopping the
// core. It sits inside the system controller's register window (the system
// controller forwards the offsets below to this block).
//
//   0x028 DEBUG_STATUS  RO/W1C  [15:0] host h received a denied response (sticky)
//                               [31:16] device d answered with a denied response (sticky)
//   0x02C DEBUG_CORE    RO/W1C  [0] instruction access error  [1] data access error (sticky)
//   0x030 DEBUG_CTRL    WO      [0] write 1: clear every counter and capture
//
//   0x100 + 0x20*h      host h link monitor   (h < NUM_HOSTS, host order of the fabric)
//   0x300 + 0x20*d      device d link monitor (d < NUM_DEVICES, fabric slot order)
//     +0x00 LAST_ADDR    +0x04 LAST_INFO     +0x08 ACCESSES      +0x0C ERRORS
//     +0x10 ERROR_ADDR   +0x14 ERROR_INFO    +0x18 PENDING_AGE   +0x1C MAX_LATENCY
//     (field layout: see auriga_link_monitor)
//
//   0x500 TRACE_CTRL    RW      [0] record (resets to 1)  [1] write 1: clear the history
//   0x504 TRACE_STATUS  RO      [6:0] valid entries  [14:8] depth  [16] history implemented
//   0x508 TRACE_TOTAL   RO      instructions recorded since the last clear
//   0x510 + 0x10*i      trace entry i, newest first (i < TRACE_DEPTH)
//     +0x00 PC   +0x04 INSN   +0x08 INFO   +0x0C DATA   (see auriga_trace_buffer)
//
// Unmapped offsets and writes to read-only registers are reported through
// reg_error_o, and a rejected write changes nothing.
module auriga_debug_monitor #(
    parameter int unsigned NUM_HOSTS   = 4,
    parameter int unsigned NUM_DEVICES = 10,
    parameter int unsigned TRACE_DEPTH = 0           // 0: no history, else a power of two to 64
) (
    input  logic              clk_i,
    input  logic              arst_ni,
    input  logic [11:0]       reg_addr_i,
    input  logic              reg_we_i,
    input  logic [31:0]       reg_wdata_i,
    output logic [31:0]       reg_rdata_o,
    output logic              reg_error_o,
    input  tlul_pkg::tl_h2d_t host_h2d_i [NUM_HOSTS],
    input  tlul_pkg::tl_d2h_t host_d2h_i [NUM_HOSTS],
    input  tlul_pkg::tl_h2d_t device_h2d_i [NUM_DEVICES],
    input  tlul_pkg::tl_d2h_t device_d2h_i [NUM_DEVICES],
    input  logic              instruction_error_i,
    input  logic              data_error_i,
    input  core_pkg::trace_t  trace_i
);
    // Offsets in the system controller window. The names after OFF_ match
    // hw/system/data/syscon_regs.json; the per-link blocks start at their first register.
    localparam logic [11:0] OFF_DEBUG_STATUS      = 12'h028;
    localparam logic [11:0] OFF_DEBUG_CORE        = 12'h02C;
    localparam logic [11:0] OFF_DEBUG_CTRL        = 12'h030;
    localparam logic [11:0] OFF_HOST_LAST_ADDR    = 12'h100;
    localparam logic [11:0] OFF_DEVICE_LAST_ADDR  = 12'h300;
    localparam logic [11:0] LINK_END              = 12'h500;
    localparam logic [11:0] OFF_TRACE_CTRL        = 12'h500;
    localparam logic [11:0] OFF_TRACE_STATUS      = 12'h504;
    localparam logic [11:0] OFF_TRACE_TOTAL       = 12'h508;
    localparam logic [11:0] OFF_TRACE_PC          = 12'h510;

    initial begin
        if (NUM_HOSTS > 16 || NUM_DEVICES > 16)
            $fatal(1, "auriga_debug_monitor: at most 16 hosts and 16 devices");
    end

    logic        clear_all;
    logic [15:0] host_clear_error;
    logic [15:0] device_clear_error;
    logic [15:0] host_sticky;
    logic [15:0] device_sticky;
    logic        write_ok;

    logic [31:0] host_word   [NUM_HOSTS][8];
    logic [31:0] device_word [NUM_DEVICES][8];

    // ------------------------------------------------------------------
    // Link monitors
    // ------------------------------------------------------------------
    for (genvar host = 0; host < NUM_HOSTS; host++) begin : gen_host_monitor
        auriga_link_monitor u_monitor (
            .clk_i(clk_i),
            .arst_ni(arst_ni),
            .clear_i(clear_all),
            .clear_error_i(host_clear_error[host]),
            .link_h2d_i(host_h2d_i[host]),
            .link_d2h_i(host_d2h_i[host]),
            .last_addr_o(host_word[host][0]),
            .last_info_o(host_word[host][1]),
            .accesses_o(host_word[host][2]),
            .errors_o(host_word[host][3]),
            .error_addr_o(host_word[host][4]),
            .error_info_o(host_word[host][5]),
            .pending_age_o(host_word[host][6]),
            .max_latency_o(host_word[host][7]),
            .error_sticky_o(host_sticky[host])
        );
    end
    for (genvar host = NUM_HOSTS; host < 16; host++) begin : gen_host_unused
        assign host_sticky[host] = 1'b0;
    end

    for (genvar device = 0; device < NUM_DEVICES; device++) begin : gen_device_monitor
        auriga_link_monitor u_monitor (
            .clk_i(clk_i),
            .arst_ni(arst_ni),
            .clear_i(clear_all),
            .clear_error_i(device_clear_error[device]),
            .link_h2d_i(device_h2d_i[device]),
            .link_d2h_i(device_d2h_i[device]),
            .last_addr_o(device_word[device][0]),
            .last_info_o(device_word[device][1]),
            .accesses_o(device_word[device][2]),
            .errors_o(device_word[device][3]),
            .error_addr_o(device_word[device][4]),
            .error_info_o(device_word[device][5]),
            .pending_age_o(device_word[device][6]),
            .max_latency_o(device_word[device][7]),
            .error_sticky_o(device_sticky[device])
        );
    end
    for (genvar device = NUM_DEVICES; device < 16; device++) begin : gen_device_unused
        assign device_sticky[device] = 1'b0;
    end

    // ------------------------------------------------------------------
    // Core error flags and retirement history
    // ------------------------------------------------------------------
    logic instruction_error_q;
    logic data_error_q;
    logic trace_enable_q;
    logic trace_clear;
    logic [5:0]  trace_read_index;
    logic [31:0] trace_pc;
    logic [31:0] trace_insn;
    logic [31:0] trace_info;
    logic [31:0] trace_data;
    logic [6:0]  trace_count;
    logic [31:0] trace_total;

    if (TRACE_DEPTH > 0) begin : gen_trace
        auriga_trace_buffer #(
            .DEPTH(TRACE_DEPTH)
        ) u_trace_buffer (
            .clk_i(clk_i),
            .arst_ni(arst_ni),
            .enable_i(trace_enable_q),
            .clear_i(trace_clear),
            .trace_i(trace_i),
            .read_index_i(trace_read_index),
            .entry_pc_o(trace_pc),
            .entry_insn_o(trace_insn),
            .entry_info_o(trace_info),
            .entry_data_o(trace_data),
            .count_o(trace_count),
            .total_o(trace_total)
        );
    end else begin : gen_no_trace
        assign trace_pc = '0;
        assign trace_insn = '0;
        assign trace_info = '0;
        assign trace_data = '0;
        assign trace_count = '0;
        assign trace_total = '0;
    end

    // ------------------------------------------------------------------
    // Register decode
    // ------------------------------------------------------------------
    logic        mapped;
    logic        read_only;
    logic [11:0] link_offset;
    logic [7:0]  entry_offset;
    int unsigned link_index;
    int unsigned entry_index;

    assign link_offset = reg_addr_i - ((reg_addr_i < OFF_DEVICE_LAST_ADDR) ? OFF_HOST_LAST_ADDR : OFF_DEVICE_LAST_ADDR);
    // Entries are 16 bytes and the first is 16-byte aligned.
    assign entry_offset = reg_addr_i[11:4] - OFF_TRACE_PC[11:4];
    assign link_index = int'(link_offset[8:5]);
    assign entry_index = int'(entry_offset);

    always_comb begin
        reg_rdata_o = '0;
        mapped = 1'b0;
        read_only = 1'b0;
        trace_read_index = '0;

        if (reg_addr_i == OFF_DEBUG_STATUS) begin
            mapped = 1'b1;
            reg_rdata_o = {device_sticky, host_sticky};
        end else if (reg_addr_i == OFF_DEBUG_CORE) begin
            mapped = 1'b1;
            reg_rdata_o = {30'b0, data_error_q, instruction_error_q};
        end else if (reg_addr_i == OFF_DEBUG_CTRL) begin
            mapped = 1'b1;
        end else if (reg_addr_i >= OFF_HOST_LAST_ADDR && reg_addr_i < OFF_DEVICE_LAST_ADDR) begin
            if (link_index < NUM_HOSTS) begin
                mapped = 1'b1;
                read_only = 1'b1;
                reg_rdata_o = host_word[link_index][reg_addr_i[4:2]];
            end
        end else if (reg_addr_i >= OFF_DEVICE_LAST_ADDR && reg_addr_i < LINK_END) begin
            if (link_index < NUM_DEVICES) begin
                mapped = 1'b1;
                read_only = 1'b1;
                reg_rdata_o = device_word[link_index][reg_addr_i[4:2]];
            end
        end else if (reg_addr_i == OFF_TRACE_CTRL) begin
            mapped = 1'b1;
            reg_rdata_o = {31'b0, trace_enable_q};
        end else if (reg_addr_i == OFF_TRACE_STATUS) begin
            mapped = 1'b1;
            read_only = 1'b1;
            reg_rdata_o = {15'b0, TRACE_DEPTH > 0, 1'b0, 7'(TRACE_DEPTH), 1'b0, trace_count};
        end else if (reg_addr_i == OFF_TRACE_TOTAL) begin
            mapped = 1'b1;
            read_only = 1'b1;
            reg_rdata_o = trace_total;
        end else if (reg_addr_i >= OFF_TRACE_PC && TRACE_DEPTH > 0 &&
                     entry_index < TRACE_DEPTH) begin
            mapped = 1'b1;
            read_only = 1'b1;
            trace_read_index = 6'(entry_index);
            case (reg_addr_i[3:2])
                2'd0:    reg_rdata_o = trace_pc;
                2'd1:    reg_rdata_o = trace_insn;
                2'd2:    reg_rdata_o = trace_info;
                default: reg_rdata_o = trace_data;
            endcase
        end
    end

    assign reg_error_o = !mapped || (reg_we_i && read_only);
    assign write_ok = reg_we_i && !reg_error_o;

    always_comb begin
        clear_all = write_ok && reg_addr_i == OFF_DEBUG_CTRL && reg_wdata_i[0];
        trace_clear = write_ok && reg_addr_i == OFF_TRACE_CTRL && reg_wdata_i[1];
        host_clear_error = '0;
        device_clear_error = '0;
        if (write_ok && reg_addr_i == OFF_DEBUG_STATUS) begin
            host_clear_error = reg_wdata_i[15:0];
            device_clear_error = reg_wdata_i[31:16];
        end
    end

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            instruction_error_q <= 1'b0;
            data_error_q <= 1'b0;
            trace_enable_q <= 1'b1;
        end else begin
            if (instruction_error_i)
                instruction_error_q <= 1'b1;
            if (data_error_i)
                data_error_q <= 1'b1;
            if (write_ok && reg_addr_i == OFF_DEBUG_CORE) begin
                if (reg_wdata_i[0] && !instruction_error_i)
                    instruction_error_q <= 1'b0;
                if (reg_wdata_i[1] && !data_error_i)
                    data_error_q <= 1'b0;
            end
            if (clear_all) begin
                instruction_error_q <= 1'b0;
                data_error_q <= 1'b0;
            end
            if (write_ok && reg_addr_i == OFF_TRACE_CTRL)
                trace_enable_q <= reg_wdata_i[0];
        end
    end
endmodule : auriga_debug_monitor
