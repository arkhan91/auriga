// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
// *****************************************************************************
// Module: cdc_data_stable
// Description:
//     Synchronizes multi-bit data across clock domains by stabilizing the data
//     for multiple destination clock cycles before allowing capture. Prevents
//     timing violations when data setup/hold cannot be guaranteed at the clock
//     boundary.
//
// Parameters:
//     DATA_WIDTH   - Width of data bus (default: 8)
//     STABLE_CYCS  - Number of destination cycles to stabilize (default: 2)
//     SYNC_LEVELS  - Number of synchronization stages (default: 2)
//
// Ports:
//     Source Domain:
//         src_clk_i    - Source clock
//         data_valid_i - Data valid pulse in source domain
//         data_i       - Data to transfer
//
//     Destination Domain:
//         dst_clk_i    - Destination clock
//         dst_arst_ni  - Destination reset (active low)
//         data_valid_o - Data valid in destination domain
//         data_o       - Stabilized data output
//
// Design Pattern: Data Stabilization Window
// Ensures data remains stable for sufficient DST domain cycles after synchronization.
//
// Use Cases:
//     - Clock domain crossing with weak setup/hold timing
//     - Configuration data transfer requiring stability guarantee
//     - Asynchronous input sampling with validation
// *****************************************************************************

module cdc_data_stable #(
    parameter int unsigned DATA_WIDTH = 8,
    parameter int unsigned STABLE_CYCS = 2,  // Number of dst cycles to stabilize
    parameter int unsigned SYNC_LEVELS = 2
)(
    // Source domain
    input  logic                    src_clk_i,
    input  logic                    data_valid_i,
    input  logic [DATA_WIDTH-1:0]   data_i,
    
    // Destination domain
    input  logic                    dst_clk_i,
    input  logic                    dst_arst_ni,
    
    // Outputs in destination domain
    output logic                    data_valid_o,
    output logic [DATA_WIDTH-1:0]   data_o
);

    // =====================================================================
    // Source Domain: Capture Data
    // =====================================================================
    // Hold data value and create persistent valid level signal
    
    logic [DATA_WIDTH-1:0] data_captured_q;
    logic data_valid_level_q;
    
    always_ff @(posedge src_clk_i) begin
        if (data_valid_i) begin
            data_captured_q <= data_i;
            data_valid_level_q <= 1'b1;
        end
    end

    // =====================================================================
    // CDC Synchronization: Valid Flag Crossing
    // =====================================================================
    // Synchronize valid flag to destination domain
    
    logic [SYNC_LEVELS-1:0] valid_sync_q;
    
    always_ff @(posedge dst_clk_i or negedge dst_arst_ni) begin
        if (!dst_arst_ni) begin
            valid_sync_q <= '0;
        end else begin
            valid_sync_q <= {valid_sync_q[SYNC_LEVELS-2:0], data_valid_level_q};
        end
    end

    // =====================================================================
    // Destination Domain: Stabilization Counter & Data Output
    // =====================================================================
    // Count consecutive cycles with valid_sync asserted, output when stable
    
    typedef logic [$clog2(STABLE_CYCS)+1:0] stable_count_t;
    logic [DATA_WIDTH-1:0] data_stable_q;
    stable_count_t stab_count_q;
    localparam stable_count_t STABLE_CYCS_VALUE = stable_count_t'(STABLE_CYCS);
    
    always_ff @(posedge dst_clk_i or negedge dst_arst_ni) begin
        if (!dst_arst_ni) begin
            stab_count_q <= '0;
            data_stable_q <= '0;
        end else if (valid_sync_q[SYNC_LEVELS-1] && (stab_count_q < STABLE_CYCS_VALUE)) begin
            stab_count_q <= stab_count_q + 1'b1;
            data_stable_q <= data_captured_q;
        end else begin
            stab_count_q <= '0;
        end
    end
    
    // Pulse output when stabilization counter reaches target
    assign data_valid_o = (stab_count_q == STABLE_CYCS_VALUE);
    assign data_o = data_stable_q;

endmodule : cdc_data_stable
