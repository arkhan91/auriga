// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
`timescale 1ns/1ps

module tb_timer;
    import tlul_pkg::*;

    localparam logic [7:0] COUNT   = 8'h00;
    localparam logic [7:0] COMPARE = 8'h04;
    localparam logic [7:0] CONTROL = 8'h08;
    localparam logic [7:0] PERIOD  = 8'h0c;

    logic clk = 1'b0;
    logic rst_n = 1'b0;
    tl_h2d_t host_i;
    tl_d2h_t device_o;
    logic interrupt;
    logic pwm;
    logic [31:0] value;

    always #5 clk = ~clk;

    timer dut (
        .clk_i(clk),
        .arst_ni(rst_n),
        .host_i(host_i),
        .device_o(device_o),
        .timer_interrupt(interrupt),
        .pwm_o(pwm)
    );

    task automatic write_reg(input logic [7:0] offset, input logic [31:0] data);
        @(negedge clk);
        host_i = '0;
        host_i.a_valid = 1'b1;
        host_i.a.opcode = TL_A_PUT_FULL;
        host_i.a.size = 2'd2;
        host_i.a.address = {24'b0, offset};
        host_i.a.mask = 4'b1111;
        host_i.a.data = data;
        host_i.d_ready = 1'b1;
        while (!device_o.a_ready) @(negedge clk);
        @(posedge clk);
        @(negedge clk);
        host_i.a_valid = 1'b0;
        while (!device_o.d_valid) @(negedge clk);
        if (device_o.d.denied)
            $fatal(1, "Write to %02h was denied", offset);
        @(posedge clk);
        @(negedge clk);
        host_i.d_ready = 1'b0;
    endtask

    task automatic read_reg(input logic [7:0] offset, output logic [31:0] data);
        @(negedge clk);
        host_i = '0;
        host_i.a_valid = 1'b1;
        host_i.a.opcode = TL_A_GET;
        host_i.a.size = 2'd2;
        host_i.a.address = {24'b0, offset};
        host_i.a.mask = 4'b1111;
        host_i.d_ready = 1'b1;
        while (!device_o.a_ready) @(negedge clk);
        @(posedge clk);
        @(negedge clk);
        host_i.a_valid = 1'b0;
        while (!device_o.d_valid) @(negedge clk);
        if (device_o.d.denied)
            $fatal(1, "Read of %02h was denied", offset);
        data = device_o.d.data;
        @(posedge clk);
        @(negedge clk);
        host_i.d_ready = 1'b0;
    endtask

    task automatic sample_high_count(input int unsigned samples,
                                     output int unsigned high_count);
        high_count = 0;
        repeat (samples) begin
            @(posedge clk);
            #1;
            high_count += pwm ? 1 : 0;
        end
    endtask

    initial begin
        int unsigned highs;
        host_i = '0;
        repeat (3) @(posedge clk);
        rst_n = 1'b1;
        #1;
        if (pwm !== 1'b0 || interrupt !== 1'b0)
            $fatal(1, "Reset outputs are not inactive");

        write_reg(COMPARE, 3);
        write_reg(PERIOD, 8);
        read_reg(PERIOD, value);
        if (value !== 32'd8)
            $fatal(1, "PERIOD readback is %08h", value);
        write_reg(CONTROL, 32'd2);
        sample_high_count(8, highs);
        if (highs != 3)
            $fatal(1, "25%% PWM measured %0d active clocks", highs);

        write_reg(CONTROL, 32'd6);
        sample_high_count(8, highs);
        if (highs != 5)
            $fatal(1, "Inverted 25%% PWM measured %0d active clocks", highs);

        write_reg(CONTROL, 32'd2);
        write_reg(COMPARE, 8);
        sample_high_count(8, highs);
        if (highs != 8)
            $fatal(1, "100%% PWM measured %0d active clocks", highs);

        write_reg(COMPARE, 4);
        sample_high_count(8, highs);
        if (highs != 4)
            $fatal(1, "50%% PWM measured %0d active clocks", highs);

        write_reg(COMPARE, 0);
        sample_high_count(8, highs);
        if (highs != 0)
            $fatal(1, "0%% PWM measured %0d active clocks", highs);

        write_reg(PERIOD, 0);
        if (pwm !== 1'b0)
            $fatal(1, "PERIOD=0 did not force PWM inactive");
        read_reg(CONTROL, value);
        if (value !== 32'd2)
            $fatal(1, "CONTROL readback is %08h", value);

        // Existing count/compare interrupt remains independent of PWM.
        write_reg(COUNT, 0);
        write_reg(COMPARE, 2);
        write_reg(CONTROL, 32'd1);
        @(posedge clk);
        @(posedge clk);
        #1;
        if (!interrupt)
            $fatal(1, "Timer interrupt did not assert independently of PWM");

        $display("TIMER_PWM_PASS");
        $finish;
    end

    initial begin
        #100000;
        $fatal(1, "Timer/PWM test timed out");
    end
endmodule
