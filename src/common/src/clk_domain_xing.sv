// LICENSE
// *****************************************************************************
// Module: clk_domain_xing
// Description:
//     Collection of clock domain crossing (CDC) helper functions and utilities.
//     Provides reusable patterns and parameterized architectures for safe data
//     transfer, pulse synchronization, and handshake protocols across 
//     asynchronous clock domains.
//
//     Implements IEEE 1364 CDC design guidelines including:
//     - Dual-stage synchronizers for metastability protection
//     - Gray-coded pointer synchronization for FIFOs
//     - Pulse detection and stretching
//     - Data stabilization patterns
//
// Parameters:
//     DATA_WIDTH (int) - Width of synchronized data (default: 8)
//     SYNC_LEVELS (int) - Synchronization stages (default: 2)
//
// Sub-modules:
//     1. cdc_gray_ptr       - Gray-coded pointer synchronization
//     2. cdc_pulse_sync     - Single-cycle pulse across domains
//     3. cdc_handshake      - Full ready-valid handshake
//     4. cdc_data_stable    - Data with stability window
//
// Use Cases: FIFO pointer synchronization, interrupt handling, control signaling
// *****************************************************************************

// ===========================================================================
// Helper: Gray Code Encoder/Decoder (for pointer CDC)
// ===========================================================================
// Used for safe pointer synchronization in async FIFOs where only one bit
// changes per transition, minimizing metastability windows.
// ===========================================================================

function automatic logic [7:0] bin_to_gray (input logic [7:0] bin, 
                                            input int BITS_UNUSED = 8);
    logic [7:0] gray;
    gray = bin ^ (bin >> 1);
    return gray;
endfunction

function automatic logic [7:0] gray_to_bin (input logic [7:0] gray,
                                           input int BITS_UNUSED = 8);
    logic [7:0] bin;
    bin[7] = gray[7];
    for (int i = BITS-2; i >= 0; i--) begin
        bin[i] = bin[i+1] ^ gray[i];
    end
    return bin;
endfunction

// ===========================================================================
// Sub-module: cdc_gray_ptr - Gray-Coded Pointer Synchronizer
// ===========================================================================
// Description: Synchronizes write/read pointers between clock domains using
//              Gray coding. Essential for asynchronous FIFO implementations.
//              Only one bit toggles between consecutive Gray codes, reducing
//              metastability vulnerability window.
// ===========================================================================

module cdc_gray_ptr #(
    parameter int unsigned PTR_WIDTH = 4,
    parameter int unsigned SYNC_LEVELS = 2
)(
    // Write domain
    input  logic                    wclk_i,
    input  logic                    warst_ni,
    input  logic [PTR_WIDTH-1:0]    wptr_i,        // Write pointer (binary)
    
    // Read domain
    input  logic                    rclk_i,
    input  logic                    rarst_ni,
    
    // Synchronized pointers (Gray-coded)
    output logic [PTR_WIDTH-1:0]    wptr_gray_o,   // Write pointer in read domain
    output logic [PTR_WIDTH-1:0]    rptr_gray_o    // Read pointer in write domain
);

    // Gray-coded write pointer
    logic [PTR_WIDTH-1:0] wptr_gray;
    logic [PTR_WIDTH-1:0] wptr_gray_sync [SYNC_LEVELS-1:0];
    
    // Gray-coded read pointer
    logic [PTR_WIDTH-1:0] rptr_gray;
    logic [PTR_WIDTH-1:0] rptr_gray_sync [SYNC_LEVELS-1:0];
    
    // Convert binary pointers to Gray code
    assign wptr_gray = bin_to_gray(wptr_i);
    assign rptr_gray = gray_to_bin(rptr_gray_sync[SYNC_LEVELS-1]);
    
    // Write pointer synchronization chain (into read domain)
    always_ff @(posedge rclk_i or negedge rarst_ni) begin
        if (!rarst_ni) begin
            for (int i = 0; i < SYNC_LEVELS; i++) begin
                wptr_gray_sync[i] <= '0;
            end
        end else begin
            wptr_gray_sync[0] <= wptr_gray;
            for (int i = 1; i < SYNC_LEVELS; i++) begin
                wptr_gray_sync[i] <= wptr_gray_sync[i-1];
            end
        end
    end
    
    // Read pointer synchronization chain (into write domain)
    always_ff @(posedge wclk_i or negedge warst_ni) begin
        if (!warst_ni) begin
            for (int i = 0; i < SYNC_LEVELS; i++) begin
                rptr_gray_sync[i] <= '0;
            end
        end else begin
            rptr_gray_sync[0] <= rptr_gray;
            for (int i = 1; i < SYNC_LEVELS; i++) begin
                rptr_gray_sync[i] <= rptr_gray_sync[i-1];
            end
        end
    end
    
    assign wptr_gray_o = wptr_gray_sync[SYNC_LEVELS-1];
    assign rptr_gray_o = rptr_gray_sync[SYNC_LEVELS-1];

endmodule

// ===========================================================================
// Sub-module: cdc_pulse_sync - Pulse Synchronization
// ===========================================================================
// Description: Safely transfers single-cycle pulse signals across clock domains.
//              Detects pulse in source domain, synchronizes to destination domain,
//              and stretches to ensure visibility despite clock frequency differences.
// ===========================================================================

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

    // Pulse detection: Convert single-cycle pulse to level
    logic pulse_level;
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
    
    assign pulse_level = pulse_level_q;
    
    // Synchronize level to destination domain
    logic [SYNC_LEVELS-1:0] sync_chain_q;
    
    always_ff @(posedge dst_clk_i or negedge dst_arst_ni) begin
        if (!dst_arst_ni) begin
            sync_chain_q <= '0;
        end else begin
            sync_chain_q <= {sync_chain_q[SYNC_LEVELS-2:0], pulse_level};
        end
    end
    
    // Create output pulse on level transition
    logic pulse_prev;
    
    always_ff @(posedge dst_clk_i or negedge dst_arst_ni) begin
        if (!dst_arst_ni) begin
            pulse_prev <= 1'b0;
        end else begin
            pulse_prev <= sync_chain_q[SYNC_LEVELS-1];
        end
    end
    
    assign pulse_o = (sync_chain_q[SYNC_LEVELS-1] & !pulse_prev);

endmodule

// ===========================================================================
// Sub-module: cdc_handshake - Ready-Valid Handshake Across Domains
// ===========================================================================
// Description: Full request-acknowledge handshake protocol for multi-cycle
//              data transfer across clock domains with flow control.
// ===========================================================================

module cdc_handshake #(
    parameter int unsigned DATA_WIDTH = 8,
    parameter int unsigned SYNC_LEVELS = 2
)(
    // Source side (requestor)
    input  logic                    src_clk_i,
    input  logic                    src_arst_ni,
    input  logic                    req_i,
    output logic                    ack_o,
    input  logic [DATA_WIDTH-1:0]   data_i,
    
    // Destination side (responder)
    input  logic                    dst_clk_i,
    input  logic                    dst_arst_ni,
    output logic                    req_valid_o,
    input  logic                    resp_i,
    output logic [DATA_WIDTH-1:0]   data_o
);

    // Request and response synchronization
    logic [SYNC_LEVELS-1:0] req_sync_q, resp_sync_q;
    logic req_sync_out, resp_sync_out;
    
    // Request synchronizer (source -> destination)
    always_ff @(posedge dst_clk_i or negedge dst_arst_ni) begin
        if (!dst_arst_ni) begin
            req_sync_q <= '0;
        end else begin
            req_sync_q <= {req_sync_q[SYNC_LEVELS-2:0], req_i};
        end
    end
    assign req_sync_out = req_sync_q[SYNC_LEVELS-1];
    assign req_valid_o = req_sync_out;
    
    // Response synchronizer (destination -> source)
    always_ff @(posedge src_clk_i or negedge src_arst_ni) begin
        if (!src_arst_ni) begin
            resp_sync_q <= '0;
        end else begin
            resp_sync_q <= {resp_sync_q[SYNC_LEVELS-2:0], resp_i};
        end
    end
    assign resp_sync_out = resp_sync_q[SYNC_LEVELS-1];
    assign ack_o = resp_sync_out;
    
    // Data capture (stable during transaction)
    logic [DATA_WIDTH-1:0] data_stable_q;
    
    always_ff @(posedge dst_clk_i or negedge dst_arst_ni) begin
        if (!dst_arst_ni) begin
            data_stable_q <= '0;
        end else if (req_sync_out && !resp_sync_out) begin
            // Capture when request is valid and response not yet given
            data_stable_q <= data_i;
        end
    end
    
    assign data_o = data_stable_q;

endmodule

// ===========================================================================
// Sub-module: cdc_data_stable - Data with Stabilization Window
// ===========================================================================
// Description: Synchronizes multi-bit data across clock domains by stabilizing
//              the data for multiple destination clock cycles before allowing
//              capture. Prevents timing violations when data setup/hold cannot
//              be guaranteed at the clock boundary.
// ===========================================================================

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

    // Capture data in source domain
    logic [DATA_WIDTH-1:0] data_captured_q;
    logic data_valid_level;
    logic data_valid_level_q;
    
    always_ff @(posedge src_clk_i) begin
        if (data_valid_i) begin
            data_captured_q <= data_i;
        end
    end
    
    // Create persistent level signal
    always_ff @(posedge src_clk_i) begin
        if (data_valid_i) begin
            data_valid_level_q <= 1'b1;
        end
    end
    
    assign data_valid_level = data_valid_level_q;
    
    // Synchronize valid flag to destination domain
    logic [SYNC_LEVELS-1:0] valid_sync_q;
    
    always_ff @(posedge dst_clk_i or negedge dst_arst_ni) begin
        if (!dst_arst_ni) begin
            valid_sync_q <= '0;
        end else begin
            valid_sync_q <= {valid_sync_q[SYNC_LEVELS-2:0], data_valid_level};
        end
    end
    
    // Stabilize data output
    logic [DATA_WIDTH-1:0] data_stable_q;
    logic [$clog2(STABLE_CYCS):0] stab_count_q;
    
    always_ff @(posedge dst_clk_i or negedge dst_arst_ni) begin
        if (!dst_arst_ni) begin
            stab_count_q <= '0;
            data_stable_q <= '0;
        end else if (valid_sync_q[SYNC_LEVELS-1] && (stab_count_q < STABLE_CYCS)) begin
            stab_count_q <= stab_count_q + 1'b1;
            data_stable_q <= data_captured_q;
        end else begin
            stab_count_q <= '0;
        end
    end
    
    assign data_valid_o = (stab_count_q == STABLE_CYCS);
    assign data_o = data_stable_q;

endmodule
