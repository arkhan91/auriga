// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Auriga chip: the SoC plus its pin-function mux, presented as pad vectors. This
// is the technology-independent design top. An implementation wrapper (ASIC pad
// ring, FPGA top, testbench) connects pad vector bit n to the pad or pin it owns;
// see auriga_chip_pkg for the pad list. The chip contains no pad cells.
//
//   pad_in_i[n]      level at pad n (always sampled; clock and reset are pads too)
//   pad_out_o[n]     value to drive on pad n
//   pad_oe_ni_o[n]   0 = drive pad n, 1 = release it
module auriga_chip
    import auriga_chip_pkg::*;
#(
    parameter string BOOT_ROM_INIT_FILE = ""
) (
    input  logic [NUM_PADS-1:0] pad_in_i,
    output logic [NUM_PADS-1:0] pad_out_o,
    output logic [NUM_PADS-1:0] pad_oe_ni_o
);
    logic        clk;
    logic        arst_n;
    logic        jtag_tck;
    logic        jtag_tms;
    logic        jtag_tdi;
    logic        jtag_trst_n;
    logic        jtag_tdo;
    logic        jtag_tdo_oe;
    logic        uart_rx;
    logic        uart_tx;
    logic        flash_sck;
    logic        flash_mosi;
    logic        flash_miso;
    logic        flash_cs_n;
    logic [31:0] gpio_out;
    logic        gpio_altfunc;

    auriga_io_mux u_io_mux (
        .gpio_out_i(gpio_out[NUM_GPIO_PADS-1:0]),
        .gpio_altfunc_i(gpio_altfunc),
        .flash_sck_i(flash_sck),
        .flash_mosi_i(flash_mosi),
        .flash_cs_n_i(flash_cs_n),
        .jtag_tdo_i(jtag_tdo),
        .jtag_tdo_oe_i(jtag_tdo_oe),
        .uart_tx_i(uart_tx),
        .pad_in_i(pad_in_i),
        .pad_out_o(pad_out_o),
        .pad_oe_ni_o(pad_oe_ni_o),
        .flash_miso_o(flash_miso),
        .jtag_tck_o(jtag_tck),
        .jtag_tms_o(jtag_tms),
        .jtag_tdi_o(jtag_tdi),
        .jtag_trst_no(jtag_trst_n),
        .uart_rx_o(uart_rx),
        .clk_o(clk),
        .reset_ni_o(arst_n)
    );

    auriga_soc #(
        .BOOT_ROM_INIT_FILE(BOOT_ROM_INIT_FILE)
    ) u_soc (
        .clk_i(clk),
        .arst_ni(arst_n),
        .jtag_tck_i(jtag_tck),
        .jtag_tms_i(jtag_tms),
        .jtag_tdi_i(jtag_tdi),
        .jtag_trst_ni(jtag_trst_n),
        .jtag_tdo_o(jtag_tdo),
        .jtag_tdo_oe_o(jtag_tdo_oe),
        .debug_halted_o(),
        .system_reset_ni_o(),
        .core_reset_ni_o(),
        .peripheral_reset_ni_o(),
        .peripheral_clock_enable_o(),
        .instruction_access_error_o(),
        .data_access_error_o(),
        .gpio_out_o(gpio_out),
        .gpio_altfunc_o(gpio_altfunc),
        .uart_rx_i(uart_rx),
        .uart_tx_o(uart_tx),
        .spi_sclk_o(flash_sck),
        .spi_mosi_o(flash_mosi),
        .spi_miso_i(flash_miso),
        .spi_ss_n_o(flash_cs_n),
        .irq_external_i(4'b0000),
        .uart_tx_irq_o(),
        .uart_rx_irq_o(),
        .timer_irq_o(),
        .pwm_o(),
        .spi_irq_o(),
        .dma_irq_o(),
        .irq_external_o(),
        .irq_software_o()
    );
endmodule : auriga_chip
