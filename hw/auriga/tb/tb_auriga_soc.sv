// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
`timescale 1ns/1ps

// SoC-level firmware test bench. The boot ROM is loaded with +firmware=<.mem>.
//
//   +test=smoke  (default) one operation on every device; passes when the RAM,
//                          TCM and GPIO results are right and the timer, UART,
//                          SPI and DMA interrupt requests are all asserted.
//   +test=irq              interrupt firmware; passes when it reports 0xC0DE on
//                          the GPIO outputs, and fails with 0xDEAD00nn naming
//                          the step.
module tb_auriga_soc;
    localparam logic [31:0] EXPECTED_RESULT = 32'h0000_005a;
    localparam logic [31:0] EXPECTED_GPIO = 32'h0000_005a;
    localparam logic [31:0] IRQ_TEST_PASS = 32'h0000_C0DE;

    logic clk = 1'b0;
    logic arst_n = 1'b0;
    logic jtag_tdo;
    logic jtag_tdo_oe;
    logic debug_halted;
    logic system_reset_n;
    logic core_reset_n;
    logic peripheral_reset_n;
    logic peripheral_clock_enable;
    logic instruction_access_error;
    logic data_access_error;
    logic [31:0] gpio_out;
    logic gpio_altfunc;
    logic uart_tx;
    logic uart_tx_irq;
    logic uart_rx_irq;
    logic timer_irq;
    logic spi_irq;
    logic spi_sclk;
    logic spi_mosi;
    logic spi_ss_n;
    logic dma_irq;
    logic irq_external;
    logic irq_software;
    string firmware_file;
    string test_name;
    int unsigned cycles;

    always #5 clk = ~clk;

    auriga_soc u_dut (
        .clk_i(clk),
        .arst_ni(arst_n),
        .jtag_tck_i(1'b0),
        .jtag_tms_i(1'b1),
        .jtag_tdi_i(1'b0),
        .jtag_trst_ni(arst_n),
        .jtag_tdo_o(jtag_tdo),
        .jtag_tdo_oe_o(jtag_tdo_oe),
        .debug_halted_o(debug_halted),
        .system_reset_ni_o(system_reset_n),
        .core_reset_ni_o(core_reset_n),
        .peripheral_reset_ni_o(peripheral_reset_n),
        .peripheral_clock_enable_o(peripheral_clock_enable),
        .instruction_access_error_o(instruction_access_error),
        .data_access_error_o(data_access_error),
        .gpio_out_o(gpio_out),
        .gpio_altfunc_o(gpio_altfunc),
        .uart_rx_i(1'b1),
        .uart_tx_o(uart_tx),
        .spi_sclk_o(spi_sclk),
        .spi_mosi_o(spi_mosi),
        .spi_miso_i(1'b0),
        .spi_ss_n_o(spi_ss_n),
        .irq_external_i(4'b0000),
        .uart_tx_irq_o(uart_tx_irq),
        .uart_rx_irq_o(uart_rx_irq),
        .timer_irq_o(timer_irq),
        .pwm_o(),
        .spi_irq_o(spi_irq),
        .dma_irq_o(dma_irq),
        .irq_external_o(irq_external),
        .irq_software_o(irq_software)
    );

    initial begin
        if (!$value$plusargs("firmware=%s", firmware_file))
            $fatal(1, "Pass +firmware=<path-to-firmware.mem>");
        if (!$value$plusargs("test=%s", test_name))
            test_name = "smoke";
        $readmemh(firmware_file, u_dut.u_memory.u_boot_rom.u_rom.gen_rom.u_array.mem);

        repeat (5) @(posedge clk);
        if (system_reset_n)
            $fatal(1, "System reset released while the external reset was asserted");
        @(negedge clk);
        arst_n = 1'b1;
        repeat (2) @(posedge clk);
        #1;
        if (!system_reset_n)
            $fatal(1, "System reset did not release after two clock edges");
    end

    always @(posedge clk) begin
        if (arst_n) cycles <= cycles + 1;

        if (test_name == "smoke") begin
            if (arst_n && u_dut.u_memory.u_main_ram.gen_ram.u_array.mem[0] === EXPECTED_RESULT &&
                gpio_out === EXPECTED_GPIO && timer_irq && uart_tx_irq &&
                spi_irq && dma_irq &&
                u_dut.u_memory.u_tcm.u_tcm.gen_ram.u_array.mem[0] === EXPECTED_RESULT) begin
                $display("AURIGA_SOC_SMOKE_PASS");
                $finish;
            end
        end else if (test_name == "irq") begin
            if (arst_n && gpio_out === IRQ_TEST_PASS) begin
                $display("AURIGA_SOC_IRQ_PASS cycles=%0d", cycles);
                $finish;
            end
            if (arst_n && gpio_out[31:16] === 16'hDEAD)
                $fatal(1, "Interrupt firmware failed at step %0d", gpio_out[15:0]);
        end else begin
            $fatal(1, "Unknown +test=%s", test_name);
        end

        if (arst_n && instruction_access_error)
            $fatal(1, "Instruction fetch denied at PC %08h", u_dut.u_platform.u_core_complex.inst_addr);
        if (arst_n && data_access_error)
            $fatal(1, "Firmware data access was denied at %08h",
                   u_dut.u_platform.u_core_complex.data_addr);
    end

    initial begin
        cycles = 0;
        #4000000;
        $fatal(1, "SoC test (%s) timed out: pc=%08h gpio=%08h ext=%b sw=%b timer=%b dma=%b",
               test_name, u_dut.u_platform.u_core_complex.u_core.pc_fetch, gpio_out,
               irq_external, irq_software, timer_irq, dma_irq);
    end
endmodule
