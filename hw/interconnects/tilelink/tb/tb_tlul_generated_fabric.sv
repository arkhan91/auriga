// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
`timescale 1ns/1ps

module tb_tlul_generated_fabric;
    import tlul_pkg::*;

    logic clk = 1'b0;
    logic rst_n = 1'b1;
    tl_h2d_t master_cpu_instruction_tl_i;
    tl_d2h_t master_cpu_instruction_tl_o;
    tl_h2d_t master_cpu_data_tl_i;
    tl_d2h_t master_cpu_data_tl_o;
    tl_h2d_t master_dma_tl_i;
    tl_d2h_t master_dma_tl_o;
    tl_h2d_t device_boot_rom_tl_o;
    tl_d2h_t device_boot_rom_tl_i;
    tl_h2d_t device_main_ram_tl_o;
    tl_d2h_t device_main_ram_tl_i;
    tl_h2d_t device_gpio_tl_o;
    tl_d2h_t device_gpio_tl_i;
    tl_h2d_t device_timer_tl_o;
    tl_d2h_t device_timer_tl_i;
    tl_h2d_t device_dma_regs_tl_o;
    tl_d2h_t device_dma_regs_tl_i;
    tl_h2d_t dma_host;
    tl_d2h_t dma_device;
    logic dma_irq;
    tl_d_chan_t response;
    logic [31:0] readback;

    always #5 clk = ~clk;

    auriga_custom_tlul_fabric u_fabric (
        .clk_i(clk),
        .arst_ni(rst_n),
        .master_cpu_instruction_tl_i(master_cpu_instruction_tl_i),
        .master_cpu_instruction_tl_o(master_cpu_instruction_tl_o),
        .master_cpu_data_tl_i(master_cpu_data_tl_i),
        .master_cpu_data_tl_o(master_cpu_data_tl_o),
        .master_dma_tl_i(master_dma_tl_i),
        .master_dma_tl_o(master_dma_tl_o),
        .device_boot_rom_tl_o(device_boot_rom_tl_o),
        .device_boot_rom_tl_i(device_boot_rom_tl_i),
        .device_main_ram_tl_o(device_main_ram_tl_o),
        .device_main_ram_tl_i(device_main_ram_tl_i),
        .device_gpio_tl_o(device_gpio_tl_o),
        .device_gpio_tl_i(device_gpio_tl_i),
        .device_timer_tl_o(device_timer_tl_o),
        .device_timer_tl_i(device_timer_tl_i),
        .device_dma_regs_tl_o(device_dma_regs_tl_o),
        .device_dma_regs_tl_i(device_dma_regs_tl_i)
    );

    tlul_ram #(.DEPTH(16384), .BASE_ADDR(32'h1000_0000)) u_main_ram (
        .clk_i(clk),
        .arst_ni(rst_n),
        .host_i(device_main_ram_tl_o),
        .device_o(device_main_ram_tl_i)
    );

    tlul_dma u_dma (
        .clk_i(clk),
        .arst_ni(rst_n),
        .control_host_i(device_dma_regs_tl_o),
        .control_device_o(device_dma_regs_tl_i),
        .dma_host_o(dma_host),
        .dma_device_i(dma_device),
        .irq_o(dma_irq)
    );

    assign master_dma_tl_i = dma_host;
    assign dma_device = master_dma_tl_o;

    task automatic cpu_access(
        input logic [2:0] opcode,
        input logic [31:0] address,
        input logic [31:0] data,
        output tl_d_chan_t response
    );
        @(negedge clk);
        master_cpu_data_tl_i = '0;
        master_cpu_data_tl_i.a_valid = 1'b1;
        master_cpu_data_tl_i.a.opcode = opcode;
        master_cpu_data_tl_i.a.size = 2'd2;
        master_cpu_data_tl_i.a.source = 4'd1;
        master_cpu_data_tl_i.a.address = address;
        master_cpu_data_tl_i.a.mask = 4'b1111;
        master_cpu_data_tl_i.a.data = data;
        #1;
        while (!master_cpu_data_tl_o.a_ready) @(negedge clk);
        @(posedge clk);
        @(negedge clk);
        master_cpu_data_tl_i.a_valid = 1'b0;
        while (!master_cpu_data_tl_o.d_valid) @(negedge clk);
        response = master_cpu_data_tl_o.d;
        master_cpu_data_tl_i.d_ready = 1'b1;
        @(posedge clk);
        @(negedge clk);
        master_cpu_data_tl_i.d_ready = 1'b0;
    endtask

    task automatic cpu_write(input logic [31:0] address, input logic [31:0] data);
        cpu_access(TL_A_PUT_FULL, address, data, response);
        if (response.denied)
            $fatal(1, "Generated fabric CPU write denied at %h", address);
    endtask

    task automatic cpu_read(
        input logic [31:0] address,
        output logic [31:0] data
    );
        cpu_access(TL_A_GET, address, '0, response);
        if (response.denied)
            $fatal(1, "Generated fabric CPU read denied at %h", address);
        data = response.data;
    endtask

    initial begin
        master_cpu_instruction_tl_i = '0;
        master_cpu_data_tl_i = '0;
        device_boot_rom_tl_i = '0;
        device_gpio_tl_i = '0;
        device_timer_tl_i = '0;
        #1 rst_n = 1'b0;
        repeat (2) @(posedge clk);
        rst_n = 1'b1;

        cpu_write(32'h1000_0020, 32'hCAFE_BABE);
        cpu_write(32'h4000_2000, 32'h1000_0020);
        cpu_write(32'h4000_2004, 32'h1000_0040);
        cpu_write(32'h4000_2008, 32'd4);
        cpu_write(32'h4000_200c, 32'd3);
        for (int cycle = 0; cycle < 100; cycle++) begin
            @(negedge clk);
            if (dma_irq)
                break;
        end
        if (!dma_irq)
            $fatal(1, "Generated fabric DMA timed out");
        cpu_read(32'h1000_0040, readback);
        if (readback != 32'hCAFE_BABE)
            $fatal(1, "Generated fabric DMA copy failed: %h", readback);

        $display("PASS: JSON-generated TileLink fabric connects DMA master and control device");
        $finish;
    end

    initial begin
        #100000;
        $fatal(1, "Generated TileLink fabric test timed out");
    end

endmodule
