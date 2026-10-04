module apb_slave #(
    parameter int unsigned ADDR_WIDTH = 32,
    parameter int unsigned DATA_WIDTH = 32
)(
    input  logic                   pclk,      // Clock signal
    input  logic                   presetn,   // Active low reset
    input  logic [ADDR_WIDTH-1:0]  paddr,     // Address input
    input  logic                   psel,      // Slave select
    input  logic                   penable,   // Enable signal
    input  logic                   pwrite,    // Write control signal
    input  logic [DATA_WIDTH-1:0]  pwdata,    // Write data
    output logic [DATA_WIDTH-1:0]  prdata,    // Read data
    output logic                   pready,    // Ready signal
    output logic                   pslverr    // Slave error
);

    // Internal registers for data storage
    logic [DATA_WIDTH-1:0] mem [0:255]; // Example memory (256 locations)
    logic [7:0]            addr_index; // Address index for memory access

    // Decode address (simple example)
    always_comb begin
        addr_index = paddr[7:0]; // Extract lower 8 bits of address
    end

    // APB Slave behavior
    always_ff @(posedge pclk or negedge presetn) begin
        if (!presetn) begin
            pready  <= 1'b0;
            prdata  <= '0;
            pslverr <= 1'b0;
        end else if (psel && penable) begin
            pready <= 1'b1; // Ready to respond

            if (pwrite) begin
                // Write operation
                mem[addr_index] <= pwdata;
                pslverr         <= 1'b0; // No error
            end else begin
                // Read operation
                prdata  <= mem[addr_index];
                pslverr <= 1'b0; // No error
            end
        end else begin
            pready <= 1'b0; // Not ready outside of select/enable
        end
    end

endmodule
