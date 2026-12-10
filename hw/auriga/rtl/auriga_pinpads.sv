// SPDX-License-Identifier: MIT
// Copyright (c) 2026 arkhan91
module auriga_pinpads (
    input  logic [23:0] gpio_out_i,
    input  logic        gpio_altfunc_i,
    input  logic        flash_sck_i,
    input  logic        flash_mosi_i,
    input  logic        flash_cs_n_i,
    input  logic        jtag_tdo_i,
    input  logic        jtag_tdo_oe_i,
    input  logic        uart_tx_i,
    input  logic [29:0] pad_in_i,
    output logic [29:0] pad_out_o,
    output logic [29:0] pad_oe_ni_o,
    output logic        flash_miso_o,
    output logic        jtag_tck_o,
    output logic        jtag_tms_o,
    output logic        jtag_tdi_o,
    output logic        jtag_trst_no,
    output logic        uart_rx_o,
    output logic        clk_o,
    output logic        reset_ni_o
);
    localparam int unsigned PAD_FLASH_SCK = 24;
    localparam int unsigned PAD_FLASH_MOSI = 25;
    localparam int unsigned PAD_FLASH_MISO = 26;
    localparam int unsigned PAD_FLASH_CS_N = 27;
    localparam int unsigned PAD_CLK = 28;
    localparam int unsigned PAD_RESET_N = 29;

    always_comb begin
        pad_out_o = '0;
        pad_oe_ni_o = '1;
        pad_out_o[23:0] = gpio_out_i;
        pad_oe_ni_o[23:0] = '0;

        if (gpio_altfunc_i) begin
            pad_oe_ni_o[3:0] = '1;
            pad_out_o[4] = jtag_tdo_i;
            pad_oe_ni_o[4] = !jtag_tdo_oe_i;
            pad_oe_ni_o[5] = 1'b1;
            pad_out_o[6] = uart_tx_i;
            pad_oe_ni_o[6] = 1'b0;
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
            jtag_tck_o = pad_in_i[0];
            jtag_tms_o = pad_in_i[1];
            jtag_tdi_o = pad_in_i[2];
            jtag_trst_no = pad_in_i[3];
            uart_rx_o = pad_in_i[5];
        end else begin
            jtag_tck_o = 1'b0;
            jtag_tms_o = 1'b1;
            jtag_tdi_o = 1'b0;
            jtag_trst_no = 1'b1;
            uart_rx_o = 1'b1;
        end
    end
endmodule
