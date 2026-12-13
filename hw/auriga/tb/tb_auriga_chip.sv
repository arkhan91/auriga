// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
`timescale 1ns/1ps

// Chip-level smoke test on the pad vectors of auriga_chip: the contract an
// implementation wrapper (pad ring, FPGA top) connects to. No pad cells are used;
// the testbench resolves each pad from the chip's output and enable, and drives
// the pad from outside only while the chip releases it.
module tb_auriga_chip;
    import auriga_chip_pkg::*;

    localparam logic [NUM_GPIO_PADS-1:0] EXPECTED_GPIO = 24'h00005A;

    logic clk = 1'b0;
    logic reset_n = 1'b0;
    logic [NUM_PADS-1:0] pad_in;
    logic [NUM_PADS-1:0] pad_out;
    logic [NUM_PADS-1:0] pad_oe_n;
    logic [NUM_PADS-1:0] external;
    string firmware_file;

    // Pull-ups on released pads; the JTAG inputs idle at TCK=0, TMS=0, TDI=1, TRST_N=1.
    always_comb begin
        external = '1;
        external[PAD_JTAG_TCK] = 1'b0;
        external[PAD_JTAG_TMS] = 1'b0;
        external[PAD_FLASH_MISO] = 1'b0;
        external[PAD_CLK] = clk;
        external[PAD_RESET_N] = reset_n;
        for (int pad = 0; pad < NUM_PADS; pad++)
            pad_in[pad] = pad_oe_n[pad] ? external[pad] : pad_out[pad];
    end

    always #5 clk = ~clk;

    auriga_chip u_dut (
        .pad_in_i(pad_in),
        .pad_out_o(pad_out),
        .pad_oe_ni_o(pad_oe_n)
    );

    initial begin
        if (!$value$plusargs("firmware=%s", firmware_file))
            $fatal(1, "Pass +firmware=<path-to-soc_smoke.mem>");
        $readmemh(firmware_file,
                  u_dut.u_soc.u_memory.u_boot_rom.u_rom.gen_rom.u_array.mem);

        repeat (5) @(posedge clk);
        #1;
        if (!u_dut.gpio_altfunc ||
            u_dut.jtag_tck !== 1'b0 ||
            u_dut.jtag_tms !== 1'b0 ||
            u_dut.jtag_tdi !== 1'b1 ||
            u_dut.jtag_trst_n !== 1'b1)
            $fatal(1, "JTAG alternate-function GPIO pad routing failed");
        if (pad_out[PAD_UART_TX] !== 1'b1 || pad_oe_n[PAD_UART_TX] !== 1'b0)
            $fatal(1, "UART TX alternate-function GPIO pad routing failed");
        @(negedge clk);
        reset_n = 1'b1;
    end

    always @(posedge clk) begin
        if (reset_n && pad_in[NUM_GPIO_PADS-1:0] === EXPECTED_GPIO) begin
            $display("AURIGA_CHIP_SMOKE_PASS");
            $finish;
        end
        if (reset_n && u_dut.u_soc.instruction_access_error_o)
            $fatal(1, "Chip firmware instruction access was denied (GPIO=%08h, mux=%b, data_error=%b)",
                   u_dut.gpio_out, u_dut.gpio_altfunc, u_dut.u_soc.data_access_error_o);
    end

    initial begin
        #2000000;
        $fatal(1, "Auriga chip smoke timed out: gpio=%h", pad_in[NUM_GPIO_PADS-1:0]);
    end
endmodule
