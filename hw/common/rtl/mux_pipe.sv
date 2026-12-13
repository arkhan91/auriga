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
// Sub-module: mux (Combinatorial Multiplexer)
// ===========================================================================
// Description: Selects one input from multiple sources based on select signal
// ===========================================================================

module mux #(
    parameter int unsigned DATA_WIDTH = 8,
    parameter int unsigned NUM_PORTS = 4
)(
    input  logic [NUM_PORTS-1:0] [DATA_WIDTH-1:0] data_i,   // Multi-input data
    input  logic [$clog2(NUM_PORTS)-1:0]          sel_i,    // Select signal
    output logic [DATA_WIDTH-1:0]                  data_o    // Selected output
);

    always_comb begin
        data_o = data_i[sel_i];
    end

endmodule

// ===========================================================================
// Sub-module: mux_pipe (Pipelined Multiplexer)
// ===========================================================================
// Description: Registered multiplexer with configurable pipeline depth
// ===========================================================================

module mux_pipe #(
    parameter int unsigned DATA_WIDTH = 8,
    parameter int unsigned NUM_PORTS = 4,
    parameter int unsigned LATENCY = 1
)(
    input  logic                                   clk_i,
    input  logic                                   arst_ni,
    input  logic [$clog2(NUM_PORTS)-1:0]          sel_i,
    input  logic [NUM_PORTS-1:0] [DATA_WIDTH-1:0] data_i,
    output logic [DATA_WIDTH-1:0]                  data_o
);

    generate
        if (LATENCY == 0) begin : gen_no_pipe
            // Combinatorial path
            mux #(
                .DATA_WIDTH(DATA_WIDTH),
                .NUM_PORTS(NUM_PORTS)
            ) u_mux (
                .data_i(data_i),
                .sel_i(sel_i),
                .data_o(data_o)
            );
        end else begin : gen_pipe
            logic [DATA_WIDTH-1:0] mux_out;
            logic [DATA_WIDTH-1:0] pipe_q [LATENCY:0];
            
            // Combinatorial mux
            mux #(
                .DATA_WIDTH(DATA_WIDTH),
                .NUM_PORTS(NUM_PORTS)
            ) u_mux (
                .data_i(data_i),
                .sel_i(sel_i),
                .data_o(mux_out)
            );
            
            // Pipeline registers
            always_ff @(posedge clk_i or negedge arst_ni) begin
                if (!arst_ni) begin
                    for (int i = 0; i <= LATENCY; i++) begin
                        pipe_q[i] <= '0;
                    end
                end else begin
                    pipe_q[0] <= mux_out;
                    for (int i = 1; i <= LATENCY; i++) begin
                        pipe_q[i] <= pipe_q[i-1];
                    end
                end
            end
            
            assign data_o = pipe_q[LATENCY];
        end
    endgenerate

endmodule

// ===========================================================================
// Sub-module: demux (Combinatorial Demultiplexer)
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

// ===========================================================================
// Sub-module: demux_pipe (Pipelined Demultiplexer)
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
            logic [NUM_PORTS-1:0] [DATA_WIDTH-1:0] pipe_data_q [LATENCY:0];
            logic [NUM_PORTS-1:0] pipe_valid_q [LATENCY:0];
            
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
