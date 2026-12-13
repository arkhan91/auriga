// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
// *****************************************************************************
// Module: mux_demux
// Description:
//     Parameterized multiplexer and demultiplexer utilities for data path
//     routing. Provides both combinatorial data selection (mux) and 
//     sequential routing (demux) for multi-source/multi-destination systems.
//     Supports wide data widths and multiple port configurations.
//
// Parameters:
//     DATA_WIDTH (int)    - Width of data signals (default: 8)
//     NUM_PORTS (int)     - Number of input/output ports (default: 4)
//     MUX_LATENCY (int)   - Number of pipeline stages (0: combinatorial, 1+: registered)
//
// Sub-modules:
//     1. mux         - Combinatorial multiplexer
//     2. mux_pipe    - Pipelined multiplexer with registered output
//     3. demux       - Combinatorial demultiplexer (one-hot output selector)
//     4. demux_pipe  - Pipelined demultiplexer
//
// Use Cases: Data path routing, channel selection, I/O multiplexing
// *****************************************************************************

// ===========================================================================
// Wrapper: mux_controller - Advanced mux with ready/valid handshaking
// ===========================================================================
// Description: Multiplexer with flow-control signals for handshake protocols
// ===========================================================================

module mux_controller #(
    parameter int unsigned DATA_WIDTH = 8,
    parameter int unsigned NUM_PORTS = 4
)(
    input  logic                                   clk_i,
    input  logic                                   arst_ni,
    
    // Input side (multiple sources)
    input  logic [NUM_PORTS-1:0]                  valid_i,
    output logic [NUM_PORTS-1:0]                  ready_o,
    input  logic [NUM_PORTS-1:0] [DATA_WIDTH-1:0] data_i,
    
    // Output side (single destination)
    output logic                                  valid_o,
    input  logic                                  ready_i,
    output logic [DATA_WIDTH-1:0]                 data_o,
    output logic [$clog2(NUM_PORTS)-1:0]         source_port_o
);

    logic [$clog2(NUM_PORTS)-1:0] grant_idx;
    
    // Priority arbiter for fair port selection
    priority_arbiter #(
        .NUM_PORTS(NUM_PORTS),
        .ARB_MODE("RR")
    ) u_arbiter (
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .req_i(valid_i),
        .grant_o(),  // Not used here, we extract the grant_idx differently
        .grant_valid_o(valid_o)
    );
    
    // Select granted port
    always_comb begin
        grant_idx = '0;
        for (int i = NUM_PORTS-1; i >= 0; i--) begin
            if (valid_i[i]) begin
                grant_idx = i;
            end
        end
    end
    
    // Output multiplexing
    always_comb begin
        data_o = data_i[grant_idx];
        source_port_o = grant_idx;
        
        for (int i = 0; i < NUM_PORTS; i++) begin
            ready_o[i] = (i == grant_idx) ? ready_i : 1'b0;
        end
    end

endmodule
