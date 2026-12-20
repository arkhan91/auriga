// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Core-local tightly coupled memory (TCM): a memory that belongs to the core, not to the
// bus. It sits inside auriga_core_complex next to the core's instruction and data ports,
// answers them without going through the TileLink bridge and the crossbar, and has fixed,
// known latency. It is not visible on the fabric (DMA does not reach it); the JTAG system
// bus access does, through the debug port below.
//
//   core instruction port   read only; one instruction per cycle in straight-line code
//                           (the word after the one being served is read ahead), one wait
//                           cycle after a jump
//   core data port          loads: one wait cycle; stores: no wait cycle; byte strobes
//   debug port              TileLink-UL, one request at a time, Get/Put of bytes, halfwords
//                           and words, the same checks and denied response as tlul_ram; used
//                           by the debugger to load code and read data without halting
//
// The array is a single-port auriga_ram_array (the technology-replaceable primitive, with
// a registered read). Priority: debug port, then the data port, then the instruction port;
// the instruction port is answered from its read-ahead and hold registers in the cycles it
// does not get the array. The debug port is rare (JTAG speed), so it costs the core at most
// a cycle per access. A store (from either writer) invalidates the read-ahead state, so code
// that has just been written is fetched again (a core with no cache needs no fence.i).
//
// A request is "a hit" when its address lies in [BASE_ADDR, BASE_ADDR + 4 * WORDS). The
// owner of the ports (auriga_core_complex) sends hits here and everything else to the
// bridge. WORDS is a power of two and BASE_ADDR is aligned to the size.
//
// Protocol on both ports, as the core expects it: the request and its address stay stable
// until `grant` is high; the data (loads) is valid in the cycle of the grant. A grant the
// core does not consume (the pipeline is frozen for another reason) is simply answered
// again.
module auriga_core_tcm #(
    parameter int unsigned WORDS = 1024,
    parameter logic [31:0] BASE_ADDR = 32'h1000_0000,
    parameter bit ENABLE_IPORT = 1'b1,    // 0: data port only (not executable)
    parameter bit ENABLE_DEBUG_PORT = 1'b1,
    parameter string INIT_FILE = ""       // simulation/FPGA only
) (
    input  logic        clk_i,
    input  logic        arst_ni,

    // Core instruction port
    input  logic        i_req_i,
    input  logic [31:0] i_addr_i,
    output logic        i_hit_o,
    output logic        i_grant_o,
    output logic [31:0] i_rdata_o,

    // Core data port
    input  logic        d_req_i,
    input  logic [31:0] d_addr_i,
    input  logic        d_write_i,
    input  logic [31:0] d_wdata_i,
    input  logic [3:0]  d_wstrb_i,
    output logic        d_hit_o,
    output logic        d_grant_o,
    output logic [31:0] d_rdata_o,

    // Debug port (TileLink-UL device); dbg_hit_o tells the router the address is ours
    input  tlul_pkg::tl_h2d_t dbg_host_i,
    output tlul_pkg::tl_d2h_t dbg_device_o,
    output logic              dbg_hit_o
);
    import tlul_pkg::*;

    localparam int unsigned IndexWidth = $clog2(WORDS);
    localparam logic [31:0] SizeBytes = 32'(WORDS) * 32'd4;
    localparam logic [31:0] WindowMask = ~(SizeBytes - 32'd1);

    initial begin
        if (WORDS < 2 || (WORDS & (WORDS - 1)) != 0)
            $fatal(1, "auriga_core_tcm: WORDS must be a power of two of at least 2");
        if ((BASE_ADDR & (SizeBytes - 32'd1)) != 32'd0)
            $fatal(1, "auriga_core_tcm: BASE_ADDR must be aligned to the TCM size");
    end

    // ------------------------------------------------------------------
    // Array and its arbitration
    // ------------------------------------------------------------------
    logic                  array_ce;
    logic                  array_we;
    logic [3:0]            array_be;
    logic [IndexWidth-1:0] array_addr;
    logic [31:0]           array_wdata;
    logic [31:0]           array_rdata;

    auriga_ram_array #(
        .DEPTH(WORDS),
        .INIT_FILE(INIT_FILE)
    ) u_array (
        .clk_i(clk_i),
        .ce_i(array_ce),
        .we_i(array_we),
        .be_i(array_be),
        .addr_i(array_addr),
        .wdata_i(array_wdata),
        .rdata_o(array_rdata)
    );

    // ------------------------------------------------------------------
    // Debug port: a small TileLink-UL device with one request in flight. The array result of
    // a read is copied into a register before the response is presented, so the response
    // stays valid however long the debugger takes to accept it.
    // ------------------------------------------------------------------
    logic                  dbg_busy_q;       // request accepted, response not yet taken
    logic                  dbg_resp_q;       // response valid
    logic                  dbg_capture_q;    // read data is on the array output this cycle
    tl_d_chan_t            dbg_d_q;
    logic                  dbg_fire;
    logic                  dbg_bad;
    logic                  dbg_array_use;
    logic                  dbg_write;
    logic [3:0]            dbg_expected_mask;
    logic                  dbg_aligned;
    logic                  dbg_supported;

    assign dbg_hit_o = ENABLE_DEBUG_PORT && ((dbg_host_i.a.address & WindowMask) == BASE_ADDR);
    assign dbg_fire = ENABLE_DEBUG_PORT && dbg_host_i.a_valid && !dbg_busy_q;
    assign dbg_write = dbg_host_i.a.opcode != TL_A_GET;

    always_comb begin
        dbg_expected_mask = 4'b0000;
        dbg_aligned = 1'b1;
        dbg_supported = 1'b1;
        case (dbg_host_i.a.size)
            2'd0: dbg_expected_mask = 4'b0001 << dbg_host_i.a.address[1:0];
            2'd1: begin
                dbg_expected_mask = 4'b0011 << {dbg_host_i.a.address[1], 1'b0};
                dbg_aligned = !dbg_host_i.a.address[0];
            end
            2'd2: begin
                dbg_expected_mask = 4'b1111;
                dbg_aligned = (dbg_host_i.a.address[1:0] == 2'b00);
            end
            default: dbg_supported = 1'b0;
        endcase

        dbg_bad = dbg_host_i.a.corrupt || !dbg_hit_o || !dbg_aligned || !dbg_supported;
        if (dbg_host_i.a.opcode == TL_A_GET || dbg_host_i.a.opcode == TL_A_PUT_FULL)
            dbg_bad = dbg_bad || (dbg_host_i.a.mask != dbg_expected_mask);
        else if (dbg_host_i.a.opcode == TL_A_PUT_PARTIAL)
            dbg_bad = dbg_bad || (dbg_host_i.a.mask == 4'b0000) ||
                      ((dbg_host_i.a.mask & ~dbg_expected_mask) != 4'b0000);
        else
            dbg_bad = 1'b1;
    end

    assign dbg_array_use = dbg_fire && !dbg_bad;

    assign dbg_device_o.a_ready = ENABLE_DEBUG_PORT && !dbg_busy_q;
    assign dbg_device_o.d_valid = dbg_resp_q && !dbg_capture_q;
    assign dbg_device_o.d = dbg_d_q;

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            dbg_busy_q <= 1'b0;
            dbg_resp_q <= 1'b0;
            dbg_capture_q <= 1'b0;
            dbg_d_q <= '0;
        end else begin
            dbg_capture_q <= 1'b0;
            if (dbg_fire) begin
                dbg_busy_q <= 1'b1;
                dbg_resp_q <= 1'b1;
                dbg_capture_q <= dbg_array_use && !dbg_write;
                dbg_d_q <= '0;
                dbg_d_q.opcode <= (dbg_host_i.a.opcode == TL_A_GET) ? TL_D_ACCESS_ACK_DATA
                                                                    : TL_D_ACCESS_ACK;
                dbg_d_q.size <= dbg_host_i.a.size;
                dbg_d_q.source <= dbg_host_i.a.source;
                dbg_d_q.denied <= dbg_bad;
            end
            // The read data is on the array output in the cycle after the access
            if (dbg_capture_q)
                dbg_d_q.data <= array_rdata;
            if (dbg_resp_q && dbg_host_i.d_ready && !dbg_capture_q) begin
                dbg_resp_q <= 1'b0;
                dbg_busy_q <= 1'b0;
            end
        end
    end

    // ------------------------------------------------------------------
    // Data port
    // ------------------------------------------------------------------
    logic [IndexWidth-1:0] d_index;
    logic                  d_access;
    logic                  d_write_issue;
    logic                  d_read_issue;
    logic                  d_pending_q;
    logic [IndexWidth-1:0] d_pending_index_q;

    assign d_hit_o = ((d_addr_i & WindowMask) == BASE_ADDR);
    assign d_index = d_addr_i[IndexWidth+1:2];
    assign d_access = d_req_i && d_hit_o;

    always_comb begin
        d_write_issue = 1'b0;
        d_read_issue = 1'b0;
        d_grant_o = 1'b0;
        if (d_access) begin
            if (d_write_i) begin
                if (!dbg_array_use) begin
                    d_write_issue = 1'b1;
                    d_grant_o = 1'b1;
                end
            end else if (d_pending_q && d_pending_index_q == d_index) begin
                d_grant_o = 1'b1;
            end else if (!dbg_array_use) begin
                d_read_issue = 1'b1;
            end
        end
    end

    assign d_rdata_o = (d_grant_o && !d_write_i) ? array_rdata : 32'd0;

    // ------------------------------------------------------------------
    // Instruction port: read ahead and a one-word hold
    // ------------------------------------------------------------------
    logic [IndexWidth-1:0] i_index;
    logic [IndexWidth-1:0] i_next_index;
    logic                  i_next_valid;
    logic                  i_access;
    logic                  hold_match;
    logic                  ahead_match;
    logic                  i_issue;
    logic [IndexWidth-1:0] i_issue_index;
    logic                  array_free;

    // ahead: the array output register holds the word at ahead_index_q
    // hold:  the word granted last time, kept for a request that repeats while the core waits
    logic                  ahead_valid_q;
    logic [IndexWidth-1:0] ahead_index_q;
    logic                  hold_valid_q;
    logic [IndexWidth-1:0] hold_index_q;
    logic [31:0]           hold_data_q;

    assign i_hit_o = ENABLE_IPORT && ((i_addr_i & WindowMask) == BASE_ADDR);
    assign i_index = i_addr_i[IndexWidth+1:2];
    assign i_next_index = i_index + IndexWidth'(1);
    assign i_next_valid = (i_index != IndexWidth'(WORDS - 1));
    assign i_access = i_req_i && i_hit_o;
    assign array_free = !d_write_issue && !d_read_issue && !dbg_array_use;

    assign hold_match = hold_valid_q && (hold_index_q == i_index);
    assign ahead_match = ahead_valid_q && (ahead_index_q == i_index);
    assign i_grant_o = i_access && (hold_match || ahead_match);
    assign i_rdata_o = !i_grant_o ? 32'd0 : (hold_match ? hold_data_q : array_rdata);

    always_comb begin
        i_issue = 1'b0;
        i_issue_index = i_index;
        if (i_access && array_free) begin
            if (hold_match || ahead_match) begin
                // Served: read the next word unless it is outside the window or already
                // waiting in the array output.
                if (i_next_valid && !(ahead_valid_q && ahead_index_q == i_next_index)) begin
                    i_issue = 1'b1;
                    i_issue_index = i_next_index;
                end
            end else begin
                i_issue = 1'b1;
                i_issue_index = i_index;
            end
        end
    end

    // ------------------------------------------------------------------
    // Array port mux: data port first
    // ------------------------------------------------------------------
    always_comb begin
        array_ce = 1'b0;
        array_we = 1'b0;
        array_be = 4'b0000;
        array_addr = i_issue_index;
        array_wdata = d_wdata_i;
        if (dbg_array_use) begin
            array_ce = 1'b1;
            array_we = dbg_write;
            array_be = dbg_write ? dbg_host_i.a.mask : 4'b0000;
            array_addr = dbg_host_i.a.address[IndexWidth+1:2];
            array_wdata = dbg_host_i.a.data;
        end else if (d_write_issue) begin
            array_ce = 1'b1;
            array_we = 1'b1;
            array_be = d_wstrb_i;
            array_addr = d_index;
        end else if (d_read_issue) begin
            array_ce = 1'b1;
            array_addr = d_index;
        end else if (i_issue) begin
            array_ce = 1'b1;
            array_addr = i_issue_index;
        end
    end

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            d_pending_q <= 1'b0;
            d_pending_index_q <= '0;
            ahead_valid_q <= 1'b0;
            ahead_index_q <= '0;
            hold_valid_q <= 1'b0;
            hold_index_q <= '0;
            hold_data_q <= '0;
        end else begin
            d_pending_q <= d_read_issue;
            d_pending_index_q <= d_index;

            if (dbg_array_use) begin
                // a debugger write may change code; a debugger read moves the array output
                ahead_valid_q <= 1'b0;
                if (dbg_write) hold_valid_q <= 1'b0;
            end else if (d_write_issue) begin
                ahead_valid_q <= 1'b0;
                hold_valid_q <= 1'b0;
            end else if (d_read_issue) begin
                ahead_valid_q <= 1'b0;
            end else if (i_issue) begin
                ahead_valid_q <= 1'b1;
                ahead_index_q <= i_issue_index;
            end

            if (i_grant_o && !hold_match && !d_write_issue && !(dbg_array_use && dbg_write)) begin
                hold_valid_q <= 1'b1;
                hold_index_q <= i_index;
                hold_data_q <= array_rdata;
            end
        end
    end
endmodule : auriga_core_tcm
