// SPDX-License-Identifier: MIT
// Copyright (c) 2026 arkhan91
module tb_spi_core;

    logic spi_clk;
    logic cpol;
    logic cpha;
    logic rst;
    logic spi_cs;
    logic [7:0] tx_data;
    logic load_tx;
    logic [7:0] rx_data;
    logic spi_mosi;
    logic spi_miso;

    // Instantiate the SPI core module
    spi_core uut (
        .spi_clk(spi_clk),
        .cpol(cpol),
        .cpha(cpha),
        .rst(rst),
        .spi_cs(spi_cs),
        .tx_data(tx_data),
        .load_tx(load_tx),
        .rx_data(rx_data),
        .spi_mosi(spi_mosi),
        .spi_miso(spi_miso)
    );

    // Clock generation
    initial begin
        spi_clk = 0;
        forever #5 spi_clk = ~spi_clk; // 100 MHz clock
    end

    // Test sequence
    initial begin
        // Initialize signals
        cpol = 0;
        cpha = 0;
        rst = 1;
        spi_cs = 1;
        tx_data = 8'b0;
        load_tx = 0;
        spi_miso = 0;
        #10;

        // Release reset
        rst = 0;
        #10;

        // Activate chip select
        spi_cs = 0;

        // Load data to be transmitted (0xAB)
        tx_data = 8'hAB;
        load_tx = 1;
        #10;
        load_tx = 0;

        // Simulate receiving data (0xCD)
        spi_miso = 1; #10;
        spi_miso = 1; #10;
        spi_miso = 0; #10;
        spi_miso = 0; #10;
        spi_miso = 1; #10;
        spi_miso = 1; #10;
        spi_miso = 0; #10;
        spi_miso = 1; #10;

        // Deactivate chip select
        spi_cs = 1;
        #20;

        $finish;
    end

    // Monitor the transmitted and received data
    initial begin
        $monitor("Time: %0t | tx_data = %h | rx_data = %h | spi_mosi = %b", $time, tx_data, rx_data, spi_mosi);
    end

endmodule
