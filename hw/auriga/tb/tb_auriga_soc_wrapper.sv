// SPDX-License-Identifier: MIT
// Copyright (c) 2026 arkhan91
`timescale 1ns/1ps

module tb_auriga_soc_wrapper;
    localparam logic [31:0] EXPECTED_RESULT = 32'h0000_005a;
    localparam logic [31:0] EXPECTED_GPIO = 32'h0000_005a;

    logic clk = 1'b0;
    logic arst_n = 1'b0;
    logic jtag_tdo;
    logic jtag_tdo_oe;
    logic debug_halted;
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
    string firmware_file;

    always #5 clk = ~clk;

    auriga_soc_wrapper u_dut (
        .clk_i(clk),
        .arst_ni(arst_n),
        .jtag_tck_i(1'b0),
        .jtag_tms_i(1'b1),
        .jtag_tdi_i(1'b0),
        .jtag_trst_ni(arst_n),
        .jtag_tdo_o(jtag_tdo),
        .jtag_tdo_oe_o(jtag_tdo_oe),
        .debug_halted_o(debug_halted),
        .core_reset_ni_o(core_reset_n),
        .peripheral_reset_ni_o(peripheral_reset_n),
        .peripheral_clock_enable_o(peripheral_clock_enable),
        .instruction_access_error_o(instruction_access_error),
        .data_access_error_o(data_access_error),
        .gpio_out_o(gpio_out),
        .gpio_altfunc_o(gpio_altfunc),
        .uart_rx_i(1'b1),
        .uart_tx_o(uart_tx),
        .uart_tx_irq_o(uart_tx_irq),
        .uart_rx_irq_o(uart_rx_irq),
        .timer_irq_o(timer_irq),
        .spi_irq_o(spi_irq),
        .spi_sclk_o(spi_sclk),
        .spi_mosi_o(spi_mosi),
        .spi_miso_i(1'b0),
        .spi_ss_n_o(spi_ss_n),
        .dma_irq_o(dma_irq)
    );

    initial begin
        if (!$value$plusargs("firmware=%s", firmware_file))
            $fatal(1, "Pass +firmware=<path-to-core_smoke.mem>");
        $readmemh(firmware_file, u_dut.u_boot_rom.u_rom.mem);

        repeat (5) @(posedge clk);
        if (u_dut.system_reset_ni)
            $fatal(1, "System reset released while the external reset was asserted");
        @(negedge clk);
        arst_n = 1'b1;
        repeat (2) @(posedge clk);
        #1;
        if (!u_dut.system_reset_ni)
            $fatal(1, "System reset did not release after two clock edges");
    end

    always @(posedge clk) begin
        if (arst_n && u_dut.u_main_ram.mem[0] === EXPECTED_RESULT &&
            gpio_out === EXPECTED_GPIO && timer_irq && uart_tx_irq &&
            spi_irq && dma_irq &&
            u_dut.u_tcm.u_tcm.mem[0] === EXPECTED_RESULT) begin
            $display("AURIGA_SOC_WRAPPER_SMOKE_PASS");
            $finish;
        end

        if (arst_n && instruction_access_error)
            $fatal(1, "Wrapper instruction fetch denied at PC %08h; RAM=%08h GPIO=%08h timer=%b UART=%b SPI=%b DMA=%b TCM=%08h",
                   u_dut.u_soc.inst_addr,
                   u_dut.u_main_ram.mem[0],
                   gpio_out,
                   timer_irq,
                   uart_tx_irq,
                   spi_irq,
                   dma_irq,
                   u_dut.u_tcm.u_tcm.mem[0]);
        if (arst_n && data_access_error)
            $fatal(1, "Wrapper firmware data access was denied at %08h",
                   u_dut.u_soc.data_addr);
    end

    initial begin
        #2000000;
        $fatal(1, "Wrapper smoke timed out: pc=%08h ram=%08h gpio=%08h timer=%b uart=%b spi=%b dma=%b tcm=%08h",
               u_dut.u_soc.u_core.pc_fetch,
               u_dut.u_main_ram.mem[0],
               gpio_out,
               timer_irq,
               uart_tx_irq,
               spi_irq,
               dma_irq,
               u_dut.u_tcm.u_tcm.mem[0]);
    end
endmodule
