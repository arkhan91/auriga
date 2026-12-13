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

// Description: Registered demultiplexer with configurable pipeline depth
// ===========================================================================

module demux_pipe #(
    parameter int unsigned DATA_WIDTH = 8,
    parameter int unsigned NUM_PORTS = 4,
    parameter int unsigned LATENCY = 1
)(
    input  logic                                   clk_i,
    input  logic                                   arst_ni,
    input  logic [DATA_WIDTH-1:0]                  data_i,
    input  logic [$clog2(NUM_PORTS)-1:0]          sel_i,
    output logic [NUM_PORTS-1:0] [DATA_WIDTH-1:0] data_o,
    output logic [NUM_PORTS-1:0]                  valid_o
);

    generate
        if (LATENCY == 0) begin : gen_no_pipe
            // Combinatorial path
            demux #(
                .DATA_WIDTH(DATA_WIDTH),
                .NUM_PORTS(NUM_PORTS)
            ) u_demux (
                .data_i(data_i),
                .sel_i(sel_i),
                .data_o(data_o),
                .valid_o(valid_o)
            );
        end else begin : gen_pipe
            logic [NUM_PORTS-1:0] [DATA_WIDTH-1:0] demux_out;
            logic [NUM_PORTS-1:0] demux_valid;
            
            // Combinatorial demux
            demux #(
                .DATA_WIDTH(DATA_WIDTH),
                .NUM_PORTS(NUM_PORTS)
            ) u_demux (
                .data_i(data_i),
                .sel_i(sel_i),
                .data_o(demux_out),
                .valid_o(demux_valid)
            );
            
            // Pipeline registers
            logic [NUM_PORTS-1:0] [DATA_WIDTH-1:0] pipe_data_q [$clog2(LATENCY):0];
            logic [NUM_PORTS-1:0] pipe_valid_q [$clog2(LATENCY):0];
            
            always_ff @(posedge clk_i or negedge arst_ni) begin
                if (!arst_ni) begin
                    for (int i = 0; i <= LATENCY; i++) begin
                        pipe_data_q[i] <= '0;
                        pipe_valid_q[i] <= '0;
                    end
                end else begin
                    pipe_data_q[0] <= demux_out;
                    pipe_valid_q[0] <= demux_valid;
                    for (int i = 1; i <= LATENCY; i++) begin
                        pipe_data_q[i] <= pipe_data_q[i-1];
                        pipe_valid_q[i] <= pipe_valid_q[i-1];
                    end
                end
            end
            
            assign data_o = pipe_data_q[LATENCY];
            assign valid_o = pipe_valid_q[LATENCY];
        end
    endgenerate

endmodule
