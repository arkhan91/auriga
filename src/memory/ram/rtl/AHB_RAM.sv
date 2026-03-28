// -----------------------------------------------------------------------------
// Module: AHB_RAM
// Description:
// This module implements a RAM module connected to the AHB-Lite (Advanced 
// High-performance Bus) interface. It supports read and write operations 
// controlled by the AHB-Lite protocol.
//
// Parameters:
// - ADDR_WIDTH: Width of the address bus (default: 12).
// - DATA_WIDTH: Width of the data bus (default: 32).
// - RAM_DEPTH: Depth of the RAM, calculated as 2^ADDR_WIDTH.
//
// Ports:
// - hclk: AHB clock.
// - hresetn: Active-low reset signal.
// - hsel: AHB select signal.
// - hwrite: AHB write enable signal (1 = Write, 0 = Read).
// - haddr: AHB address bus.
// - hwdata: Data input bus for writing to the RAM.
// - hrdata: Data output bus for reading from the RAM.
// - hready_out: Ready signal to indicate operation completion.
// - hresp: Response signal (always OKAY).
// -----------------------------------------------------------------------------

module AHB_RAM #(parameter ADDR_WIDTH = 12, DATA_WIDTH = 32, RAM_DEPTH = 1 << ADDR_WIDTH) (
    input  wire                   hclk,
    input  wire                   hresetn,
    input  wire                   hsel,
    input  wire                   hwrite,
    input  wire [2:0]             hsize,
    input  wire [ADDR_WIDTH-1:0]  haddr,
    input  wire [DATA_WIDTH-1:0]  hwdata,
    output reg  [DATA_WIDTH-1:0]  hrdata,
    output wire                   hready_out,
    output wire                   hresp
);

    // Internal RAM array
    reg [DATA_WIDTH-1:0] ram[0:RAM_DEPTH-1];
    reg                  ready;

    assign hready_out = ready;  // Indicate operation completion
    assign hresp = 1'b0;        // Always OKAY response

    always @(posedge hclk or negedge hresetn) begin
        if (!hresetn) begin
            hrdata <= 0;
            ready <= 1'b0;
        end else begin
            ready <= 1'b1;  // Default ready
            if (hsel) begin
                if (hwrite) begin
                    ram[haddr] <= hwdata;  // Write data
                end else begin
                    hrdata <= ram[haddr];  // Read data
                end
            end
        end
    end

endmodule
