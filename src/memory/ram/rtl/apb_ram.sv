// -----------------------------------------------------------------------------
// Module: APB_RAM
// Description:
// This module implements a RAM module connected to the APB (Advanced Peripheral Bus).
// It supports read and write operations controlled by APB protocol signals.
// The module is parameterized for address and data width.
//
// Parameters:
// - ADDR_WIDTH: Width of the address bus (default: 12).
// - DATA_WIDTH: Width of the data bus (default: 32).
// - RAM_DEPTH: Depth of the RAM, calculated as 2^ADDR_WIDTH.
//
// Ports:
// - pclk: APB clock.
// - presetn: Active-low reset signal.
// - psel: APB select signal for enabling access to the RAM.
// - penable: APB enable signal for performing an operation.
// - pwrite: APB write enable signal (1 = Write, 0 = Read).
// - paddr: APB address bus.
// - pwdata: Data input bus for writing to the RAM.
// - prdata: Data output bus for reading from the RAM.
// - pready: Ready signal to indicate operation completion.
// -----------------------------------------------------------------------------

module APB_RAM #(parameter ADDR_WIDTH = 12, DATA_WIDTH = 32, RAM_DEPTH = 1 << ADDR_WIDTH) (
    input  wire                   pclk,
    input  wire                   presetn,
    input  wire                   psel,
    input  wire                   penable,
    input  wire                   pwrite,
    input  wire [ADDR_WIDTH-1:0]  paddr,
    input  wire [DATA_WIDTH-1:0]  pwdata,
    output wire [DATA_WIDTH-1:0]  prdata,
    output wire                   pready
);

    // Internal RAM array
    reg [DATA_WIDTH-1:0] ram[0:RAM_DEPTH-1];
    reg [DATA_WIDTH-1:0] rdata;
    reg                  ready;

    assign prdata = rdata;  // Output the read data
    assign pready = ready;  // Indicate the operation is complete

    always @(posedge pclk or negedge presetn) begin
        if (!presetn) begin
            rdata <= 0;
            ready <= 1'b0;
        end else begin
            ready <= 1'b0;  // Default not ready
            if (psel && penable) begin
                if (pwrite) begin
                    ram[paddr] <= pwdata;  // Write data to RAM
                end else begin
                    rdata <= ram[paddr];  // Read data from RAM
                end
                ready <= 1'b1;  // Set ready after operation
            end
        end
    end

endmodule
