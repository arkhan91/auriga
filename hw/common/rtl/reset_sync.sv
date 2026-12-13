// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
// *****************************************************************************
// Module: reset_sync
// Description:
//     Asynchronous reset domain crossing synchronizer. Safely distributes reset
//     signals across multiple independent clock domains while preventing 
//     reset-removal metastability. Implements a master reset with synchronized
//     clock-domain-specific reset outputs.
//
//     This module follows the IEEE 1364 CDC (Clock Domain Crossing) guidelines
//     for reset synchronization and is essential in multi-clock SOCs to ensure
//     all synchronous logic is properly initialized before operation.
//
// Parameters:
//     NUM_DOMAINS (int) - Number of reset output domains (default: 2)
//     LEVELS (int)      - Number of synchronization flip-flop stages (default: 3)
//                         Increasing LEVELS improves metastability immunity.
//
// Ports:
//     arst_ni           [INPUT]  - Master asynchronous reset (active low)
//     clk_i[NUM_DOMAINS][INPUT]  - Clock signal for each domain
//     arst_no[NUM_DOMAINS][OUTPUT] - Synchronized async reset per domain (active low)
//
// Functionality:
//     - Master reset (arst_ni) is immediately propagated to all domains (asynchronous)
//     - When master reset is released, each domain's reset release is synchronized
//       to its local clock to prevent metastability
//     - Each domain has independent reset release timing (based on its clock)
//     - Ensures all flip-flops in a domain are reset before clock domain operation begins
//
// Reset Behavior:
//     1. When arst_ni goes LOW:  Immediate reset assertion in all domains
//     2. When arst_ni goes HIGH: Synchronized reset release per domain
//        - Domain 0 reset release synchronized to clk_i[0]
//        - Domain 1 reset release synchronized to clk_i[1]
//        - And so on for each domain
//
// CDC Compliance:
//     - Addresses reset-removal metastability through:
//       * Cascaded flip-flops (LEVELS stages) in each domain
//       * Asynchronous assertion to prevent removal metastability
//       * Synchronized release to prevent setup violations
//     - LEVELS=3 recommended for high-reliability applications
//
// Use Cases: 
//     - Multi-clock SOC reset distribution
//     - Reset coordination between clock domains
//     - FPGA/ASIC multi-rail reset networks
//     - Power domain reset management
//
// Design Notes:
//     - All synchronizers can assert independently (no race condition on assertion)
//     - Synthesis may duplicate this module if used at multiple locations
//     - Tie unused reset outputs high if fewer domains needed
//
// *****************************************************************************

module reset_sync #(
    parameter int unsigned NUM_DOMAINS = 2,
    parameter int unsigned LEVELS = 3
)(
    // Master asynchronous reset (active low)
    input  logic                    arst_ni,
    
    // Clock inputs for each domain
    input  logic [NUM_DOMAINS-1:0]  clk_i,
    
    // Synchronized reset outputs (active low) - one per domain
    output logic [NUM_DOMAINS-1:0]  arst_no
);

    // =========================================================================
    // Generate synchronized reset for each clock domain
    // =========================================================================
    
    generate
        for (genvar domain = 0; domain < NUM_DOMAINS; domain = domain + 1) begin : gen_reset_sync
            
            // Cascade of flip-flops for reset synchronization
            logic [LEVELS-1:0] sync_chain_q;
            logic              sync_chain_d;
            
            // ===================================================================
            // Combinatorial Logic: Input to synchronization chain
            // ===================================================================
            // - If master reset is asserted (LOW), all flip-flops in the chain
            //   are asynchronously reset to 0
            // - If master reset is released (HIGH), data propagates through chain
            // ===================================================================
            
            always_comb begin
                // When arst_ni is HIGH (normal operation), synchronize the 1
                // When arst_ni is LOW (reset asserted), force 0
                sync_chain_d = arst_ni;
            end
            
            // ===================================================================
            // Sequential Logic: Synchronizer flip-flop cascade
            // ===================================================================
            // Each stage is reset asynchronously to LOW (0)
            // Data propagates synchronously through LEVELS stages
            // ===================================================================
            
            always_ff @(posedge clk_i[domain] or negedge arst_ni) begin
                if (!arst_ni) begin
                    // Asynchronous reset: Immediately force all stages to 0
                    sync_chain_q <= {LEVELS{1'b0}};
                end else begin
                    // Synchronous propagation: Shift data through chain
                    sync_chain_q <= {sync_chain_q[LEVELS-2:0], sync_chain_d};
                end
            end
            
            // ===================================================================
            // Output Assignment
            // ===================================================================
            // Final stage output (MSB of sync_chain_q) drives the synchronized reset
            // Takes LEVELS clock cycles to propagate 1 from arst_ni to arst_no
            // ===================================================================
            
            assign arst_no[domain] = sync_chain_q[LEVELS-1];
            
        end
    endgenerate
    
    // =========================================================================
    // Additional Notes:
    // =========================================================================
    // This module is highly critical in CDC design. Every asynchronous reset
    // crossing between clock domains MUST use synchronization. The overhead is
    // minimal (3-5 flip-flops per domain) but the metastability risk is severe.
    //
    // Common configuration:
    //   - LEVELS = 2: Minimal, good for simulation
    //   - LEVELS = 3: Standard, recommended for most designs
    //   - LEVELS = 4: Ultra-safe, for high-reliability applications
    //
    // Timing Impact:
    //   - Reset-release latency: LEVELS * Clock_Period per domain
    //   - Example: LEVELS=3, 100 MHz clock => ~30 ns synchronization delay
    // =========================================================================

endmodule
