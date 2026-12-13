// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Pin-function multiplexer: maps the SoC's functional signals onto the chip's
// pad vectors (see auriga_chip_pkg). It is pure logic with no pad cells.
//
// JTAG and UART share pads 0..6, selected as a group by the GPIO alternate-
// function bit (`gpio_altfunc_i`, which resets to 1 so JTAG and UART work before
// firmware runs). With it clear, all 24 pads are GPIO outputs; GPIO is
// output-only. The SPI flash pads and the clock/reset inputs are fixed.
//
// Vector polarity: `pad_oe_ni_o` is an active-low output enable.
module auriga_io_mux
    import auriga_chip_pkg::*;
(
    input  logic [NUM_GPIO_PADS-1:0] gpio_out_i,
    input  logic                     gpio_altfunc_i,
    input  logic                     flash_sck_i,
    input  logic                     flash_mosi_i,
    input  logic                     flash_cs_n_i,
    input  logic                     jtag_tdo_i,
    input  logic                     jtag_tdo_oe_i,
    input  logic                     uart_tx_i,
    input  logic [NUM_PADS-1:0]      pad_in_i,
    output logic [NUM_PADS-1:0]      pad_out_o,
    output logic [NUM_PADS-1:0]      pad_oe_ni_o,
    output logic                     flash_miso_o,
    output logic                     jtag_tck_o,
    output logic                     jtag_tms_o,
    output logic                     jtag_tdi_o,
    output logic                     jtag_trst_no,
    output logic                     uart_rx_o,
    output logic                     clk_o,
    output logic                     reset_ni_o
);
    always_comb begin
        pad_out_o = '0;
        pad_oe_ni_o = '1;
        pad_out_o[NUM_GPIO_PADS-1:0] = gpio_out_i;
        pad_oe_ni_o[NUM_GPIO_PADS-1:0] = '0;

        if (gpio_altfunc_i) begin
            // JTAG inputs and UART RX release their pads; TDO and UART TX drive theirs.
            pad_oe_ni_o[PAD_JTAG_TCK] = 1'b1;
            pad_oe_ni_o[PAD_JTAG_TMS] = 1'b1;
            pad_oe_ni_o[PAD_JTAG_TDI] = 1'b1;
            pad_oe_ni_o[PAD_JTAG_TRST_N] = 1'b1;
            pad_out_o[PAD_JTAG_TDO] = jtag_tdo_i;
            pad_oe_ni_o[PAD_JTAG_TDO] = !jtag_tdo_oe_i;
            pad_oe_ni_o[PAD_UART_RX] = 1'b1;
            pad_out_o[PAD_UART_TX] = uart_tx_i;
            pad_oe_ni_o[PAD_UART_TX] = 1'b0;
        end

        pad_out_o[PAD_FLASH_SCK] = flash_sck_i;
        pad_out_o[PAD_FLASH_MOSI] = flash_mosi_i;
        pad_out_o[PAD_FLASH_CS_N] = flash_cs_n_i;
        pad_oe_ni_o[PAD_FLASH_SCK] = 1'b0;
        pad_oe_ni_o[PAD_FLASH_MOSI] = 1'b0;
        pad_oe_ni_o[PAD_FLASH_CS_N] = 1'b0;

        flash_miso_o = pad_in_i[PAD_FLASH_MISO];
        clk_o = pad_in_i[PAD_CLK];
        reset_ni_o = pad_in_i[PAD_RESET_N];

        if (gpio_altfunc_i) begin
            jtag_tck_o = pad_in_i[PAD_JTAG_TCK];
            jtag_tms_o = pad_in_i[PAD_JTAG_TMS];
            jtag_tdi_o = pad_in_i[PAD_JTAG_TDI];
            jtag_trst_no = pad_in_i[PAD_JTAG_TRST_N];
            uart_rx_o = pad_in_i[PAD_UART_RX];
        end else begin
            jtag_tck_o = 1'b0;
            jtag_tms_o = 1'b1;
            jtag_tdi_o = 1'b0;
            jtag_trst_no = 1'b1;
            uart_rx_o = 1'b1;
        end
    end
endmodule : auriga_io_mux
