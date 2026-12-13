// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Reset controller: reset synchronization and software-controlled reset domains.
//
//   system     released SYNC_STAGES clock edges after arst_ni is released. It
//              resets the interconnect, memories, DMA and the system controller
//              itself; software cannot assert it.
//   core       system reset OR a software reset of SOFT_RESET_CYCLES cycles.
//   peripheral system reset OR a software hold.
//
// Assertion is asynchronous from arst_ni. Software reset is a synchronous request
// and therefore needs a running clock. This block generates no clock; the
// peripheral clock enable is a control output only and is applied by the
// integrator (see auriga_syscon).
module auriga_reset_ctrl #(
    parameter int unsigned SYNC_STAGES = 2,
    parameter int unsigned SOFT_RESET_CYCLES = 2
) (
    input  logic clk_i,
    input  logic arst_ni,
    input  logic core_reset_request_i,       // one-cycle pulse
    input  logic peripheral_reset_hold_i,    // level
    output logic system_reset_ni_o,
    output logic core_reset_ni_o,
    output logic peripheral_reset_ni_o,
    output logic core_reset_active_o,
    output logic peripheral_reset_active_o
);
    localparam int unsigned CounterWidth =
        (SOFT_RESET_CYCLES <= 1) ? 1 : $clog2(SOFT_RESET_CYCLES + 1);

    initial begin
        if (SYNC_STAGES < 2)
            $fatal(1, "auriga_reset_ctrl needs at least two synchronizer stages");
        if (SOFT_RESET_CYCLES < 1)
            $fatal(1, "auriga_reset_ctrl needs a soft reset of at least one cycle");
    end

    logic [SYNC_STAGES-1:0]   sync_q;
    logic [CounterWidth-1:0]  soft_count_q;
    logic                     soft_reset_q;

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni)
            sync_q <= '0;
        else
            sync_q <= {sync_q[SYNC_STAGES-2:0], 1'b1};
    end

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            soft_count_q <= '0;
            soft_reset_q <= 1'b0;
        end else begin
            if (core_reset_request_i) begin
                soft_count_q <= CounterWidth'(SOFT_RESET_CYCLES - 1);
                soft_reset_q <= 1'b1;
            end else if (soft_count_q != '0) begin
                soft_count_q <= soft_count_q - 1'b1;
            end else begin
                soft_reset_q <= 1'b0;
            end
        end
    end

    assign system_reset_ni_o = sync_q[SYNC_STAGES-1];
    assign core_reset_ni_o = system_reset_ni_o && !soft_reset_q;
    assign peripheral_reset_ni_o = system_reset_ni_o && !peripheral_reset_hold_i;
    assign core_reset_active_o = soft_reset_q;
    assign peripheral_reset_active_o = peripheral_reset_hold_i;
endmodule : auriga_reset_ctrl
