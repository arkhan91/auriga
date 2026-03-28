// **************************************************************************************
// Interface: apb_slave_if
// Description:
//     Defines the APB slave interface signals.
// **************************************************************************************

interface apb_slave_if #(
    parameter int ADDR_WIDTH = 32,
    parameter int DATA_WIDTH = 32
)(
    input  logic pclk,      // APB clock
    input  logic presetn    // APB reset (active low)
);

    // APB Slave Signals
    logic [ADDR_WIDTH-1:0] paddr;    // Address
    logic                  psel;     // Slave select
    logic                  penable;  // Enable signal
    logic                  pwrite;   // Write signal
    logic [DATA_WIDTH-1:0] pwdata;  // Write data
    logic [DATA_WIDTH-1:0] prdata;  // Read data
    logic                  pready;   // Ready signal
    logic                  pslverr;  // Slave error signal

endinterface : apb_slave_if


// **************************************************************************************
// Interface: apb_master_if
// Description:
//     Defines the APB master interface signals.
// **************************************************************************************

interface apb_master_if #(
    parameter int ADDR_WIDTH = 32,
    parameter int DATA_WIDTH = 32
)(
    input  logic pclk,      // APB clock
    input  logic presetn    // APB reset (active low)
);

    // APB Master Signals
    logic [ADDR_WIDTH-1:0] paddr;    // Address
    logic                  psel;     // Slave select
    logic                  penable;  // Enable signal
    logic                  pwrite;   // Write signal
    logic [DATA_WIDTH-1:0] pwdata;  // Write data
    logic [DATA_WIDTH-1:0] prdata;  // Read data
    logic                  pready;   // Ready signal
    logic                  pslverr;  // Slave error signal

endinterface : apb_master_if