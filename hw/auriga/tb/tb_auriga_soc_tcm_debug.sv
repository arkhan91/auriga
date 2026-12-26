// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
`timescale 1ns/1ps

// Debugging the core-local TCMs over JTAG. The boot ROM runs core_smoke (an idle loop); the
// debugger, through system bus access, loads a program into the ITCM and reads it back, fills
// and reads the DTCM, then halts the core, points dpc at the ITCM, single-steps in the ITCM,
// resumes, and reads the word the program wrote into the DTCM. The TCMs are not on the
// fabric, so none of these accesses may leave the core complex on the system bus access host.
//
// Run with +firmware=<core_smoke.mem> +itcm_image=<tcm_prog.mem>.
module tb_auriga_soc_tcm_debug;
    import auriga_soc_map_pkg::*;

    localparam int unsigned TCM_WORDS = 1024;
    localparam int unsigned IMAGE_WORDS = 16;       // the program is far smaller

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
    string firmware_file;
    string image_file;

    always #5 clk = ~clk;

    auriga_soc #(
        .CORE_ITCM_WORDS(TCM_WORDS),
        .CORE_DTCM_WORDS(TCM_WORDS)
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
        .dma_irq_o(),
        .irq_external_o(),
        .irq_software_o()
    );

    `include "jtag_dmi_driver.svh"

    `define COMPLEX u_dut.u_platform.u_core_complex
    `define DTCM_MEM u_dut.u_platform.u_core_complex.gen_dtcm.u_dtcm.u_array.mem
    `define ITCM_MEM u_dut.u_platform.u_core_complex.gen_itcm.u_itcm.u_array.mem

    // No address inside a fitted TCM may leave the core complex on the system bus access host
    // (an address in the 64 KiB window but beyond the fitted 4 KiB does: it is unmapped)
    always @(posedge clk) begin
        if (arst_n && `COMPLEX.sba_tl_o.a_valid &&
            ((`COMPLEX.sba_tl_o.a.address & 32'hFFFF_F000) == 32'h1000_0000 ||
             (`COMPLEX.sba_tl_o.a.address & 32'hFFFF_F000) == 32'h1001_0000))
            $fatal(1, "a TCM address reached the fabric on the SBA host: %08h",
                   `COMPLEX.sba_tl_o.a.address);
        if (arst_n && instruction_access_error)
            $fatal(1, "instruction access error at %08h", `COMPLEX.inst_addr);
        if (arst_n && data_access_error)
            $fatal(1, "data access error at %08h", `COMPLEX.data_addr);
    end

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

    logic [31:0] image [TCM_WORDS];
    logic [31:0] value;
    logic [31:0] dpc;
    int unsigned events_before;
    int unsigned guard;

    initial begin
        if (!$value$plusargs("firmware=%s", firmware_file))
            $fatal(1, "Pass +firmware=<path-to-core_smoke.mem>");
        if (!$value$plusargs("itcm_image=%s", image_file))
            $fatal(1, "Pass +itcm_image=<path-to-tcm_prog.mem>");
        $readmemh(firmware_file, u_dut.u_memory.u_boot_rom.u_rom.gen_rom.u_array.mem);
        $readmemh(image_file, image);

        repeat (5) @(posedge clk);
        @(negedge clk);
        arst_n = 1'b1;
        repeat (4) @(posedge clk);
        jtag_reset();
        select_dmi();
        write_dmi(DMI_DMCONTROL, 32'h0000_0001);

        // ---- The debugger loads the ITCM while the core runs -------------
        for (int word = 0; word < IMAGE_WORDS; word++)
            sba_write32(ITCM_BASE + 32'(word * 4), image[word]);
        for (int word = 0; word < IMAGE_WORDS; word++) begin
            sba_read32(ITCM_BASE + 32'(word * 4), value);
            if (value !== image[word])
                $fatal(1, "ITCM word %0d reads %08h through SBA, expected %08h", word, value, image[word]);
            if (`ITCM_MEM[word] !== image[word])
                $fatal(1, "ITCM array word %0d holds %08h after the SBA load", word, `ITCM_MEM[word]);
        end

        // ---- The DTCM through SBA ---------------------------------------
        for (int word = 0; word < 8; word++)
            sba_write32(DTCM_BASE + 32'(word * 4), 32'hD7C0_0000 + word);
        for (int word = 0; word < 8; word++) begin
            sba_read32(DTCM_BASE + 32'(word * 4), value);
            if (value !== 32'hD7C0_0000 + word)
                $fatal(1, "DTCM word %0d reads %08h through SBA", word, value);
        end

        // ---- A TCM address that is beyond the fitted size is denied -------
        write_dmi(DMI_SBCS, 32'h0014_0000);
        write_dmi(DMI_SBADDRESS0, ITCM_BASE + 32'(TCM_WORDS * 4));
        expect_sberror(3'd2, "SBA read just beyond the ITCM");

        // ---- Halt, point dpc at the ITCM, single-step there ---------------
        write_dmi(DMI_DMCONTROL, 32'h8000_0001);
        wait (debug_halted);
        write_dmi(DMI_DMCONTROL, 32'h0000_0001);
        write_abstract(16'h07B1, ITCM_BASE);                // dpc
        write_abstract(16'h07B0, 32'h0000_0004);            // dcsr.step
        for (int step = 1; step <= 3; step++) begin
            events_before = halt_events;
            write_dmi(DMI_DMCONTROL, 32'h4000_0001);        // resume one instruction
            wait_next_halt(events_before, "single step in the ITCM");
            read_abstract(16'h07B1, dpc);
            if (dpc !== ITCM_BASE + 32'(step * 4))
                $fatal(1, "after step %0d dpc is %08h, expected %08h", step, dpc, ITCM_BASE + step * 4);
        end
        write_abstract(16'h07B0, 32'h0000_0000);

        // ---- Resume: the program runs from the ITCM and writes the DTCM and the GPIO
        write_dmi(DMI_DMCONTROL, 32'h4000_0001);
        guard = 0;
        while (gpio_out !== 32'h0000_0077 && guard < 2000) begin
            @(posedge clk);
            guard++;
        end
        if (gpio_out !== 32'h0000_0077)
            $fatal(1, "the program in the ITCM did not run (GPIO %08h, pc %08h)", gpio_out,
                   `COMPLEX.inst_addr);

        write_dmi(DMI_DMCONTROL, 32'h8000_0001);
        wait (debug_halted);
        write_dmi(DMI_DMCONTROL, 32'h0000_0001);
        sba_read32(DTCM_BASE, value);
        if (value !== 32'hCAFE_1234)
            $fatal(1, "DTCM word 0 reads %08h, the program stored CAFE1234", value);
        read_abstract(16'h07B1, dpc);
        if (dpc[31:16] !== 16'h1000)
            $fatal(1, "dpc %08h is outside the ITCM", dpc);

        $display("AURIGA_SOC_TCM_DEBUG_PASS");
        $finish;
    end

    initial begin
        #200_000_000;
        $fatal(1, "AURIGA_SOC_TCM_DEBUG_FAIL: timeout");
    end
endmodule
