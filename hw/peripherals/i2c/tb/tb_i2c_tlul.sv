// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91

`timescale 1ns/1ps

module tb_i2c_tlul;
    import tlul_pkg::*;

    logic clk_i = 1'b0;
    logic arst_ni = 1'b0;
    tl_h2d_t host_i;
    tl_d2h_t device_o;
    logic IRQ;
    logic scl_i = 1'b1;
    logic scl_o;
    logic scl_oe;
    logic sda_i = 1'b1;
    logic sda_o;
    logic sda_oe;

    always #5 clk_i = ~clk_i;

    i2c_tlul dut (
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .host_i(host_i),
        .device_o(device_o),
        .IRQ(IRQ),
        .scl_i(scl_i),
        .scl_o(scl_o),
        .scl_oe(scl_oe),
        .sda_i(sda_i),
        .sda_o(sda_o),
        .sda_oe(sda_oe)
    );

    task automatic tl_write(
        input logic [7:0] offset,
        input logic [31:0] data,
        output logic denied
    );
        @(negedge clk_i);
        host_i = '0;
        host_i.a_valid = 1'b1;
        host_i.a.opcode = TL_A_PUT_FULL;
        host_i.a.size = 2'd2;
        host_i.a.address = {24'b0, offset};
        host_i.a.mask = 4'b1111;
        host_i.a.data = data;
        host_i.d_ready = 1'b1;
        while (!device_o.a_ready) @(negedge clk_i);
        @(negedge clk_i);
        host_i.a_valid = 1'b0;
        while (!device_o.d_valid) @(negedge clk_i);
        denied = device_o.d.denied;
    endtask

    task automatic tl_read(
        input logic [7:0] offset,
        output logic [31:0] data,
        output logic denied
    );
        @(negedge clk_i);
        host_i = '0;
        host_i.a_valid = 1'b1;
        host_i.a.opcode = TL_A_GET;
        host_i.a.size = 2'd2;
        host_i.a.address = {24'b0, offset};
        host_i.a.mask = 4'b1111;
        host_i.d_ready = 1'b1;
        while (!device_o.a_ready) @(negedge clk_i);
        @(negedge clk_i);
        host_i.a_valid = 1'b0;
        while (!device_o.d_valid) @(negedge clk_i);
        denied = device_o.d.denied;
        data = device_o.d.data;
    endtask

    logic denied;
    logic [31:0] data;

    initial begin
        host_i = '0;
        host_i.d_ready = 1'b1;
        repeat (3) @(posedge clk_i);
        arst_ni = 1'b1;

        tl_read(8'h10, data, denied);
        if (denied || data != 32'b0)
            $fatal(1, "I2C control reset read failed");

        tl_write(8'h10, 32'h2, denied);
        if (denied)
            $fatal(1, "I2C control write was denied");

        tl_write(8'h04, 32'hA5, denied);
        if (denied)
            $fatal(1, "I2C TX write was denied");

        tl_write(8'h00, 32'h03, denied);
        if (denied)
            $fatal(1, "I2C START command was denied");

        repeat (4) @(posedge clk_i);
        tl_read(8'h0c, data, denied);
        if (denied)
            $fatal(1, "I2C status read was denied");

        $display("PASS: I2C reset, register, and command smoke");
        $finish;
    end
endmodule
