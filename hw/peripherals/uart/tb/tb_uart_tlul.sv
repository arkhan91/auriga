// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91

`timescale 1ns/1ps

// UART transmit frames and receive, at the pin. The transmitter must send 8N1 frames with a
// full stop bit even when software refills TX as soon as STATUS.busy drops.
module tb_uart_tlul;
    import tlul_pkg::*;

    localparam int unsigned DIVIDER = 7;                  // a bit lasts DIVIDER + 1 cycles
    localparam int unsigned BIT_CYCLES = DIVIDER + 1;

    logic clk_i = 1'b0;
    logic arst_ni = 1'b0;
    tl_h2d_t host_i;
    tl_d2h_t device_o;
    logic rx = 1'b1;
    logic tx;
    logic irq_tx;
    logic irq_rx;

    always #5 clk_i = ~clk_i;

    uart_tlul dut (
        .clk_i(clk_i), .arst_ni(arst_ni), .host_i(host_i), .device_o(device_o),
        .RX(rx), .TX(tx), .IRQ_TX(irq_tx), .IRQ_RX(irq_rx)
    );

    task automatic tl_write(input logic [7:0] offset, input logic [31:0] data);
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
        if (device_o.d.denied)
            $fatal(1, "Write to %02h was denied", offset);
    endtask

    task automatic tl_read(input logic [7:0] offset, output logic [31:0] data);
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
        if (device_o.d.denied)
            $fatal(1, "Read of %02h was denied", offset);
        data = device_o.d.data;
    endtask

    // Frames seen on TX: the data byte, and the number of cycles from this start bit to the
    // next one.
    logic [7:0] frame_data [16];
    int unsigned frame_period [16];
    int unsigned frames = 0;
    longint unsigned last_start = 0;
    longint unsigned cycle = 0;

    always @(posedge clk_i) cycle <= cycle + 1;

    initial begin
        logic [7:0] data;
        wait (arst_ni);
        forever begin
            @(negedge tx);
            if (frames > 0)
                frame_period[frames - 1] = int'(cycle - last_start);
            last_start = cycle;
            repeat (BIT_CYCLES + BIT_CYCLES / 2) @(posedge clk_i);
            for (int bit_index = 0; bit_index < 8; bit_index++) begin
                data[bit_index] = tx;
                repeat (BIT_CYCLES) @(posedge clk_i);
            end
            if (tx !== 1'b1)
                $fatal(1, "Frame %0d: the stop bit is not high", frames);
            frame_data[frames] = data;
            frames++;
        end
    end

    task automatic send_rx(input logic [7:0] data);
        rx = 1'b0;
        repeat (BIT_CYCLES) @(posedge clk_i);
        for (int bit_index = 0; bit_index < 8; bit_index++) begin
            rx = data[bit_index];
            repeat (BIT_CYCLES) @(posedge clk_i);
        end
        rx = 1'b1;
        repeat (BIT_CYCLES) @(posedge clk_i);
    endtask

    logic [31:0] value;
    logic [7:0] bytes [6] = '{8'h55, 8'h00, 8'hFF, 8'h0A, 8'h80, 8'h31};

    initial begin
        host_i = '0;
        repeat (3) @(posedge clk_i);
        arst_ni = 1'b1;
        repeat (3) @(posedge clk_i);

        tl_write(8'h10, 32'(DIVIDER));
        tl_read(8'h10, value);
        if (value !== 32'(DIVIDER))
            $fatal(1, "BAUD reads %08h", value);

        // Back-to-back transmit: refill TX as soon as the transmitter reports idle.
        foreach (bytes[index]) begin
            do tl_read(8'h08, value); while (value[1]);
            tl_write(8'h00, 32'(bytes[index]));
        end
        do tl_read(8'h08, value); while (value[1]);
        repeat (3 * BIT_CYCLES) @(posedge clk_i);

        if (frames != 6)
            $fatal(1, "%0d frames seen, expected 6", frames);
        foreach (bytes[index]) begin
            if (frame_data[index] !== bytes[index])
                $fatal(1, "Frame %0d carried %02h, expected %02h", index, frame_data[index], bytes[index]);
            // A frame is start + 8 data + stop = 10 bit times; the next start may not come earlier.
            if (index < 5 && frame_period[index] < 10 * BIT_CYCLES)
                $fatal(1, "Frame %0d: next start after %0d cycles, a frame needs %0d",
                       index, frame_period[index], 10 * BIT_CYCLES);
        end

        // Receive.
        send_rx(8'hA5);
        tl_read(8'h08, value);
        if (!value[0])
            $fatal(1, "RX ready was not set");
        tl_read(8'h04, value);
        if (value[7:0] !== 8'hA5)
            $fatal(1, "RX reads %02h, expected A5", value[7:0]);

        $display("PASS: UART transmit frames and receive");
        $finish;
    end

    initial begin
        #2000000;
        $fatal(1, "UART test timed out");
    end
endmodule
