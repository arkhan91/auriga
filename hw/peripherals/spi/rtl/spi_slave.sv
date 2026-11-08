/*
MIT License

Copyright (c) 2020 arkhan91

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/
module spi_slave (
    /*      System Interface              */
    input  logic        clk,           // system clock input
    input  logic        rst_n,         // reset signal (active high)
    input  logic        cen,           // clock enable 
    input  logic        sync_rst,      // sync_reset signal 

    input  logic [7:0]  tx_data,       // Data to transmit
    input  logic        load_tx,       // Load signal for TX data
    output logic [7:0]  rx_data,       // Received data
    output logic        rx_valid,      // Received data valid
    /*      SPI Interface              */
    input  logic        cpol,          // Clock polarity
    input  logic        cpha,          // Clock phase
    input  logic        spi_clk,       // SPI clock input
    input  logic        spi_cs,        // SPI Chip Select (active low)
    input  logic        spi_miso,      // SPI Master In Slave Out data input
    output logic        spi_mosi       // SPI Master Out Slave In data output
);

    logic clk_out;             // Non-inverted clock from the clock mux
    logic clk_out_inv;         // Inverted clock from the clock mux
    logic [7:0] shift_reg;     // 8-bit shift register
    logic [2:0] bit_cnt;       // Bit counter

    always_comb begin
        // Determine the output clock based on CPOL and CPHA
        case ({cpol, cpha})
            2'b00: begin
                clk_out     =  spi_clk;
                clk_out_inv = ~spi_clk;
            end
            2'b01: begin
                clk_out     = ~spi_clk;
                clk_out_inv =  spi_clk;
            end
            2'b10: begin
                clk_out     = ~spi_clk;
                clk_out_inv =  spi_clk;
            end
            2'b11: begin
                clk_out     =  spi_clk;
                clk_out_inv = ~spi_clk;
            end
            default: begin
                clk_out     =  spi_clk;
                clk_out_inv = ~spi_clk;
            end
        endcase
    end

    // Instantiate the SPI TX module

    always_ff @(posedge clk_out or posedge rst_n) begin
        if (rst_n) begin
            shift_reg <= 8'b0; // Reset the shift register
            bit_cnt <= 3'b0;   // Reset the bit counter
        end else if (~spi_cs) begin
            if (load_tx) begin
                shift_reg   <= tx_data; // Load data into the shift register
                bit_cnt     <= 3'b0;      // Reset the bit counter
            end else begin
                if (bit_cnt < 3'b111) begin
                    shift_reg <= {shift_reg[6:0], 1'b0}; // Shift out the data
                    bit_cnt <= bit_cnt + 1;             // Increment the bit counter
                end
            end
        end
    end
    always_comb begin
        rx_data = shift_reg;
        if (~spi_cs) begin
            spi_mosi = shift_reg[7]; // Transmit the MSB of the shift register
        end else begin
            spi_mosi = 1'bz;         // Tri-state the MOSI line when CS is high
        end
    end



endmodule
