// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Peripheral subsystem: GPIO, timer, UART and SPI master, each a TileLink-UL
// device, with their pins and interrupt requests. Each runs from its own clock and
// reset, so it can be stopped or reset on its own; the system controller decides,
// and the SoC isolates the bus port of a block that is stopped or in reset. The SoC
// also owns where each one sits in the address map.
module auriga_peripheral_subsystem (
    input  logic              gpio_clk_i,
    input  logic              gpio_rst_ni,
    input  logic              timer_clk_i,
    input  logic              timer_rst_ni,
    input  logic              uart_clk_i,
    input  logic              uart_rst_ni,
    input  logic              spi_clk_i,
    input  logic              spi_rst_ni,

    input  tlul_pkg::tl_h2d_t gpio_host_i,
    output tlul_pkg::tl_d2h_t gpio_device_o,
    input  tlul_pkg::tl_h2d_t timer_host_i,
    output tlul_pkg::tl_d2h_t timer_device_o,
    input  tlul_pkg::tl_h2d_t uart_host_i,
    output tlul_pkg::tl_d2h_t uart_device_o,
    input  tlul_pkg::tl_h2d_t spi_host_i,
    output tlul_pkg::tl_d2h_t spi_device_o,

    output logic [31:0]       gpio_out_o,
    output logic              gpio_altfunc_o,
    input  logic              uart_rx_i,
    output logic              uart_tx_o,
    output logic              spi_sclk_o,
    output logic              spi_mosi_o,
    input  logic              spi_miso_i,
    output logic              spi_ss_n_o,

    output logic              timer_irq_o,
    output logic              pwm_o,
    output logic              uart_tx_irq_o,
    output logic              uart_rx_irq_o,
    output logic              spi_irq_o
);
    gpio u_gpio (
        .clk_i(gpio_clk_i),
        .arst_ni(gpio_rst_ni),
        .host_i(gpio_host_i),
        .device_o(gpio_device_o),
        .gpio_out(gpio_out_o),
        .gpio_altfunc_o(gpio_altfunc_o)
    );

    timer u_timer (
        .clk_i(timer_clk_i),
        .arst_ni(timer_rst_ni),
        .host_i(timer_host_i),
        .device_o(timer_device_o),
        .timer_interrupt(timer_irq_o),
        .pwm_o(pwm_o)
    );

    uart_tlul u_uart (
        .clk_i(uart_clk_i),
        .arst_ni(uart_rst_ni),
        .host_i(uart_host_i),
        .device_o(uart_device_o),
        .RX(uart_rx_i),
        .TX(uart_tx_o),
        .IRQ_TX(uart_tx_irq_o),
        .IRQ_RX(uart_rx_irq_o)
    );

    spi_engine #(
        .MASTER_MODE(1'b1)
    ) u_spi_master (
        .clk_i(spi_clk_i),
        .arst_ni(spi_rst_ni),
        .host_i(spi_host_i),
        .device_o(spi_device_o),
        .IRQ(spi_irq_o),
        .SCLK(spi_sclk_o),
        .MOSI(spi_mosi_o),
        .MISO(spi_miso_i),
        .SS(spi_ss_n_o),
        .SLV_SCLK_I(1'b0),
        .SLV_CS_N_I(1'b1),
        .SLV_MOSI_I(1'b0),
        .SLV_MISO_O()
    );
endmodule : auriga_peripheral_subsystem
