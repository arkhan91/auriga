// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Chip-level pad list for Auriga. The chip exposes 30 digital pads and knows
// nothing about the pad cells that implement them: an ASIC wrapper, an FPGA
// constraints file or a testbench connects each index to its own cell or pin.
//
//   pads 0..23   GPIO; the JTAG and UART functions share pads 0..6
//   pads 24..27  SPI flash: SCK, MOSI, MISO, CS_N
//   pad  28      system clock input
//   pad  29      asynchronous active-low reset input
//
// Power and ground pads are not part of the chip's logic and are handled by the
// implementation wrapper.
package auriga_chip_pkg;
    localparam int unsigned NUM_GPIO_PADS = 24;
    localparam int unsigned NUM_PADS = 30;

    localparam int unsigned PAD_GPIO_BASE = 0;
    localparam int unsigned PAD_JTAG_TCK = 0;
    localparam int unsigned PAD_JTAG_TMS = 1;
    localparam int unsigned PAD_JTAG_TDI = 2;
    localparam int unsigned PAD_JTAG_TRST_N = 3;
    localparam int unsigned PAD_JTAG_TDO = 4;
    localparam int unsigned PAD_UART_RX = 5;
    localparam int unsigned PAD_UART_TX = 6;
    localparam int unsigned PAD_FLASH_SCK = 24;
    localparam int unsigned PAD_FLASH_MOSI = 25;
    localparam int unsigned PAD_FLASH_MISO = 26;
    localparam int unsigned PAD_FLASH_CS_N = 27;
    localparam int unsigned PAD_CLK = 28;
    localparam int unsigned PAD_RESET_N = 29;
endpackage : auriga_chip_pkg
