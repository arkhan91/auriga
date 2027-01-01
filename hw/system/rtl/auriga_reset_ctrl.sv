// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Reset controller: reset synchronization, ordered release and one reset per domain.
//
// After arst_ni is released the resets are released in order, so that nothing starts
// before what it depends on:
//
//   1. system      after SYNC_STAGES clock edges: interconnect, system controller,
//                  interrupt controller, debug logic. Software cannot assert it.
//   2. domains     one edge later: one reset per device domain, asserted again while
//                  software holds the domain. peripheral_reset_ni_o is the same for
//                  the all-peripherals hold.
//   3. core        two edges after system; asserted again for SOFT_RESET_CYCLES by a
//                  software core reset.
//
// A software reset never cuts a bus transaction: it is asserted only once the domain's
// bus requests have completed (core_busy_i, domain_busy_i). The bus isolation cells
// must block new requests while a reset is requested (the hold inputs, and for the core
// the request and core_reset_active_o).
//
// Assertion is asynchronous from arst_ni. A software reset is a synchronous request
// and therefore needs a running clock. Every reset output comes from a flip-flop.
module auriga_reset_ctrl #(
    parameter int unsigned SYNC_STAGES = 2,
    parameter int unsigned SOFT_RESET_CYCLES = 2,
    parameter int unsigned NUM_DOMAINS = 1
) (
    input  logic                   clk_i,
    input  logic                   arst_ni,
    input  logic                   core_reset_request_i,       // one-cycle pulse
    input  logic                   core_busy_i,                // core-domain bus request outstanding
    input  logic                   peripheral_reset_hold_i,    // level
    input  logic [NUM_DOMAINS-1:0] domain_hold_i,              // level
    input  logic [NUM_DOMAINS-1:0] domain_busy_i,              // bus request outstanding
    output logic                   system_reset_ni_o,
    output logic                   core_reset_ni_o,
    output logic                   peripheral_reset_ni_o,
    output logic [NUM_DOMAINS-1:0] domain_reset_no,
    output logic                   core_reset_active_o,        // requested or in progress
    output logic                   peripheral_reset_active_o
);
    localparam int unsigned CounterWidth =
        (SOFT_RESET_CYCLES <= 1) ? 1 : $clog2(SOFT_RESET_CYCLES + 1);

    initial begin
        if (SYNC_STAGES < 2)
            $fatal(1, "auriga_reset_ctrl needs at least two synchronizer stages");
        if (SOFT_RESET_CYCLES < 1)
            $fatal(1, "auriga_reset_ctrl needs a soft reset of at least one cycle");
    end

    // One stage beyond the synchronizer orders the core after the device domains.
    logic [SYNC_STAGES:0]     sync_q;
    logic [CounterWidth-1:0]  soft_count_q, soft_count_d;
    logic                     soft_reset_q, soft_reset_d;
    logic                     core_pending_q;
    logic                     core_start;
    logic                     core_reset_nq, peripheral_reset_nq;
    logic [NUM_DOMAINS-1:0]   domain_reset_nq;

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni)
            sync_q <= '0;
        else
            sync_q <= {sync_q[SYNC_STAGES-1:0], 1'b1};
    end

    assign core_start = (core_reset_request_i || core_pending_q) && !core_busy_i;

    always_comb begin
        soft_count_d = soft_count_q;
        soft_reset_d = soft_reset_q;
        if (core_start) begin
            soft_count_d = CounterWidth'(SOFT_RESET_CYCLES - 1);
            soft_reset_d = 1'b1;
        end else if (soft_count_q != '0) begin
            soft_count_d = soft_count_q - 1'b1;
        end else begin
            soft_reset_d = 1'b0;
        end
    end

    // The reset outputs come straight from flip-flops: they drive asynchronous reset
    // pins, so no glitching logic may sit in between.
    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            soft_count_q        <= '0;
            soft_reset_q        <= 1'b0;
            core_pending_q      <= 1'b0;
            core_reset_nq       <= 1'b0;
            peripheral_reset_nq <= 1'b0;
            domain_reset_nq     <= '0;
        end else begin
            soft_count_q        <= soft_count_d;
            soft_reset_q        <= soft_reset_d;
            core_pending_q      <= (core_reset_request_i || core_pending_q) && !core_start;
            core_reset_nq       <= sync_q[SYNC_STAGES] && !soft_reset_d;
            peripheral_reset_nq <= sync_q[SYNC_STAGES-1] && !peripheral_reset_hold_i;
            // A hold waits for the domain to drain; once asserted it stays until released.
            for (int d = 0; d < NUM_DOMAINS; d++) begin
                domain_reset_nq[d] <= sync_q[SYNC_STAGES-1] &&
                    !(domain_hold_i[d] && (!domain_busy_i[d] || !domain_reset_nq[d]));
            end
        end
    end

    assign system_reset_ni_o = sync_q[SYNC_STAGES-1];
    assign core_reset_ni_o = core_reset_nq;
    assign peripheral_reset_ni_o = peripheral_reset_nq;
    assign domain_reset_no = domain_reset_nq;
    assign core_reset_active_o = core_pending_q || soft_reset_q;
    assign peripheral_reset_active_o = peripheral_reset_hold_i;
endmodule : auriga_reset_ctrl
