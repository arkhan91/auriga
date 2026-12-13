// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
// *****************************************************************************
// Module: priority_arbiter
// Description:
//     Multi-port priority and round-robin arbiter for resource scheduling and
//     data path routing. Supports fixed-priority, round-robin, and weighted
//     round-robin arbitration schemes. Generates grant signals and valid indicators
//     for multi-input request handling in interconnects and crossbars.
//
// Parameters:
//     NUM_PORTS (int)      - Number of input ports (default: 4)
//     ARB_MODE (string)    - Arbitration mode:
//                            "FIXED" - Fixed priority (port 0 highest)
//                            "RR"    - Round-robin (pointer-based)
//                            "WRR"   - Weighted round-robin
//     PORT_WIDTH (int)     - Data width per port (default: 8)
//
// Ports (Control):
//     clk_i              [INPUT]  - System clock
//     arst_ni            [INPUT]  - Asynchronous active-low reset
//
// Ports (Request/Grant):
//     req_i[NUM_PORTS]   [INPUT]  - Request signals from each port
//     grant_o[NUM_PORTS] [OUTPUT] - Grant signals (one-hot encoded)
//     grant_valid_o      [OUTPUT] - Valid grant issued (any port granted)
//     priority_p_i       [INPUT]  - Priority vector for weighted RR (optional)
//
// Functionality (Fixed Priority):
//     - Port 0 has highest priority, Port N-1 has lowest
//     - Scans req_i[] in order and grants highest-priority requester
//     - Simple encoder-based implementation
//
// Functionality (Round-Robin):
//     - Maintains round-robin pointer that advances each cycle
//     - Grants next waiting port after previously granted port
//     - Ensures fairness across all active ports
//     - Pointer wraps at NUM_PORTS
//
// Functionality (Weighted Round-Robin):
//     - Combines priority levels (priority_p_i) with round-robin rotation
//     - Higher priority port gets more allocation within rotation window
//     - Useful for QoS-aware scheduling
//
// Implementation Notes:
//     - Grant signals are one-hot encoded (only one grant per cycle)
//     - Grant_valid_o goes low when no requests are active
//     - All logic is combinatorial (req->grant delay < 1 clock period)
//     - Scaling: Suitable for 2-32 ports; beyond requires pipelining
//
// Use Cases: Bus arbiters, interconnect masters, port scheduling, resource managers
// *****************************************************************************

module priority_arbiter #(
    parameter int unsigned NUM_PORTS = 4,
    parameter string ARB_MODE = "FIXED",  // "FIXED", "RR", "WRR"
    parameter int unsigned PORT_WIDTH = 8
)(
    // Control signals
    input  logic                          clk_i,
    input  logic                          arst_ni,
    
    // Request and grant signals
    input  logic [NUM_PORTS-1:0]          req_i,
    output logic [NUM_PORTS-1:0]          grant_o,
    output logic                          grant_valid_o,
    
    // Optional: Priority weights for WRR mode
    input  logic [$clog2(NUM_PORTS+1)-1:0] priority_p_i  [NUM_PORTS-1:0]
);

    // Internal signals for different arbitration modes
    logic [$clog2(NUM_PORTS)-1:0] rr_ptr_d, rr_ptr_q;
    logic [NUM_PORTS-1:0] arbiter_grant;
    
    // =========================================================================
    // Fixed Priority Arbiter (Combinatorial Encoder)
    // =========================================================================
    generate
        if (ARB_MODE == "FIXED") begin : gen_fixed_priority
            
            always_comb begin
                arbiter_grant = '0;
                grant_valid_o = 1'b0;
                
                // Port 0 has highest priority.
                for (int i = 0; i < NUM_PORTS; i++) begin
                    if (req_i[i] && !grant_valid_o) begin
                        arbiter_grant[i] = 1'b1;
                        grant_valid_o = 1'b1;
                    end
                end
            end
        end
    endgenerate
    
    // =========================================================================
    // Round-Robin Arbiter
    // =========================================================================
    generate
        if (ARB_MODE == "RR") begin : gen_round_robin
            
            logic [NUM_PORTS-1:0] rotated_req;
            logic [NUM_PORTS-1:0] rotated_grant;
            
            // Rotate request vector based on RR pointer
            always_comb begin
                for (int i = 0; i < NUM_PORTS; i++) begin
                    rotated_req[i] = req_i[(i + rr_ptr_q) % NUM_PORTS];
                end
                
                // Find first '1' in rotated request
                rotated_grant = '0;
                grant_valid_o = 1'b0;
                for (int i = 0; i < NUM_PORTS; i++) begin
                    if (rotated_req[i] && !grant_valid_o) begin
                        rotated_grant[i] = 1'b1;
                        grant_valid_o = 1'b1;
                    end
                end
                
                // Rotate grant back to original indexing
                for (int i = 0; i < NUM_PORTS; i++) begin
                    arbiter_grant[(i + rr_ptr_q) % NUM_PORTS] = rotated_grant[i];
                end
            end
            
            // Update RR pointer on each grant
            always_comb begin
                if (grant_valid_o) begin
                    for (int i = 0; i < NUM_PORTS; i++) begin
                        if (arbiter_grant[i]) begin
                            rr_ptr_d = (i + 1) % NUM_PORTS;
                        end
                    end
                end else begin
                    rr_ptr_d = rr_ptr_q;
                end
            end
            
            // Sequential update of pointer
            always_ff @(posedge clk_i or negedge arst_ni) begin
                if (!arst_ni) begin
                    rr_ptr_q <= '0;
                end else begin
                    rr_ptr_q <= rr_ptr_d;
                end
            end
        end
    endgenerate
    
    // =========================================================================
    // Weighted Round-Robin Arbiter
    // =========================================================================
    generate
        if (ARB_MODE == "WRR") begin : gen_weighted_rr
            
            logic [$clog2(NUM_PORTS+1)-1:0] credit_cnt_d, credit_cnt_q;
            logic [$clog2(NUM_PORTS)-1:0] rr_ptr_wrr;
            
            always_comb begin
                arbiter_grant = '0;
                grant_valid_o = 1'b0;
                rr_ptr_wrr = rr_ptr_q;
                
                // Check if current port has credits and active request
                if (req_i[rr_ptr_q] && (credit_cnt_q > 0)) begin
                    arbiter_grant[rr_ptr_q] = 1'b1;
                    grant_valid_o = 1'b1;
                end else begin
                    // Find next port with credits and active request
                    for (int i = 1; i < NUM_PORTS; i++) begin
                        automatic int idx = (rr_ptr_q + i) % NUM_PORTS;
                        if (req_i[idx] && (priority_p_i[idx] > 0) && !grant_valid_o) begin
                            arbiter_grant[idx] = 1'b1;
                            grant_valid_o = 1'b1;
                            rr_ptr_wrr = idx;
                        end
                    end
                end
            end
            
            // Credit management
            always_comb begin
                if (grant_valid_o) begin
                    credit_cnt_d = (credit_cnt_q > 0) ? (credit_cnt_q - 1) : priority_p_i[rr_ptr_wrr];
                    if (credit_cnt_d == 0) begin
                        rr_ptr_d = (rr_ptr_wrr + 1) % NUM_PORTS;
                    end else begin
                        rr_ptr_d = rr_ptr_wrr;
                    end
                end else begin
                    credit_cnt_d = credit_cnt_q;
                    rr_ptr_d = rr_ptr_q;
                end
            end
            
            always_ff @(posedge clk_i or negedge arst_ni) begin
                if (!arst_ni) begin
                    rr_ptr_q <= '0;
                    credit_cnt_q <= '0;
                end else begin
                    rr_ptr_q <= rr_ptr_d;
                    credit_cnt_q <= credit_cnt_d;
                end
            end
        end
    endgenerate
    
    // =========================================================================
    // Output assignment
    // =========================================================================
    assign grant_o = arbiter_grant;

endmodule
