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
// Description: Routes single input to one of multiple outputs (one-hot selector)
// ===========================================================================

module demux #(
    parameter int unsigned DATA_WIDTH = 8,
    parameter int unsigned NUM_PORTS = 4
)(
    input  logic [DATA_WIDTH-1:0]                  data_i,     // Input data
    input  logic [$clog2(NUM_PORTS)-1:0]          sel_i,      // Select signal
    output logic [NUM_PORTS-1:0] [DATA_WIDTH-1:0] data_o,     // Output array
    output logic [NUM_PORTS-1:0]                  valid_o     // Valid per port
);

    always_comb begin
        data_o = '0;
        valid_o = '0;
        
        // Route data to selected output
        data_o[sel_i] = data_i;
        valid_o[sel_i] = 1'b1;
    end

endmodule
