// SPDX-License-Identifier: MIT
// Copyright (c) 2026 arkhan91
`timescale 1ns/1ps

module tb_tlul_peripherals;
    import tlul_pkg::*;

    logic clk = 1'b0;
    logic rst_n = 1'b1;
    integer selected = 0;
    tl_h2d_t request;
    tl_h2d_t gpio_host;
    tl_h2d_t timer_host;
    tl_h2d_t uart_host;
    tl_h2d_t spi_host;
    tl_d2h_t gpio_device;
    tl_d2h_t timer_device;
    tl_d2h_t uart_device;
    tl_d2h_t spi_device;
    tl_d2h_t response;
    logic [31:0] gpio_out;
    logic gpio_altfunc;
    logic timer_irq;
    logic uart_tx;
    logic uart_irq_tx;
    logic uart_irq_rx;
    logic spi_irq;
    logic spi_sclk;
    logic spi_mosi;
    logic spi_ss;

    always #5 clk = ~clk;

    always_comb begin
        gpio_host = '0;
        timer_host = '0;
        uart_host = '0;
        spi_host = '0;
        case (selected)
            0: gpio_host = request;
            1: timer_host = request;
            2: uart_host = request;
            3: spi_host = request;
            default: ;
        endcase
        response = '0;
        case (selected)
            0: response = gpio_device;
            1: response = timer_device;
            2: response = uart_device;
            3: response = spi_device;
            default: ;
        endcase
    end

    gpio u_gpio (
        .clk_i(clk), .arst_ni(rst_n),
        .host_i(gpio_host), .device_o(gpio_device), .gpio_out(gpio_out),
        .gpio_altfunc_o(gpio_altfunc)
    );
    timer u_timer (
        .clk_i(clk), .arst_ni(rst_n),
        .host_i(timer_host), .device_o(timer_device), .timer_interrupt(timer_irq)
    );
    uart_tlul u_uart (
        .clk_i(clk), .arst_ni(rst_n),
        .host_i(uart_host), .device_o(uart_device), .RX(1'b1),
        .TX(uart_tx), .IRQ_TX(uart_irq_tx), .IRQ_RX(uart_irq_rx)
    );
    spi_engine #(
        .MASTER_MODE(1'b1)
    ) u_spi (
        .clk_i(clk), .arst_ni(rst_n),
        .host_i(spi_host), .device_o(spi_device), .IRQ(spi_irq),
        .SCLK(spi_sclk), .MOSI(spi_mosi), .MISO(1'b0), .SS(spi_ss),
        .SLV_SCLK_I(1'b0), .SLV_CS_N_I(1'b1),
        .SLV_MOSI_I(1'b0), .SLV_MISO_O()
    );

    task automatic access_register(
        input integer peripheral,
        input logic [2:0] opcode,
        input logic [31:0] address,
        input logic [31:0] data,
        input logic [3:0] byte_mask,
        output tl_d_chan_t result
    );
        @(negedge clk);
        selected = peripheral;
        request = '0;
        request.a_valid = 1'b1;
        request.a.opcode = opcode;
        request.a.size = 2'd2;
        request.a.source = 4'd2;
        request.a.address = address;
        request.a.mask = byte_mask;
        request.a.data = data;
        #1;
        while (!response.a_ready) @(negedge clk);
        @(posedge clk);
        @(negedge clk);
        request.a_valid = 1'b0;
        while (!response.d_valid) @(negedge clk);
        result = response.d;
        request.d_ready = 1'b1;
        @(posedge clk);
        @(negedge clk);
        request.d_ready = 1'b0;
    endtask

    tl_d_chan_t result;

    initial begin
        request = '0;
        #1 rst_n = 1'b0;
        repeat (2) @(posedge clk);
        rst_n = 1'b1;

        if (!gpio_altfunc)
            $fatal(1, "GPIO alternate functions must be enabled after reset");
        access_register(0, TL_A_PUT_FULL, 32'h4, 32'h0, 4'h1, result);
        if (result.denied || gpio_altfunc)
            $fatal(1, "GPIO alternate-function disable failed");
        access_register(0, TL_A_GET, 32'h4, '0, 4'hf, result);
        if (result.denied || result.data[0] != 1'b0)
            $fatal(1, "GPIO alternate-function register read failed");
        access_register(0, TL_A_PUT_FULL, 32'h4, 32'h1, 4'h1, result);
        if (result.denied || !gpio_altfunc)
            $fatal(1, "GPIO alternate-function enable failed");
        access_register(0, TL_A_PUT_FULL, 32'h4, 32'h0, 4'h1, result);
        if (result.denied || gpio_altfunc)
            $fatal(1, "GPIO mode restore failed");

        access_register(0, TL_A_PUT_FULL, 32'h0, 32'h1234_abcd, 4'hf, result);
        if (result.denied || gpio_out != 32'h1234_abcd)
            $fatal(1, "GPIO TileLink write failed");
        access_register(0, TL_A_GET, 32'h0, '0, 4'hf, result);
        if (result.denied || result.data != 32'h1234_abcd)
            $fatal(1, "GPIO TileLink read failed");

        access_register(1, TL_A_PUT_FULL, 32'h4, 32'd4, 4'hf, result);
        access_register(1, TL_A_PUT_PARTIAL, 32'h8, 32'd1, 4'h1, result);
        repeat (6) @(posedge clk);
        if (!timer_irq)
            $fatal(1, "Timer interrupt did not assert");

        access_register(2, TL_A_PUT_FULL, 32'h10, 32'd1, 4'hf, result);
        access_register(2, TL_A_PUT_PARTIAL, 32'h0, 32'h0000_00a5, 4'h1, result);
        repeat (24) @(posedge clk);
        if (uart_tx !== 1'b1)
            $fatal(1, "UART TX did not return to idle");
        access_register(2, TL_A_GET, 32'h8, '0, 4'hf, result);
        if (result.denied || result.data[1] != 1'b0)
            $fatal(1, "UART status register read failed");

        access_register(3, TL_A_PUT_FULL, 32'h14, 32'd0, 4'hf, result);
        access_register(3, TL_A_PUT_PARTIAL, 32'h4, 32'h0000_005a, 4'h1, result);
        access_register(3, TL_A_PUT_PARTIAL, 32'h0, 32'd1, 4'h1, result);
        repeat (20) @(posedge clk);
        if (!spi_ss || spi_irq)
            $fatal(1, "SPI transaction did not complete cleanly");
        access_register(3, TL_A_GET, 32'h0c, '0, 4'hf, result);
        if (result.denied || result.data[0] != 1'b1)
            $fatal(1, "SPI completion status was not set");

        $display("PASS: TileLink GPIO, timer, UART, and SPI tests");
        $finish;
    end

    initial begin
        #100000;
        $fatal(1, "TileLink peripheral test timed out");
    end
endmodule
