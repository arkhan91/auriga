// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
`timescale 1ns/1ps

module tb_auriga_soc_smoke;
    import tlul_pkg::*;

    localparam int unsigned RAM_WORDS = 4096;
    localparam int unsigned DATA_WORD_INDEX = 'h1000 >> 2;
    localparam logic [31:0] EXPECTED_RESULT = 32'h0000_005a;

    logic clk = 1'b0;
    logic arst_n = 1'b0;
    logic system_reset_n;
    logic core_reset_n;
    logic peripheral_reset_n;
    logic peripheral_clock_enable;
    logic instruction_access_error;
    logic data_access_error;
    logic [31:0] device_base [1];
    logic [31:0] device_mask [1];
    tl_h2d_t dma_host_i [1];
    tl_d2h_t dma_host_o [1];
    tl_h2d_t device_host_o [1];
    tl_d2h_t device_host_i [1];
    logic [3:0] irq_source = 4'b0000;
    string firmware_file;

    always #5 clk = ~clk;

    auriga_tlul_soc #(
        .NUM_DMA_MASTERS(0),
        .NUM_DEVICES(1),
        .NUM_IRQ_SOURCES(4)
    ) u_soc (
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
        .core_reset_ni_o(core_reset_n),
        .peripheral_reset_ni_o(peripheral_reset_n),
        .peripheral_clock_enable_o(peripheral_clock_enable),
        .domain_busy_i(1'b0),
        .domain_active_i(1'b0),
        .domain_clk_o(),
        .domain_reset_no(),
        .domain_isolate_o(),
        .instruction_access_error_o(instruction_access_error),
        .data_access_error_o(data_access_error),
        .irq_source_i(irq_source),
        .irq_timer_i(1'b0),
        .irq_external_o(),
        .irq_software_o(),
        .device_base_i(device_base),
        .device_mask_i(device_mask),
        .dma_host_i(dma_host_i),
        .dma_host_o(dma_host_o),
        .device_host_o(device_host_o),
        .device_host_i(device_host_i)
    );

    tlul_ram #(
        .DEPTH(RAM_WORDS),
        .BASE_ADDR(32'h0000_0000)
    ) u_ram (
        .clk_i(clk),
        .arst_ni(system_reset_n),
        .host_i(device_host_o[0]),
        .device_o(device_host_i[0])
    );

    initial begin
        device_base[0] = 32'h0000_0000;
        device_mask[0] = 32'hFFFF_C000;
        dma_host_i[0] = '0;

        if (!$value$plusargs("firmware=%s", firmware_file))
            $fatal(1, "Pass +firmware=<path-to-core_smoke.mem>");
        $readmemh(firmware_file, u_ram.gen_ram.u_array.mem);

        repeat (5) @(posedge clk);
        if (system_reset_n)
            $fatal(1, "SoC system reset released while external reset was asserted");
        @(negedge clk);
        arst_n = 1'b1;
        repeat (2) @(posedge clk);
        #1;
        if (!system_reset_n)
            $fatal(1, "SoC system reset did not release after two clock edges");
    end

    always @(posedge clk) begin
        if (arst_n && instruction_access_error)
            $fatal(1, "SoC firmware instruction fetch was denied at PC %08h (A %08h)",
                   u_soc.u_core_complex.inst_addr,
                   device_host_o[0].a.address);
        if (arst_n && data_access_error)
            $fatal(1, "SoC firmware data access was denied");

        if (arst_n && device_host_o[0].a_valid &&
            device_host_i[0].a_ready &&
            device_host_o[0].a.opcode != TL_A_GET &&
            device_host_o[0].a.address == 32'h0000_1000) begin
            if (device_host_o[0].a.data != EXPECTED_RESULT)
                $fatal(1, "Firmware stored %08h instead of %08h",
                       device_host_o[0].a.data, EXPECTED_RESULT);
            #1;
            if (u_ram.gen_ram.u_array.mem[DATA_WORD_INDEX] !== EXPECTED_RESULT)
                $fatal(1, "SoC RAM did not retain the firmware result");
            $display("AURIGA_PLATFORM_SMOKE_PASS");
            $finish;
        end
    end

    initial begin
        #2000000;
        $fatal(1, "Auriga SoC smoke test timed out");
    end
endmodule
