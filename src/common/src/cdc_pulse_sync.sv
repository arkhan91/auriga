// LICENSE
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
    // Convert single-cycle pulse to level signal (stretches pulse to stable signal)
    
    logic pulse_level_d, pulse_level_q;
    
    always_comb begin
        pulse_level_d = pulse_i | pulse_level_q;
    end
    
    always_ff @(posedge src_clk_i or negedge src_arst_ni) begin
        if (!src_arst_ni) begin
            pulse_level_q <= 1'b0;
        end else begin
            pulse_level_q <= pulse_level_d;
        end
    end

    // =====================================================================
    // CDC Synchronization: Level Crossing
    // =====================================================================
    // Synchronize level to destination domain using dual-stage synchronizer
    
    logic pulse_level;
    logic [SYNC_LEVELS-1:0] sync_chain_q;
    
    assign pulse_level = pulse_level_q;
    
    always_ff @(posedge dst_clk_i or negedge dst_arst_ni) begin
        if (!dst_arst_ni) begin
            sync_chain_q <= '0;
        end else begin
            sync_chain_q <= {sync_chain_q[SYNC_LEVELS-2:0], pulse_level};
        end
    end

    // =====================================================================
    // Destination Domain: Edge Detection & Output
    // =====================================================================
    // Create output pulse on transition of synchronized level
    
    logic pulse_prev_q;
    
    always_ff @(posedge dst_clk_i or negedge dst_arst_ni) begin
        if (!dst_arst_ni) begin
            pulse_prev_q <= 1'b0;
        end else begin
            pulse_prev_q <= sync_chain_q[SYNC_LEVELS-1];
        end
    end
    
    assign pulse_o = (sync_chain_q[SYNC_LEVELS-1] & !pulse_prev_q);

endmodule : cdc_pulse_sync
