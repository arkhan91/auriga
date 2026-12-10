// SPDX-License-Identifier: MIT
// Copyright (c) 2026 arkhan91
`timescale 1ns/1ps

module tb_tlul_dma;
    import tlul_pkg::*;

    localparam logic [31:0] RAM_BASE = 32'h1000_0000;
    localparam logic [31:0] DMA_BASE = 32'h4000_0000;

    logic clk = 1'b0;
    logic rst_n = 1'b1;
    logic irq;
    logic [31:0] slave_base [2];
    logic [31:0] slave_mask [2];
    tl_h2d_t host_i [2];
    tl_d2h_t host_o [2];
    tl_h2d_t device_o [2];
    tl_d2h_t device_i [2];
    tl_h2d_t dma_tl_o;
    tl_d2h_t dma_tl_i;
    tl_d_chan_t response;

    always #5 clk = ~clk;

    always_comb begin
        host_i[0] = cpu_host;
        host_i[1] = dma_tl_o;
        dma_tl_i = host_o[1];
    end

    tl_h2d_t cpu_host;
    tl_d2h_t cpu_device;

    tlul_interconnect #(.NUM_MASTERS(2), .NUM_SLAVES(2)) u_interconnect (
        .clk_i(clk),
        .arst_ni(rst_n),
        .slave_base_i(slave_base),
        .slave_mask_i(slave_mask),
        .host_i(host_i),
        .host_o(host_o),
        .device_o(device_o),
        .device_i(device_i)
    );

    tlul_ram #(.DEPTH(256), .BASE_ADDR(RAM_BASE)) u_ram (
        .clk_i(clk),
        .arst_ni(rst_n),
        .host_i(device_o[0]),
        .device_o(device_i[0])
    );

    tlul_dma #(.SOURCE_ID(4'd2)) u_dma (
        .clk_i(clk),
        .arst_ni(rst_n),
        .control_host_i(device_o[1]),
        .control_device_o(device_i[1]),
        .dma_host_o(dma_tl_o),
        .dma_device_i(dma_tl_i),
        .irq_o(irq)
    );

    task automatic cpu_access(
        input logic [2:0] opcode,
        input logic [31:0] address,
        input logic [31:0] data,
        output tl_d_chan_t result
    );
        @(negedge clk);
        cpu_host = '0;
        cpu_host.a_valid = 1'b1;
        cpu_host.a.opcode = opcode;
        cpu_host.a.size = 2'd2;
        cpu_host.a.source = 4'd0;
        cpu_host.a.address = address;
        cpu_host.a.mask = 4'b1111;
        cpu_host.a.data = data;
        #1;
        while (!cpu_device.a_ready) @(negedge clk);
        @(posedge clk);
        @(negedge clk);
        cpu_host.a_valid = 1'b0;
        while (!cpu_device.d_valid) @(negedge clk);
        result = cpu_device.d;
        cpu_host.d_ready = 1'b1;
        @(posedge clk);
        @(negedge clk);
        cpu_host.d_ready = 1'b0;
    endtask

    task automatic cpu_write(input logic [31:0] address, input logic [31:0] data);
        cpu_access(TL_A_PUT_FULL, address, data, response);
        if (response.denied || response.opcode != TL_D_ACCESS_ACK)
            $fatal(1, "CPU write denied at %h", address);
    endtask

    task automatic cpu_read(
        input logic [31:0] address,
        output logic [31:0] data
    );
        cpu_access(TL_A_GET, address, '0, response);
        if (response.denied || response.opcode != TL_D_ACCESS_ACK_DATA)
            $fatal(1, "CPU read denied at %h", address);
        data = response.data;
    endtask

    task automatic wait_for_irq;
        bit seen;
        seen = 1'b0;
        for (int cycle = 0; cycle < 200; cycle++) begin
            @(negedge clk);
            if (irq) begin
                seen = 1'b1;
                break;
            end
        end
        if (!seen)
            $fatal(1, "DMA interrupt timed out");
    endtask

    logic [31:0] readback;

    initial begin
        cpu_host = '0;
        slave_base[0] = RAM_BASE;
        slave_base[1] = DMA_BASE;
        slave_mask[0] = 32'hffff_f000;
        slave_mask[1] = 32'hffff_ff00;
        #1 rst_n = 1'b0;
        repeat (2) @(posedge clk);
        rst_n = 1'b1;

        cpu_write(RAM_BASE + 32'h00, 32'h1234_5678);
        cpu_write(RAM_BASE + 32'h04, 32'hCAFE_BABE);
        cpu_write(DMA_BASE + 32'h00, RAM_BASE);
        cpu_write(DMA_BASE + 32'h04, RAM_BASE + 32'h40);
        cpu_write(DMA_BASE + 32'h08, 32'd8);
        cpu_write(DMA_BASE + 32'h0c, 32'd3);
        wait_for_irq();

        cpu_read(DMA_BASE + 32'h10, readback);
        if (readback[2:0] != 3'b010)
            $fatal(1, "DMA completion status incorrect: %h", readback);
        cpu_read(RAM_BASE + 32'h40, readback);
        if (readback != 32'h1234_5678)
            $fatal(1, "DMA first word mismatch: %h", readback);
        cpu_read(RAM_BASE + 32'h44, readback);
        if (readback != 32'hCAFE_BABE)
            $fatal(1, "DMA second word mismatch: %h", readback);

        cpu_write(DMA_BASE + 32'h10, 32'd2);
        if (irq)
            $fatal(1, "DMA done interrupt did not clear");
        cpu_write(DMA_BASE + 32'h00, RAM_BASE + 32'h01);
        cpu_write(DMA_BASE + 32'h08, 32'd4);
        cpu_write(DMA_BASE + 32'h0c, 32'd3);
        wait_for_irq();
        cpu_read(DMA_BASE + 32'h10, readback);
        if (readback[2:0] != 3'b100)
            $fatal(1, "DMA alignment error status incorrect: %h", readback);

        cpu_write(DMA_BASE + 32'h10, 32'd4);
        cpu_write(DMA_BASE + 32'h00, RAM_BASE + 32'h400);
        cpu_write(DMA_BASE + 32'h0c, 32'd3);
        wait_for_irq();
        cpu_read(DMA_BASE + 32'h10, readback);
        if (readback[2:0] != 3'b100)
            $fatal(1, "DMA denied-response status incorrect: %h", readback);

        $display("PASS: TileLink DMA copy, completion, alignment validation, and bus error");
        $finish;
    end

    initial begin
        #100000;
        $fatal(1, "TileLink DMA test timed out");
    end

    assign cpu_device = host_o[0];
endmodule
