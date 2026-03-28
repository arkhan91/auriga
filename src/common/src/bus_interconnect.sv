// LICENSE
// *****************************************************************************
// Module: bus_interconnect
// Description:
//     Simple bus interconnect helper for System-on-Chip (SOC) design. Provides
//     basic master-to-slave routing, multiplexed responses, and flow-control
//     arbitration. Suitable for APB/AHB-lite interconnects and simplified bus fabrics.
//
//     Features:
//     - Multi-master, multi-slave support
//     - Address-based slave selection and routing
//     - Read/write steering with response multiplexing
//     - Ready/valid flow control signals
//     - Error response generation for unmapped addresses
//
// Parameters:
//     NUM_MASTERS (int)     - Number of bus masters (default: 2)
//     NUM_SLAVES (int)      - Number of bus slaves (default: 4)
//     ADDR_WIDTH (int)      - Address bus width (default: 32)
//     DATA_WIDTH (int)      - Data bus width (default: 8)
//     ENABLE_ERR_RESP (bit) - Generate error response for unmapped addresses
//
// Master-Side Signals (per master m):
//     master_addr_i[m]       - Address from master
//     master_data_i[m]       - Write data from master
//     master_we_i[m]         - Write enable from master
//     master_valid_i[m]      - Valid transaction from master
//     master_ready_o[m]      - Ready indicator to master
//     master_rdata_o[m]      - Read data response to master
//     master_rvalid_o[m]     - Response valid to master
//
// Slave-Side Signals (per slave s):
//     slave_addr_o[s]        - Address to slave
//     slave_data_o[s]        - Write data to slave
//     slave_we_o[s]          - Write enable to slave
//     slave_valid_o[s]       - Valid transaction to slave
//     slave_ready_i[s]       - Ready from slave
//     slave_rdata_i[s]       - Read data from slave
//     slave_rvalid_i[s]      - Response valid from slave
//
// Functionality:
//     1. Arbitrate between multiple masters (round-robin priority)
//     2. Decode address and route to appropriate slave
//     3. Multiplex read data from active slave back to master
//     4. Handle flow control (ready/valid handshaking)
//     5. Generate error responses for invalid addresses (if enabled)
//
// Architecture:
//     - Combinatorial address decoding
//     - Multiplexed response path with slave selection
//     - CDC-safe if slaves in different clock domains (requires sync modules)
//
// Use Cases:
//     - Simple APB interconnect
//     - Peripheral bus in embedded systems
//     - Configuration bus for SOC components
//     - Local interconnects within a clock domain
//
// Limitations:
//     - Single outstanding transaction per master at a time
//     - Address decoding latency: combinatorial (~1 gate delay)
//     - Suitable for low-performance interconnects
//     - For high-performance: use AXI-based interconnects
//
// *****************************************************************************

module bus_interconnect #(
    parameter int unsigned NUM_MASTERS = 2,
    parameter int unsigned NUM_SLAVES = 4,
    parameter int unsigned ADDR_WIDTH = 32,
    parameter int unsigned DATA_WIDTH = 8,
    parameter bit ENABLE_ERR_RESP = 1'b1
)(
    // Global signals
    input  logic                    clk_i,
    input  logic                    arst_ni,
    
    // =========================================================================
    // Master-side interface (request path)
    // =========================================================================
    // Each master provides address, write data, control signals
    
    input  logic [NUM_MASTERS-1:0] [ADDR_WIDTH-1:0]   master_addr_i,
    input  logic [NUM_MASTERS-1:0] [DATA_WIDTH-1:0]   master_wdata_i,
    input  logic [NUM_MASTERS-1:0]                    master_we_i,
    input  logic [NUM_MASTERS-1:0]                    master_valid_i,
    output logic [NUM_MASTERS-1:0]                    master_ready_o,
    
    // =========================================================================
    // Master-side interface (response path)
    // =========================================================================
    // Responses from selected slave are multiplexed back to active master
    
    output logic [NUM_MASTERS-1:0] [DATA_WIDTH-1:0]   master_rdata_o,
    output logic [NUM_MASTERS-1:0]                    master_rvalid_o,
    
    // =========================================================================
    // Slave-side interface (request path - broadcast to all)
    // =========================================================================
    // Selected master's transaction is broadcast to all slaves
    // Each slave uses chip-select to determine if it should respond
    
    output logic [NUM_SLAVES-1:0] [ADDR_WIDTH-1:0]    slave_addr_o,
    output logic [NUM_SLAVES-1:0] [DATA_WIDTH-1:0]    slave_wdata_o,
    output logic [NUM_SLAVES-1:0]                     slave_we_o,
    output logic [NUM_SLAVES-1:0]                     slave_valid_o,
    output logic [NUM_SLAVES-1:0]                     slave_cs_o,    // Chip select
    input  logic [NUM_SLAVES-1:0]                     slave_ready_i,
    
    // =========================================================================
    // Slave-side interface (response path)
    // =========================================================================
    // Multiple slaves may provide responses; interconnect multiplexes them
    
    input  logic [NUM_SLAVES-1:0] [DATA_WIDTH-1:0]    slave_rdata_i,
    input  logic [NUM_SLAVES-1:0]                     slave_rvalid_i
);

    // =========================================================================
    // Master Arbitration (Round-Robin)
    // =========================================================================
    // Select one master at a time to access the bus
    
    logic [NUM_MASTERS-1:0] master_grant;
    logic master_grant_valid;
    logic [$clog2(NUM_MASTERS)-1:0] granted_master;
    
    priority_arbiter #(
        .NUM_PORTS(NUM_MASTERS),
        .ARB_MODE("RR")
    ) u_master_arbiter (
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .req_i(master_valid_i),
        .grant_o(master_grant),
        .grant_valid_o(master_grant_valid)
    );
    
    // Encode master grant to slave select
    always_comb begin
        granted_master = '0;
        for (int m = NUM_MASTERS-1; m >= 0; m--) begin
            if (master_grant[m]) begin
                granted_master = m;
            end
        end
    end
    
    // =========================================================================
    // Address Decoding & Slave Selection
    // =========================================================================
    
    logic [NUM_SLAVES-1:0] slave_cs_match;
    logic slave_cs_valid;
    logic [$clog2(NUM_SLAVES)-1:0] selected_slave;
    logic [ADDR_WIDTH-1:0] slave_addr_offset;
    
    address_decoder #(
        .NUM_SLAVES(NUM_SLAVES),
        .ADDR_WIDTH(ADDR_WIDTH)
    ) u_addr_decoder (
        .addr_i(master_addr_i[granted_master]),
        .cs_o(slave_cs_match),
        .cs_valid_o(slave_cs_valid),
        .cs_error_o(),
        .selected_slave_o(selected_slave),
        .addr_offset_o(slave_addr_offset)
    );
    
    // =========================================================================
    // Master-Side Control Signals
    // =========================================================================
    // Route granted master's request to selected slave
    
    always_comb begin
        // Ready when master is granted and slave is ready
        for (int m = 0; m < NUM_MASTERS; m++) begin
            master_ready_o[m] = master_grant[m] ? 
                                 (slave_cs_valid ? slave_ready_i[selected_slave] : 1'b0) :
                                 1'b0;
        end
    end
    
    // =========================================================================
    // Slave-Side Control Signals
    // =========================================================================
    // Broadcast granted master's transaction to all slaves
    
    always_comb begin
        for (int s = 0; s < NUM_SLAVES; s++) begin
            // Route address and data to all slaves (they decode for themselves)
            slave_addr_o[s]   = master_addr_i[granted_master];
            slave_wdata_o[s]  = master_wdata_i[granted_master];
            slave_we_o[s]     = master_we_i[granted_master];
            
            // Valid only to selected slave
            slave_valid_o[s]  = (master_grant_valid && (s == selected_slave)) ? 1'b1 : 1'b0;
            slave_cs_o[s]     = slave_cs_match[s];  // Chip select per slave
        end
    end
    
    // =========================================================================
    // Response Multiplexing (Slave -> Master)
    // =========================================================================
    // Select read data and response valid from active slave
    
    logic [DATA_WIDTH-1:0] slave_rdata_selected;
    logic slave_rvalid_selected;
    
    always_comb begin
        slave_rdata_selected = '0;
        slave_rvalid_selected = 1'b0;
        
        // Mux read data from selected slave
        if (slave_cs_valid) begin
            slave_rdata_selected = slave_rdata_i[selected_slave];
            slave_rvalid_selected = slave_rvalid_i[selected_slave];
        end else if (ENABLE_ERR_RESP) begin
            // Error response for unmapped address
            slave_rdata_selected = {DATA_WIDTH{1'b1}};  // All 1s (error pattern)
            slave_rvalid_selected = master_grant_valid;  // Valid when master active
        end
    end
    
    // Route response back to active master
    always_comb begin
        for (int m = 0; m < NUM_MASTERS; m++) begin
            master_rdata_o[m]  = (master_grant[m] && slave_rvalid_selected) ? slave_rdata_selected : '0;
            master_rvalid_o[m] = (master_grant[m] && slave_rvalid_selected) ? 1'b1 : 1'b0;
        end
    end

endmodule

// ===========================================================================
// Wrapper: apb_interconnect_lite - Lightweight APB-Compatible Interconnect
// ===========================================================================
// Description: Simplified APB interconnect for APB3 subset compatibility
// ===========================================================================

module apb_interconnect_lite #(
    parameter int unsigned NUM_MASTERS = 2,
    parameter int unsigned NUM_SLAVES = 4,
    parameter int unsigned ADDR_WIDTH = 12,   // APB typical
    parameter int unsigned DATA_WIDTH = 32    // APB typical
)(
    // Clock and reset
    input  logic                     pclk_i,
    input  logic                     presetn_i,
    
    // Master connections (m mode assumed)
    input  logic [NUM_MASTERS-1:0] [ADDR_WIDTH-1:0]  paddr_m,
    input  logic [NUM_MASTERS-1:0] [DATA_WIDTH-1:0]  pwdata_m,
    input  logic [NUM_MASTERS-1:0]                   pwrite_m,
    input  logic [NUM_MASTERS-1:0]                   pvalid_m,
    output logic [NUM_MASTERS-1:0]                   pready_m,
    output logic [NUM_MASTERS-1:0] [DATA_WIDTH-1:0]  prdata_m,
    
    // Slave connections (s mode)
    output logic [NUM_SLAVES-1:0] [ADDR_WIDTH-1:0]   paddr_s,
    output logic [NUM_SLAVES-1:0] [DATA_WIDTH-1:0]   pwdata_s,
    output logic [NUM_SLAVES-1:0]                    pwrite_s,
    output logic [NUM_SLAVES-1:0]                    pvalid_s,
    output logic [NUM_SLAVES-1:0]                    psel_s,
    input  logic [NUM_SLAVES-1:0]                    pready_s,
    input  logic [NUM_SLAVES-1:0] [DATA_WIDTH-1:0]   prdata_s
);

    bus_interconnect #(
        .NUM_MASTERS(NUM_MASTERS),
        .NUM_SLAVES(NUM_SLAVES),
        .ADDR_WIDTH(ADDR_WIDTH),
        .DATA_WIDTH(DATA_WIDTH),
        .ENABLE_ERR_RESP(1'b1)
    ) u_interconnect (
        .clk_i(pclk_i),
        .arst_ni(presetn_i),
        .master_addr_i(paddr_m),
        .master_wdata_i(pwdata_m),
        .master_we_i(pwrite_m),
        .master_valid_i(pvalid_m),
        .master_ready_o(pready_m),
        .master_rdata_o(prdata_m),
        .master_rvalid_o(),  // Not used in APB
        .slave_addr_o(paddr_s),
        .slave_wdata_o(pwdata_s),
        .slave_we_o(pwrite_s),
        .slave_valid_o(pvalid_s),
        .slave_cs_o(psel_s),
        .slave_ready_i(pready_s),
        .slave_rdata_i(prdata_s),
        .slave_rvalid_i({NUM_SLAVES{1'b1}})  // APB slaves always ready with data
    );

endmodule
