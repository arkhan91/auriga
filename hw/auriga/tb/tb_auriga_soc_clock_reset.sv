// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
`timescale 1ns/1ps

// SoC-level clock and reset test. An external bus host drives the system controller and
// the devices, JTAG drives the debugger, and the core runs the small programs below.
//
//   * WFI stops the core clock and, with nothing else on the bus, the memory clock; a
//     software interrupt, a debug halt and a core soft reset each wake the core;
//   * a disabled or held domain stops its clock and denies accesses instead of hanging,
//     and keeps (clock) or clears (reset) its state;
//   * the DMA can be stopped or reset in the middle of a transfer;
//   * core soft resets during data cache refills leave the fabric working.
//
// Build with -GUSE_DCACHE=1 to run the same checks with the data cache.
module tb_auriga_soc_clock_reset #(
    parameter bit USE_DCACHE = 1'b0
);
    import tlul_pkg::*;
    import auriga_soc_map_pkg::*;

    localparam logic [31:0] REG_STATUS        = SYSCON_BASE + 32'h00;
    localparam logic [31:0] REG_RESET_CTRL    = SYSCON_BASE + 32'h04;
    localparam logic [31:0] REG_CLOCK_CTRL    = SYSCON_BASE + 32'h08;
    localparam logic [31:0] REG_RESET_CAUSE   = SYSCON_BASE + 32'h0C;
    localparam logic [31:0] REG_SW_IRQ        = SYSCON_BASE + 32'h1C;
    localparam logic [31:0] REG_CLOCK_EN      = SYSCON_BASE + 32'h40;
    localparam logic [31:0] REG_RESET_HOLD    = SYSCON_BASE + 32'h44;
    localparam logic [31:0] REG_DOMAIN_STATUS = SYSCON_BASE + 32'h48;

    // Domain register bits
    localparam int unsigned BIT_CORE  = 0;
    localparam int unsigned BIT_DMA   = 2;
    localparam int unsigned BIT_GPIO  = 3;
    localparam int unsigned BIT_TIMER = 4;
    localparam logic [31:0] ALL_ENABLED = 32'h7F;

    logic clk = 1'b0;
    logic arst_n = 1'b0;
    logic tck = 1'b0;
    logic tms = 1'b1;
    logic tdi = 1'b0;
    logic tdo;
    logic debug_halted;
    logic instruction_access_error;
    logic data_access_error;
    logic [31:0] gpio_out;
    logic dma_irq;
    tl_h2d_t host_h2d [1];
    tl_d2h_t host_d2h [1];

    always #5 clk = ~clk;

    auriga_soc #(
        .ENABLE_DCACHE(USE_DCACHE),
        .NUM_EXTERNAL_MASTERS(1)
    ) u_dut (
        .clk_i(clk),
        .arst_ni(arst_n),
        .jtag_tck_i(tck),
        .jtag_tms_i(tms),
        .jtag_tdi_i(tdi),
        .jtag_trst_ni(arst_n),
        .jtag_tdo_o(tdo),
        .jtag_tdo_oe_o(),
        .debug_halted_o(debug_halted),
        .system_reset_ni_o(),
        .core_reset_ni_o(),
        .peripheral_reset_ni_o(),
        .peripheral_clock_enable_o(),
        .instruction_access_error_o(instruction_access_error),
        .data_access_error_o(data_access_error),
        .gpio_out_o(gpio_out),
        .gpio_altfunc_o(),
        .uart_rx_i(1'b1),
        .uart_tx_o(),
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
        .dma_irq_o(dma_irq),
        .irq_external_o(),
        .irq_software_o(),
        .external_host_i(host_h2d),
        .external_host_o(host_d2h)
    );

    `include "jtag_dmi_driver.svh"

    int unsigned core_edges = 0;
    int unsigned memory_edges = 0;
    int unsigned gpio_edges = 0;
    always @(posedge u_dut.u_platform.core_clk) core_edges++;
    always @(posedge u_dut.domain_clk[0]) memory_edges++;
    always @(posedge u_dut.domain_clk[2]) gpio_edges++;

    always @(posedge clk) begin
        if (arst_n && (instruction_access_error || data_access_error))
            $fatal(1, "The core's bus access was denied (pc %08h)",
                   u_dut.u_platform.u_core_complex.u_core.pc_fetch);
    end

    // ------------------------------------------------------------------
    // External bus host
    // ------------------------------------------------------------------
    task automatic access(input logic [2:0] opcode, input logic [31:0] address,
                          input logic [31:0] data, output logic denied,
                          output logic [31:0] read_data);
        int unsigned waited;
        @(negedge clk);
        host_h2d[0] = '0;
        host_h2d[0].a_valid = 1'b1;
        host_h2d[0].a.opcode = opcode;
        host_h2d[0].a.size = 2'd2;
        host_h2d[0].a.mask = 4'b1111;
        host_h2d[0].a.address = address;
        host_h2d[0].a.data = data;
        waited = 0;
        forever begin
            #4;
            if (host_d2h[0].a_ready) break;
            @(negedge clk);
            if (++waited > 500) $fatal(1, "Request to %08h was never accepted", address);
        end
        @(negedge clk);
        host_h2d[0].a_valid = 1'b0;
        host_h2d[0].d_ready = 1'b1;
        waited = 0;
        forever begin
            #4;
            if (host_d2h[0].d_valid) break;
            @(negedge clk);
            if (++waited > 500) $fatal(1, "Request to %08h was never answered", address);
        end
        denied = host_d2h[0].d.denied;
        read_data = host_d2h[0].d.data;
        @(negedge clk);
        host_h2d[0].d_ready = 1'b0;
    endtask

    task automatic write32(input logic [31:0] address, input logic [31:0] value);
        logic denied;
        logic [31:0] ignored;
        access(TL_A_PUT_FULL, address, value, denied, ignored);
        if (denied) $fatal(1, "Write of %08h was denied", address);
    endtask

    task automatic read32(input logic [31:0] address, output logic [31:0] value);
        logic denied;
        access(TL_A_GET, address, '0, denied, value);
        if (denied) $fatal(1, "Read of %08h was denied", address);
    endtask

    task automatic expect_read(input logic [31:0] address, input logic [31:0] expected,
                               input string what);
        logic [31:0] value;
        read32(address, value);
        if (value !== expected)
            $fatal(1, "%s: %08h read %08h, expected %08h", what, address, value, expected);
    endtask

    task automatic expect_denied(input logic [31:0] address, input string what);
        logic denied;
        logic [31:0] value;
        access(TL_A_GET, address, '0, denied, value);
        if (!denied) $fatal(1, "%s: read of %08h was not denied", what, address);
        access(TL_A_PUT_FULL, address, 32'hFFFF_FFFF, denied, value);
        if (!denied) $fatal(1, "%s: write of %08h was not denied", what, address);
    endtask

    // ------------------------------------------------------------------
    // Core programs, written into the boot ROM
    // ------------------------------------------------------------------
    task automatic rom(input int unsigned word, input logic [31:0] instruction);
        u_dut.u_memory.u_boot_rom.u_rom.gen_rom.u_array.mem[word] = instruction;
    endtask

    // Count wake-ups on the GPIO: sleep with only the software interrupt enabled and
    // mstatus.MIE clear, then count, publish, clear the interrupt and sleep again.
    task automatic load_sleeper;
        rom(0, 32'h3044_6073);   // 00: csrsi mie, 8            (MSIE)
        rom(1, 32'h4000_00B7);   // 04: lui   x1, 0x40000       (GPIO)
        rom(2, 32'hF000_0137);   // 08: lui   x2, 0xF0000       (system controller)
        rom(3, 32'h1050_0073);   // 0C: wfi
        rom(4, 32'h0011_8193);   // 10: addi  x3, x3, 1
        rom(5, 32'h0030_A023);   // 14: sw    x3, 0(x1)
        rom(6, 32'h0001_2E23);   // 18: sw    x0, 28(x2)        (SW_IRQ = 0)
        rom(7, 32'hFF1F_F06F);   // 1C: j     0x0C
    endtask

    // Load forever from two addresses that evict each other from the data cache.
    task automatic load_cache_thrasher;
        rom(0, 32'h0000_1237);   // 00: lui   x4, 0x1           (main RAM)
        rom(1, 32'h0002_2283);   // 04: lw    x5, 0(x4)
        rom(2, 32'h1002_2283);   // 08: lw    x5, 256(x4)
        rom(3, 32'hFF9F_F06F);   // 0C: j     0x04
    endtask

    // Take the software interrupt that ends a WFI: publish mepc, then the marker.
    task automatic load_trap_on_wake;
        rom(0, 32'h4000_00B7);   // 00: lui   x1, 0x40000
        rom(1, 32'hF000_0137);   // 04: lui   x2, 0xF0000
        rom(2, 32'h0400_0313);   // 08: li    x6, 0x40
        rom(3, 32'h3053_1073);   // 0C: csrw  mtvec, x6
        rom(4, 32'h3044_6073);   // 10: csrsi mie, 8
        rom(5, 32'h3004_6073);   // 14: csrsi mstatus, 8        (MIE)
        rom(6, 32'h1050_0073);   // 18: wfi
        rom(7, 32'h0550_0393);   // 1C: li    x7, 0x55
        rom(8, 32'h0070_A023);   // 20: sw    x7, 0(x1)
        rom(9, 32'h0000_006F);   // 24: j     .
        rom(16, 32'h3410_2473);  // 40: csrr  x8, mepc
        rom(17, 32'h0080_A023);  // 44: sw    x8, 0(x1)
        rom(18, 32'h0001_2E23);  // 48: sw    x0, 28(x2)
        rom(19, 32'h3020_0073);  // 4C: mret
    endtask

    // ------------------------------------------------------------------
    task automatic wait_core_asleep(input string what);
        int unsigned waited;
        waited = 0;
        while (u_dut.u_platform.core_sleep !== 1'b1) begin
            @(negedge clk);
            if (++waited > 500) $fatal(1, "%s: the core did not go to sleep", what);
        end
    endtask

    task automatic wait_gpio(input logic [31:0] expected, input string what);
        int unsigned waited;
        waited = 0;
        while (gpio_out !== expected) begin
            @(negedge clk);
            if (++waited > 2000)
                $fatal(1, "%s: GPIO is %08h, expected %08h", what, gpio_out, expected);
        end
    endtask

    task automatic wake_core(input logic [31:0] expected_gpio, input string what);
        write32(REG_SW_IRQ, 32'h1);
        wait_gpio(expected_gpio, what);
        wait_core_asleep(what);
    endtask

    task automatic core_soft_reset;
        write32(REG_RESET_CTRL, 32'h1);
        repeat (6) @(negedge clk);
    endtask

    // Fill the DMA source, clear the destination and start a copy.
    localparam int unsigned DMA_WORDS = 64;
    localparam logic [31:0] DMA_SRC_ADDR = MAIN_RAM_BASE + 32'h400;
    localparam logic [31:0] DMA_DST_ADDR = MAIN_RAM_BASE + 32'h800;

    task automatic start_dma;
        for (int i = 0; i < DMA_WORDS; i++) begin
            write32(DMA_SRC_ADDR + 32'(i * 4), 32'hD0A0_0000 + i);
            write32(DMA_DST_ADDR + 32'(i * 4), 32'h0);
        end
        write32(DMA_CTRL_BASE + 32'h00, DMA_SRC_ADDR);
        write32(DMA_CTRL_BASE + 32'h04, DMA_DST_ADDR);
        write32(DMA_CTRL_BASE + 32'h08, 32'(DMA_WORDS * 4));
        write32(DMA_CTRL_BASE + 32'h0C, 32'h3);            // start, interrupt enabled
    endtask

    logic [31:0] value;
    logic [31:0] value2;
    int unsigned core_before;
    int unsigned memory_before;
    int unsigned gpio_before;

    initial begin
        host_h2d[0] = '0;
        load_sleeper();
        repeat (4) @(posedge clk);
        @(negedge clk);
        arst_n = 1'b1;

        // ---- WFI stops the core clock; an idle memory has no clock either ----
        wait_core_asleep("boot");
        repeat (20) @(negedge clk);
        core_before = core_edges;
        memory_before = memory_edges;
        repeat (50) @(negedge clk);
        if (core_edges != core_before)
            $fatal(1, "The core clock ran %0d edges while asleep", core_edges - core_before);
        if (memory_edges != memory_before)
            $fatal(1, "The idle memory was clocked %0d times", memory_edges - memory_before);
        read32(REG_STATUS, value);
        if (!value[6]) $fatal(1, "STATUS does not show the sleeping core: %08h", value);
        read32(REG_DOMAIN_STATUS, value);
        if (value[BIT_CORE] || !value[BIT_GPIO])
            $fatal(1, "Wrong domain status while asleep: %08h", value);

        // The memory wakes for a bus access, which leaves the core asleep.
        core_before = core_edges;
        write32(MAIN_RAM_BASE + 32'h10, 32'h1234_ABCD);
        expect_read(MAIN_RAM_BASE + 32'h10, 32'h1234_ABCD, "access to the gated RAM");
        write32(TCM_BASE, 32'h5566_7788);
        expect_read(TCM_BASE, 32'h5566_7788, "access to the gated TCM");
        if (core_edges != core_before)
            $fatal(1, "Memory traffic woke the core");

        wake_core(32'd1, "first software interrupt");
        wake_core(32'd2, "second software interrupt");

        // ---- a debugger can halt the sleeping core ----
        jtag_reset();
        select_dmi();
        write_dmi(DMI_DMCONTROL, 32'h8000_0001);
        repeat (20) @(negedge clk);
        if (!debug_halted) $fatal(1, "The sleeping core did not halt");
        core_before = core_edges;
        repeat (5) @(negedge clk);
        if (core_edges == core_before) $fatal(1, "The halted core has no clock");
        read_abstract(16'h07B1, value);
        if (value < 32'h10 || value > 32'h1C)
            $fatal(1, "Halted outside the code after the WFI: dpc %08h", value);
        write_dmi(DMI_DMCONTROL, 32'h4000_0001);
        wait_gpio(32'd3, "resume after halting in WFI");
        wait_core_asleep("resume after halting in WFI");

        // ---- a core soft reset restarts the sleeping core ----
        write32(REG_RESET_CAUSE, 32'h3);
        core_before = core_edges;
        core_soft_reset();
        if (core_edges == core_before) $fatal(1, "The core was not clocked for its reset");
        wait_core_asleep("after a core soft reset");
        expect_read(REG_RESET_CAUSE, 32'h2, "reset cause");
        write32(GPIO_BASE, 32'h0);
        write32(REG_SW_IRQ, 32'h1);
        repeat (40) @(negedge clk);
        if (gpio_out === 32'h0) $fatal(1, "The core did not run after its reset");
        wait_core_asleep("after the reset and wake");

        // ---- a disabled domain keeps its state, denies accesses and has no clock ----
        write32(GPIO_BASE, 32'h0000_00A5);
        write32(REG_CLOCK_EN, ALL_ENABLED & ~(32'h1 << BIT_GPIO));
        repeat (4) @(negedge clk);
        gpio_before = gpio_edges;
        expect_denied(GPIO_BASE, "clock-gated GPIO");
        if (gpio_edges != gpio_before) $fatal(1, "The disabled GPIO was clocked");
        if (gpio_out !== 32'h0000_00A5) $fatal(1, "The gated GPIO lost its output");
        write32(REG_CLOCK_EN, ALL_ENABLED);
        expect_read(GPIO_BASE, 32'h0000_00A5, "GPIO after re-enabling");

        write32(REG_RESET_HOLD, 32'h1 << BIT_GPIO);
        repeat (2) @(negedge clk);
        if (gpio_out !== 32'h0) $fatal(1, "The reset hold did not reset the GPIO");
        expect_denied(GPIO_BASE, "GPIO held in reset");
        read32(REG_DOMAIN_STATUS, value);
        if (!value[16 + BIT_GPIO]) $fatal(1, "Status misses the GPIO reset: %08h", value);
        write32(REG_RESET_HOLD, 32'h0);
        expect_read(GPIO_BASE, 32'h0, "GPIO after its reset");

        // The timer stops counting while its clock is off.
        write32(TIMER_BASE + 32'h04, 32'hFFFF_FFFF);
        write32(TIMER_BASE + 32'h08, 32'h1);
        write32(REG_CLOCK_EN, ALL_ENABLED & ~(32'h1 << BIT_TIMER));
        repeat (4) @(negedge clk);
        value = u_dut.u_peripherals.u_timer.timer_count_q;
        repeat (200) @(negedge clk);
        if (u_dut.u_peripherals.u_timer.timer_count_q !== value)
            $fatal(1, "The gated timer kept counting");
        write32(REG_CLOCK_EN, ALL_ENABLED);
        read32(TIMER_BASE, value2);
        if (value2 <= value || value2 > value + 20)
            $fatal(1, "The timer did not resume: %0d then %0d", value, value2);

        // CLOCK_CTRL still disables all four peripherals, and only those.
        write32(REG_CLOCK_CTRL, 32'h0);
        expect_denied(GPIO_BASE, "CLOCK_CTRL (GPIO)");
        expect_denied(TIMER_BASE, "CLOCK_CTRL (timer)");
        expect_denied(UART_BASE, "CLOCK_CTRL (UART)");
        expect_denied(SPI_BASE, "CLOCK_CTRL (SPI)");
        read32(DMA_CTRL_BASE + 32'h10, value);
        write32(REG_CLOCK_CTRL, 32'h1);

        // ---- the DMA can be stopped mid-transfer and continues ----
        start_dma();
        repeat (40) @(negedge clk);
        write32(REG_CLOCK_EN, ALL_ENABLED & ~(32'h1 << BIT_DMA));
        repeat (10) @(negedge clk);
        value = u_dut.u_dma.words_remaining_q;
        if (value == 0 || value == DMA_WORDS)
            $fatal(1, "The DMA was not stopped mid-transfer (%0d left)", value);
        repeat (200) @(negedge clk);
        if (u_dut.u_dma.words_remaining_q !== value)
            $fatal(1, "The disabled DMA kept copying");
        expect_denied(DMA_CTRL_BASE + 32'h10, "clock-gated DMA");
        expect_read(DMA_DST_ADDR, 32'hD0A0_0000, "RAM while the DMA is stopped");
        write32(REG_CLOCK_EN, ALL_ENABLED);
        repeat (1000) @(negedge clk);
        expect_read(DMA_CTRL_BASE + 32'h10, 32'h2, "DMA status after resuming");
        for (int i = 0; i < DMA_WORDS; i++)
            expect_read(DMA_DST_ADDR + 32'(i * 4), 32'hD0A0_0000 + i, "DMA copy");

        // ---- and reset mid-transfer, at any point of a word, without losing the bus ----
        for (int offset = 0; offset < 12; offset++) begin
            start_dma();
            repeat (20 + offset) @(negedge clk);
            write32(REG_RESET_HOLD, 32'h1 << BIT_DMA);
            repeat (6) @(negedge clk);
            read32(REG_DOMAIN_STATUS, value);
            if (!value[16 + BIT_DMA]) $fatal(1, "The DMA reset was never taken");
            if (dma_irq) $fatal(1, "A DMA held in reset raised its interrupt");
            read32(DMA_SRC_ADDR, value);
            read32(DMA_DST_ADDR, value);
            write32(REG_RESET_HOLD, 32'h0);
            expect_read(DMA_CTRL_BASE + 32'h10, 32'h0, "DMA status after its reset");
        end

        // ---- core soft resets during data cache refills ----
        load_cache_thrasher();
        core_soft_reset();
        for (int offset = 0; offset < 24; offset++) begin
            repeat (30 + offset) @(negedge clk);
            core_soft_reset();
            write32(MAIN_RAM_BASE, 32'(offset));
            expect_read(MAIN_RAM_BASE, 32'(offset), "RAM after a core reset");
        end

        // ---- WFI with mstatus.MIE set: the trap returns after the WFI ----
        load_trap_on_wake();
        core_soft_reset();
        wait_core_asleep("before the interrupt");
        write32(REG_SW_IRQ, 32'h1);
        wait_gpio(32'h0000_001C, "mepc of the interrupt that ended the WFI");
        wait_gpio(32'h0000_0055, "return from the handler");

        $display("PASS: Auriga SoC clock and reset (data cache %0d)", USE_DCACHE);
        $finish;
    end

    initial begin
        #2000000;
        $fatal(1, "SoC clock and reset test timed out (pc %08h)",
               u_dut.u_platform.u_core_complex.u_core.pc_fetch);
    end
endmodule : tb_auriga_soc_clock_reset
