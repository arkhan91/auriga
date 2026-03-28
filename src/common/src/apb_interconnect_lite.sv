// LICENSE
// *****************************************************************************
// Module: apb_interconnect_lite
// Description:
//     Lightweight APB-compatible interconnect wrapper over the base bus_interconnect.
//     Provides APB3-subset signal naming for compatibility with APB slave/master IPs.
//     Simplifies integration of standard APB peripherals into the interconnect.
//
// Parameters:
//     NUM_MASTERS - Number of bus masters (default: 2)
//     NUM_SLAVES  - Number of bus slaves (default: 4)
//     ADDR_WIDTH  - Address bus width, typical APB: 12-32 bits (default: 12)
//     DATA_WIDTH  - Data bus width, typical APB: 32 bits (default: 32)
//
// APB Signal Mapping:
//     pclk_i      - APB clock
//     presetn_i   - APB reset (active low)
//     paddr       - Address (12-32 bits typical)
//     pwdata      - Write data (32 bits typical)
//     pwrite      - Write enable (1=write, 0=read)
//     pvalid      - Transaction valid
//     pready      - Slave ready
//     prdata      - Read data
//     psel        - Slave select (one-hot per slave)
//
// Master Interface (pXXX_m):
//     Input: paddr_m, pwdata_m, pwrite_m, pvalid_m
//     Output: pready_m, prdata_m
//
// Slave Interface (pXXX_s):
//     Output: paddr_s, pwdata_s, pwrite_s, pvalid_s, psel_s
//     Input: pready_s, prdata_s
//
// Design Pattern: APB Interconnect Wrapper
// Uses underlying bus_interconnect with APB-compatible signal names.
//
// Use Cases:
//     - APB bridge integration
//     - SOC interconnect for APB slaves
//     - Multi-master APB interconnects
//     - Peripheral integration with standard APB IPs
//
// Notes:
//     - Assumes synchronous APB operation (all clocks same domain)
//     - Response valid assumed always high (typical APB behavior)
//     - CDC not supported (use CDC modules for cross-domain APB)
// *****************************************************************************

module apb_interconnect_lite #(
    parameter int unsigned NUM_MASTERS = 2,
    parameter int unsigned NUM_SLAVES = 4,
    parameter int unsigned ADDR_WIDTH = 12,   // APB typical
    parameter int unsigned DATA_WIDTH = 32    // APB typical
)(
    // Clock and reset
    input  logic                     pclk_i,
    input  logic                     presetn_i,
    
    // =====================================================================
    // Master-side APB interface (multiple masters)
    // =====================================================================
    input  logic [NUM_MASTERS-1:0] [ADDR_WIDTH-1:0]  paddr_m,
    input  logic [NUM_MASTERS-1:0] [DATA_WIDTH-1:0]  pwdata_m,
    input  logic [NUM_MASTERS-1:0]                   pwrite_m,
    input  logic [NUM_MASTERS-1:0]                   pvalid_m,
    output logic [NUM_MASTERS-1:0]                   pready_m,
    output logic [NUM_MASTERS-1:0] [DATA_WIDTH-1:0]  prdata_m,
    
    // =====================================================================
    // Slave-side APB interface (multiple slaves)
    // =====================================================================
    output logic [NUM_SLAVES-1:0] [ADDR_WIDTH-1:0]   paddr_s,
    output logic [NUM_SLAVES-1:0] [DATA_WIDTH-1:0]   pwdata_s,
    output logic [NUM_SLAVES-1:0]                    pwrite_s,
    output logic [NUM_SLAVES-1:0]                    pvalid_s,
    output logic [NUM_SLAVES-1:0]                    psel_s,
    input  logic [NUM_SLAVES-1:0]                    pready_s,
    input  logic [NUM_SLAVES-1:0] [DATA_WIDTH-1:0]   prdata_s
);

    // =====================================================================
    // Instantiate base interconnect with APB signal routing
    // =====================================================================
    
    bus_interconnect #(
        .NUM_MASTERS(NUM_MASTERS),
        .NUM_SLAVES(NUM_SLAVES),
        .ADDR_WIDTH(ADDR_WIDTH),
        .DATA_WIDTH(DATA_WIDTH),
        .ENABLE_ERR_RESP(1'b1)
    ) u_interconnect (
        .clk_i(pclk_i),
        .arst_ni(presetn_i),
        
        // Master request path
        .master_addr_i(paddr_m),
        .master_wdata_i(pwdata_m),
        .master_we_i(pwrite_m),
        .master_valid_i(pvalid_m),
        .master_ready_o(pready_m),
        
        // Master response path
        .master_rdata_o(prdata_m),
        .master_rvalid_o(),  // Not used in APB (implicit ready)
        
        // Slave request path
        .slave_addr_o(paddr_s),
        .slave_wdata_o(pwdata_s),
        .slave_we_o(pwrite_s),
        .slave_valid_o(pvalid_s),
        .slave_cs_o(psel_s),
        .slave_ready_i(pready_s),
        
        // Slave response path
        .slave_rdata_i(prdata_s),
        .slave_rvalid_i({NUM_SLAVES{1'b1}})  // APB slaves always ready with data
    );

endmodule : apb_interconnect_lite
