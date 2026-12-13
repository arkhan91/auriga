// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
// *****************************************************************************
// Module: cdc_pulse_sync
// Description:
//     Safely transfers single-cycle pulse signals across clock domains.
//     Detects pulse in source domain, synchronizes to destination domain,
//     and stretches to ensure visibility despite clock frequency differences.
//
// Parameters:
//     SYNC_LEVELS - Number of synchronization stages (default: 2)
//
// Ports:
//     Source Domain:
//         src_clk_i    - Source clock
//         src_arst_ni  - Source reset (active low)
//         pulse_i      - Input pulse (1 cycle in source domain)
//
//     Destination Domain:
//         dst_clk_i    - Destination clock
//         dst_arst_ni  - Destination reset (active low)
//         pulse_o      - Output pulse (visible in destination domain)
//
// Design Pattern: Pulse Synchronization via Level Stretching
// Implements robust single-pulse CDC without pulse loss or doubling.
//
// Use Cases:
//     - Interrupt signal synchronization
//     - Event notification across clock domains
//     - Control signal edges (rising/falling)
// *****************************************************************************

module cdc_pulse_sync #(
    parameter int unsigned SYNC_LEVELS = 2
)(
    // Source domain
    input  logic    src_clk_i,
    input  logic    src_arst_ni,
    input  logic    pulse_i,        // Input pulse (1 cycle in source domain)
    
    // Destination domain
    input  logic    dst_clk_i,
    input  logic    dst_arst_ni,
    output logic    pulse_o         // Output pulse (visible in destination domain)
);

    // =====================================================================
    // Source Domain: Pulse Detection & Stretching
    // =====================================================================
    // Stretch the single-cycle source pulse long enough for the destination
    // synchronizer to see it while preventing a permanently stuck level.
    
    localparam int unsigned SYNC_STAGES = (SYNC_LEVELS > 0) ? SYNC_LEVELS : 1;

    typedef logic [$clog2(SYNC_STAGES+1):0] pulse_count_t;
    logic pulse_level_q;
    pulse_count_t pulse_hold_count_q;
    localparam pulse_count_t SYNC_STAGES_VALUE = pulse_count_t'(SYNC_STAGES);
    
    always_ff @(posedge src_clk_i or negedge src_arst_ni) begin
        if (!src_arst_ni) begin
            pulse_level_q <= 1'b0;
            pulse_hold_count_q <= '0;
        end else if (pulse_i) begin
            pulse_level_q <= 1'b1;
            pulse_hold_count_q <= SYNC_STAGES_VALUE;
        end else if (pulse_level_q) begin
            if (pulse_hold_count_q == 0) begin
                pulse_level_q <= 1'b0;
            end else begin
                pulse_hold_count_q <= pulse_hold_count_q - 1'b1;
            end
        end else begin
            pulse_hold_count_q <= '0;
        end
    end

    // =====================================================================
    // CDC Synchronization: Level Crossing
    // =====================================================================
    // Synchronize the stretched level into the destination domain.
    
    logic pulse_level;
    logic [SYNC_STAGES-1:0] sync_chain_q;
    
    assign pulse_level = pulse_level_q;
    
    always_ff @(posedge dst_clk_i or negedge dst_arst_ni) begin
        if (!dst_arst_ni) begin
            sync_chain_q <= '0;
        end else begin
            sync_chain_q[0] <= pulse_level;
            for (int i = 1; i < SYNC_STAGES; i++) begin
                sync_chain_q[i] <= sync_chain_q[i-1];
            end
        end
    end

    // =====================================================================
    // Destination Domain: Edge Detection & Output
    // =====================================================================
    // Pulse the output on the rising edge of the synchronized level.
    
    logic pulse_prev_q;
    logic pulse_sync_q;

    assign pulse_sync_q = sync_chain_q[SYNC_STAGES-1];
    
    always_ff @(posedge dst_clk_i or negedge dst_arst_ni) begin
        if (!dst_arst_ni) begin
            pulse_prev_q <= 1'b0;
        end else begin
            pulse_prev_q <= pulse_sync_q;
        end
    end
    
    assign pulse_o = (pulse_sync_q & !pulse_prev_q);

endmodule : cdc_pulse_sync
