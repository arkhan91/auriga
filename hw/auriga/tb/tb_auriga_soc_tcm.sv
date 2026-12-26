// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
`timescale 1ns/1ps

// SoC with the core-local instruction and data TCMs fitted (4 KiB each), with or without the
// data cache (USE_DCACHE). Runs
// sw/simple/auriga_soc_tcm.c from the boot ROM (+firmware=<.mem>): the firmware copies code
// into the ITCM, runs it, times it against the same code in the ROM, and uses the DTCM for
// data and the stack. It reports in a result block at the base of the DTCM:
//   [0] 0x5A pass, or 0xE0000000 | failing step    [1] loop from the ROM (cycles)
//   [2] loop from the ITCM (cycles)                [3] array code on main RAM (cycles)
//   [4] array code on the DTCM (cycles)
module tb_auriga_soc_tcm #(
    parameter bit USE_DCACHE = 1'b0     // 1: data cache on (the DTCM must bypass it)
);
    localparam int unsigned TCM_WORDS = 1024;

    logic clk = 1'b0;
    logic arst_n = 1'b0;
    logic system_reset_n;
    logic instruction_access_error;
    logic data_access_error;
    logic [31:0] gpio_out;
    logic uart_tx;
    string firmware_file;
    int unsigned cycles = 0;

    always #5 clk = ~clk;

    auriga_soc #(
        .ENABLE_DCACHE(USE_DCACHE),
        .CORE_ITCM_WORDS(TCM_WORDS),
        .CORE_DTCM_WORDS(TCM_WORDS)
    ) u_dut (
        .clk_i(clk),
        .arst_ni(arst_n),
        .jtag_tck_i(1'b0),
        .jtag_tms_i(1'b1),
        .jtag_tdi_i(1'b0),
        .jtag_trst_ni(arst_n),
        .jtag_tdo_o(),
        .jtag_tdo_oe_o(),
        .debug_halted_o(),
        .system_reset_ni_o(system_reset_n),
        .core_reset_ni_o(),
        .peripheral_reset_ni_o(),
        .peripheral_clock_enable_o(),
        .instruction_access_error_o(instruction_access_error),
        .data_access_error_o(data_access_error),
        .gpio_out_o(gpio_out),
        .gpio_altfunc_o(),
        .uart_rx_i(1'b1),
        .uart_tx_o(uart_tx),
        .spi_sclk_o(),
        .spi_mosi_o(),
        .spi_miso_i(1'b0),
        .spi_ss_n_o(),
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

    // Hierarchical names of the DTCM array and of the bus accesses
    `define DTCM_MEM u_dut.u_platform.u_core_complex.gen_dtcm.u_dtcm.u_array.mem
    `define COMPLEX u_dut.u_platform.u_core_complex

    int unsigned itcm_fetch_grants = 0;
    int unsigned bus_fetch_requests = 0;
    logic [31:0] last_bus_fetch;

    initial begin
        if (!$value$plusargs("firmware=%s", firmware_file))
            $fatal(1, "Pass +firmware=<path-to-soc_tcm.mem>");
        $readmemh(firmware_file, u_dut.u_memory.u_boot_rom.u_rom.gen_rom.u_array.mem);
        repeat (5) @(posedge clk);
        @(negedge clk);
        arst_n = 1'b1;
    end

    always @(posedge clk) begin
        if (arst_n) cycles <= cycles + 1;

        // Instruction fetches that stay inside the core complex, and those on the bus
        if (arst_n && `COMPLEX.itcm_i_hit && `COMPLEX.itcm_i_grant)
            itcm_fetch_grants <= itcm_fetch_grants + 1;
        if (arst_n && `COMPLEX.inst_tl_o.a_valid && `COMPLEX.inst_tl_i.a_ready) begin
            bus_fetch_requests <= bus_fetch_requests + 1;
            last_bus_fetch <= `COMPLEX.inst_tl_o.a.address;
        end
        // Nothing the firmware does may leave the TCM windows through the bus
        if (arst_n && `COMPLEX.data_tl_o.a_valid &&
            (`COMPLEX.data_tl_o.a.address & 32'hFFFE_0000) == 32'h1000_0000)
            $fatal(1, "a TCM data access reached the bus at %08h", `COMPLEX.data_tl_o.a.address);
        if (arst_n && `COMPLEX.inst_tl_o.a_valid &&
            (`COMPLEX.inst_tl_o.a.address & 32'hFFFE_0000) == 32'h1000_0000)
            $fatal(1, "an ITCM fetch reached the bus at %08h", `COMPLEX.inst_tl_o.a.address);

        if (arst_n && instruction_access_error)
            $fatal(1, "Instruction fetch denied at PC %08h", `COMPLEX.inst_addr);
        if (arst_n && data_access_error)
            $fatal(1, "Data access denied at %08h", `COMPLEX.data_addr);

        if (arst_n && `DTCM_MEM[0] === 32'h0000_005A) begin
            $display("ROM loop      : %0d cycles (fetched over the bus)", `DTCM_MEM[1]);
            $display("ITCM loop     : %0d cycles (same code, fetched from the ITCM)", `DTCM_MEM[2]);
            $display("RAM array     : %0d cycles (main RAM over the bus)", `DTCM_MEM[3]);
            $display("DTCM array    : %0d cycles (same code on the DTCM)", `DTCM_MEM[4]);
            $display("ITCM fetches that stayed in the core complex: %0d", itcm_fetch_grants);
            if (`DTCM_MEM[2] * 2 > `DTCM_MEM[1])
                $fatal(1, "The ITCM loop is not at least twice as fast as the ROM loop");
            if (`DTCM_MEM[4] >= `DTCM_MEM[3])
                $fatal(1, "The DTCM array code is not faster than main RAM");
            if (itcm_fetch_grants < 100)
                $fatal(1, "Too few instruction fetches were served by the ITCM");
            $display("AURIGA_SOC_TCM_PASS cycles=%0d", cycles);
            $finish;
        end
        if (arst_n && `DTCM_MEM[0][31:8] === 24'hE00000)
            $fatal(1, "TCM firmware failed at step %0d", `DTCM_MEM[0][7:0]);
    end

    initial begin
        #5_000_000;
        $fatal(1, "TCM firmware did not finish: result word %08h", `DTCM_MEM[0]);
    end
endmodule
