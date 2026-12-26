// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
`timescale 1ns/1ps

// SoC-level debug test: the complete auriga_soc driven through its JTAG pins while it
// runs the smoke firmware. It checks that a debugger can reach every part of the SoC:
//
//   * system bus access to the system controller and a peripheral, with the core running
//     and halted, and a denied access reported through sberror and the debug monitor;
//   * halt, resume, single-step and CSR access on the core;
//   * the per-host and per-device link monitors, sticky error flags and the retirement
//     history held by the debug monitor.
//
// Run with +firmware=<soc_smoke.mem>.
module tb_auriga_soc_debug;
    import auriga_soc_map_pkg::*;

    localparam logic [31:0] MON_STATUS        = SYSCON_BASE + 32'h028;
    localparam logic [31:0] MON_CORE          = SYSCON_BASE + 32'h02C;
    localparam logic [31:0] MON_CTRL          = SYSCON_BASE + 32'h030;
    localparam logic [31:0] MON_HOST_BASE     = SYSCON_BASE + 32'h100;
    localparam logic [31:0] MON_DEVICE_BASE   = SYSCON_BASE + 32'h300;
    localparam logic [31:0] MON_TRACE_STATUS  = SYSCON_BASE + 32'h504;
    localparam logic [31:0] MON_TRACE_TOTAL   = SYSCON_BASE + 32'h508;
    localparam logic [31:0] MON_TRACE_ENTRY   = SYSCON_BASE + 32'h510;
    localparam int unsigned TRACE_DEPTH       = 8;
    localparam int unsigned DEBUG_HOST        = HOST_DEBUG_SBA;
    localparam int unsigned GPIO_SLOT         = NUM_INTERNAL_DEVICES + GPIO_INDEX;
    localparam logic [31:0] UNMAPPED_ADDRESS  = 32'h7000_0000;

    logic clk = 1'b0;
    logic arst_n = 1'b0;
    logic tck = 1'b0;
    logic tms = 1'b1;
    logic tdi = 1'b0;
    logic tdo;
    logic tdo_oe;
    logic debug_halted;
    logic instruction_access_error;
    logic data_access_error;
    logic [31:0] gpio_out;
    logic timer_irq, uart_tx_irq, spi_irq, dma_irq;
    string firmware_file;

    always #5 clk = ~clk;

    auriga_soc #(
        .TRACE_DEPTH(TRACE_DEPTH)
    ) u_dut (
        .clk_i(clk),
        .arst_ni(arst_n),
        .jtag_tck_i(tck),
        .jtag_tms_i(tms),
        .jtag_tdi_i(tdi),
        .jtag_trst_ni(arst_n),
        .jtag_tdo_o(tdo),
        .jtag_tdo_oe_o(tdo_oe),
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
        .uart_tx_irq_o(uart_tx_irq),
        .uart_rx_irq_o(),
        .timer_irq_o(timer_irq),
        .pwm_o(),
        .spi_irq_o(spi_irq),
        .dma_irq_o(dma_irq),
        .irq_external_o(),
        .irq_software_o()
    );

    `include "jtag_dmi_driver.svh"

    int unsigned halt_events = 0;
    always @(posedge debug_halted) halt_events++;

    task automatic wait_next_halt(input int unsigned events_before, input string what);
        int unsigned guard;
        begin
            guard = 0;
            while ((halt_events == events_before || !debug_halted) && guard < 4000) begin
                @(posedge clk);
                guard++;
            end
            if (halt_events == events_before || !debug_halted)
                $fatal(1, "%s: the core did not halt again", what);
            repeat (4) @(posedge clk);
        end
    endtask

    // Monitor register readers
    task automatic host_reg(input int unsigned host, input int unsigned word,
                            output logic [31:0] value);
        sba_read32(MON_HOST_BASE + 32'(host * 32 + word * 4), value);
    endtask

    task automatic device_reg(input int unsigned device, input int unsigned word,
                              output logic [31:0] value);
        sba_read32(MON_DEVICE_BASE + 32'(device * 32 + word * 4), value);
    endtask

    logic [31:0] value;
    logic [31:0] value2;
    logic [31:0] saved_gpio;
    logic [31:0] accesses_before;
    logic [31:0] total_before;
    logic [31:0] dpc_before;
    int unsigned events_before;
    int unsigned run_guard;

    initial begin
        if (!$value$plusargs("firmware=%s", firmware_file))
            $fatal(1, "Pass +firmware=<path-to-soc_smoke.mem>");
        $readmemh(firmware_file, u_dut.u_memory.u_boot_rom.u_rom.gen_rom.u_array.mem);

        repeat (5) @(posedge clk);
        @(negedge clk);
        arst_n = 1'b1;
        repeat (4) @(posedge clk);
        jtag_reset();
        select_dmi();
        write_dmi(DMI_DMCONTROL, 32'h0000_0001);

        // ---- System bus access while the core runs ---------------------
        sba_read32(SYSCON_BASE + 32'h10, value);
        if (value !== 32'h4155_5247)
            $fatal(1, "SBA read of SOC_ID returned %08h", value);
        sba_read32(SYSCON_BASE + 32'h18, value);
        if (value !== {12'b0, 4'd1, 4'(NUM_INTERNAL_DEVICES + NUM_DEVICES), 4'(NUM_HOSTS), 8'(NUM_IRQ_SOURCES)})
            $fatal(1, "SOC_CONFIG reads %08h", value);
        sba_read32(MON_TRACE_STATUS, value);
        if (value[16] !== 1'b1 || value[14:8] !== 7'(TRACE_DEPTH))
            $fatal(1, "TRACE_STATUS reads %08h", value);

        // ---- Halt, then inspect the history -----------------------------
        write_dmi(DMI_DMCONTROL, 32'h8000_0001);
        wait (debug_halted);
        write_dmi(DMI_DMCONTROL, 32'h0000_0001);
        expect_dmi(DMI_DMSTATUS, 32'h0000_0382, "dmstatus after halt");
        sba_read32(SYSCON_BASE, value);
        if (!value[4])
            $fatal(1, "SYSCON STATUS does not show the debug halt: %08h", value);

        sba_read32(MON_TRACE_STATUS, value);
        if (value[6:0] !== 7'(TRACE_DEPTH))
            $fatal(1, "The history holds %0d entries, expected %0d", value[6:0], TRACE_DEPTH);
        for (int entry = 0; entry < TRACE_DEPTH; entry++) begin
            sba_read32(MON_TRACE_ENTRY + 32'(entry * 16), value);        // PC
            sba_read32(MON_TRACE_ENTRY + 32'(entry * 16) + 4, value2);   // INSN
            if (value[1:0] !== 2'b00 || value[31:12] !== 20'b0)
                $fatal(1, "History entry %0d has pc %08h outside the boot ROM", entry, value);
            if (value2 !== u_dut.u_memory.u_boot_rom.u_rom.gen_rom.u_array.mem[value[11:2]])
                $fatal(1, "History entry %0d: insn %08h differs from the ROM word at %08h",
                       entry, value2, value);
        end

        // ---- Core registers and CSRs ------------------------------------
        read_abstract(16'h0301, value);
        if (value[31:30] !== 2'b01)
            $fatal(1, "misa reads %08h", value);
        read_abstract(16'h0B00, value);
        if (value === 32'h0)
            $fatal(1, "mcycle did not count");
        read_abstract(16'h07B1, dpc_before);

        // ---- Single step shows up in the history ------------------------
        sba_read32(MON_TRACE_TOTAL, total_before);
        write_abstract(16'h07B0, 32'h0000_0004);
        events_before = halt_events;
        write_dmi(DMI_DMCONTROL, 32'h4000_0001);
        wait_next_halt(events_before, "single step");
        sba_read32(MON_TRACE_TOTAL, value);
        if (value !== total_before + 1)
            $fatal(1, "One step recorded %0d instructions", value - total_before);
        sba_read32(MON_TRACE_ENTRY, value);
        if (value !== dpc_before)
            $fatal(1, "The stepped instruction was at %08h, history says %08h", dpc_before, value);
        write_abstract(16'h07B0, 32'h0000_0000);

        // ---- A peripheral through system bus access ---------------------
        sba_read32(GPIO_BASE, saved_gpio);
        device_reg(GPIO_SLOT, 2, accesses_before);
        sba_write32(GPIO_BASE, 32'h0000_00A5);
        #1;
        if (gpio_out !== 32'h0000_00A5)
            $fatal(1, "GPIO output is %08h after the SBA write", gpio_out);
        device_reg(GPIO_SLOT, 2, value);
        if (value !== accesses_before + 1)
            $fatal(1, "GPIO monitor counted %0d accesses", value - accesses_before);
        device_reg(GPIO_SLOT, 0, value);
        if (value !== GPIO_BASE)
            $fatal(1, "GPIO monitor last address %08h", value);
        device_reg(GPIO_SLOT, 1, value);
        if (value[0] !== 1'b1 || value[8] !== 1'b0 || value[7:4] !== 4'(DEBUG_HOST))
            $fatal(1, "GPIO monitor last info %08h", value);
        sba_write32(GPIO_BASE, saved_gpio);

        // ---- A denied access is reported everywhere ----------------------
        sba_read32(MON_STATUS, value);
        if (value !== 32'h0)
            $fatal(1, "Error flags set before any error: %08h", value);
        write_dmi(DMI_SBCS, 32'h0014_0000);
        write_dmi(DMI_SBADDRESS0, UNMAPPED_ADDRESS);
        expect_sberror(3'd2, "SBA read of an unmapped address");
        sba_read32(MON_STATUS, value);
        if (value !== (32'h1 << DEBUG_HOST))
            $fatal(1, "DEBUG_STATUS after a denied SBA access: %08h", value);
        host_reg(DEBUG_HOST, 3, value);
        if (value !== 32'd1)
            $fatal(1, "SBA host error count %0d", value);
        host_reg(DEBUG_HOST, 4, value);
        if (value !== UNMAPPED_ADDRESS)
            $fatal(1, "SBA host error address %08h", value);
        host_reg(DEBUG_HOST, 5, value);
        if (value[8] !== 1'b1 || value[0] !== 1'b0)
            $fatal(1, "SBA host error info %08h", value);
        sba_write32(MON_STATUS, 32'h1 << DEBUG_HOST);
        sba_read32(MON_STATUS, value);
        if (value !== 32'h0)
            $fatal(1, "DEBUG_STATUS did not clear: %08h", value);
        sba_write32(MON_CTRL, 32'h1);
        host_reg(DEBUG_HOST, 3, value);
        if (value !== 32'd0)
            $fatal(1, "Monitor clear left an error count of %0d", value);
        sba_read32(MON_CORE, value);
        if (value !== 32'h0)
            $fatal(1, "Core error flags set: %08h", value);

        // The monitor rejects unmapped and read-only offsets.
        write_dmi(DMI_SBCS, 32'h0014_0000);
        write_dmi(DMI_SBADDRESS0, SYSCON_BASE + 32'h34);
        expect_sberror(3'd2, "SBA read of an unmapped monitor offset");

        // ---- Resume: the firmware still completes ------------------------
        write_dmi(DMI_DMCONTROL, 32'h4000_0001);
        run_guard = 0;
        while (!(u_dut.u_memory.u_main_ram.gen_ram.u_array.mem[0] === 32'h0000_005A &&
                 gpio_out === 32'h0000_005A && timer_irq && uart_tx_irq && spi_irq && dma_irq &&
                 u_dut.u_memory.u_tcm.u_tcm.gen_ram.u_array.mem[0] === 32'h0000_005A) &&
               run_guard < 400000) begin
            @(posedge clk);
            run_guard++;
        end
        if (run_guard >= 400000)
            $fatal(1, "Firmware did not complete after the debug session");

        // ---- Software core reset while the core is fetching --------------
        // The reset may hit a request that is in flight in the fabric. The core must restart
        // and the fabric must not hang: clear the firmware result, reset the core through
        // the system controller, and wait for the firmware to write it again.
        for (int attempt = 0; attempt < 5; attempt++) begin
            sba_write32(MAIN_RAM_BASE, 32'h0);
            repeat (attempt * 7) @(posedge clk);
            sba_write32(SYSCON_BASE + 32'h04, 32'h1);
            run_guard = 0;
            while (u_dut.u_memory.u_main_ram.gen_ram.u_array.mem[0] !== 32'h0000_005A &&
                   run_guard < 100000) begin
                @(posedge clk);
                run_guard++;
            end
            if (run_guard >= 100000)
                $fatal(1, "The core did not restart after software reset %0d", attempt);
        end
        sba_read32(SYSCON_BASE + 32'h0C, value);
        if (!value[1])
            $fatal(1, "RESET_CAUSE does not show the software reset: %08h", value);

        $display("AURIGA_SOC_DEBUG_PASS");
        $finish;
    end

    always @(posedge clk) begin
        if (arst_n && instruction_access_error)
            $fatal(1, "Instruction fetch denied during the debug session");
        if (arst_n && data_access_error)
            $fatal(1, "Core data access denied during the debug session");
    end

    initial begin
        #20000000;
        $fatal(1, "SoC debug test timed out");
    end
endmodule
