// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
// Self-checking tests for pointer, pulse, handshake, and stable-data CDC paths.
`timescale 1ns/1ps

module tb_cdc_modules;
    localparam int DATA_WIDTH = 8;
    localparam int PTR_WIDTH = 4;

    logic wclk = 1'b0;
    logic rclk = 1'b0;
    logic warst_n = 1'b0;
    logic rarst_n = 1'b0;

    logic [PTR_WIDTH-1:0] write_pointer = '0;
    logic [PTR_WIDTH-1:0] write_pointer_gray_sync;
    logic [PTR_WIDTH-1:0] read_pointer_gray_sync;

    logic pulse_src = 1'b0;
    logic pulse_dst;
    int pulse_count = 0;

    logic req_src = 1'b0;
    logic ack_src;
    logic [DATA_WIDTH-1:0] data_src = '0;
    logic req_valid_dst;
    logic resp_dst = 1'b0;
    logic [DATA_WIDTH-1:0] data_dst;

    logic data_valid_src = 1'b0;
    logic [DATA_WIDTH-1:0] stable_data_src = '0;
    logic data_valid_dst;
    logic [DATA_WIDTH-1:0] stable_data_dst;
    logic stable_data_seen = 1'b0;
    logic [DATA_WIDTH-1:0] stable_data_observed = '0;

    always #5 wclk = ~wclk;
    always #7.5 rclk = ~rclk;

    cdc_gray_ptr #(
        .PTR_WIDTH(PTR_WIDTH),
        .SYNC_LEVELS(2)
    ) u_gray_ptr (
        .wclk_i(wclk),
        .warst_ni(warst_n),
        .wptr_i(write_pointer),
        .rclk_i(rclk),
        .rarst_ni(rarst_n),
        .wptr_gray_o(write_pointer_gray_sync),
        .rptr_gray_o(read_pointer_gray_sync)
    );

    cdc_pulse_sync #(.SYNC_LEVELS(2)) u_pulse_sync (
        .src_clk_i(wclk),
        .src_arst_ni(warst_n),
        .pulse_i(pulse_src),
        .dst_clk_i(rclk),
        .dst_arst_ni(rarst_n),
        .pulse_o(pulse_dst)
    );

    cdc_handshake #(
        .DATA_WIDTH(DATA_WIDTH),
        .SYNC_LEVELS(2)
    ) u_handshake (
        .src_clk_i(wclk),
        .src_arst_ni(warst_n),
        .req_i(req_src),
        .ack_o(ack_src),
        .data_i(data_src),
        .dst_clk_i(rclk),
        .dst_arst_ni(rarst_n),
        .req_valid_o(req_valid_dst),
        .resp_i(resp_dst),
        .data_o(data_dst)
    );

    cdc_data_stable #(
        .DATA_WIDTH(DATA_WIDTH),
        .STABLE_CYCS(2),
        .SYNC_LEVELS(2)
    ) u_data_stable (
        .src_clk_i(wclk),
        .data_valid_i(data_valid_src),
        .data_i(stable_data_src),
        .dst_clk_i(rclk),
        .dst_arst_ni(rarst_n),
        .data_valid_o(data_valid_dst),
        .data_o(stable_data_dst)
    );

    always @(posedge rclk) begin
        if (pulse_dst)
            pulse_count <= pulse_count + 1;
        if (data_valid_dst) begin
            stable_data_seen <= 1'b1;
            stable_data_observed <= stable_data_dst;
        end
    end

    initial begin
        $dumpfile("wave.vcd");
        $dumpvars(0, tb_cdc_modules);

        repeat (3) @(posedge wclk);
        repeat (3) @(posedge rclk);
        warst_n = 1'b1;
        rarst_n = 1'b1;
        repeat (4) @(posedge rclk);
        #1;

        if (write_pointer_gray_sync !== '0)
            $fatal(1, "Gray pointer reset value mismatch: got %b", write_pointer_gray_sync);

        write_pointer = 4'd1;
        repeat (4) @(posedge rclk);
        #1;
        if (write_pointer_gray_sync !== 4'b0001)
            $fatal(1, "Binary pointer 1 did not synchronize as Gray 0001: got %b",
                   write_pointer_gray_sync);

        write_pointer = 4'd3;
        repeat (4) @(posedge rclk);
        #1;
        if (write_pointer_gray_sync !== 4'b0010)
            $fatal(1, "Binary pointer 3 did not synchronize as Gray 0010: got %b",
                   write_pointer_gray_sync);

        @(negedge wclk);
        pulse_src = 1'b1;
        @(negedge wclk);
        pulse_src = 1'b0;
        repeat (3) @(posedge wclk);
        @(negedge wclk);
        pulse_src = 1'b1;
        @(negedge wclk);
        pulse_src = 1'b0;
        repeat (10) @(posedge rclk);
        #1;
        if (pulse_count != 2)
            $fatal(1, "Expected exactly two synchronized pulses, observed %0d", pulse_count);

        data_src = 8'hAB;
        @(negedge wclk);
        req_src = 1'b1;
        repeat (8) @(posedge rclk);
        #1;
        if (!req_valid_dst)
            $fatal(1, "Handshake request did not reach destination domain");
        if (data_dst !== 8'hAB)
            $fatal(1, "Handshake data mismatch: expected AB, got %h", data_dst);

        @(negedge rclk);
        resp_dst = 1'b1;
        repeat (8) @(posedge wclk);
        #1;
        if (!ack_src)
            $fatal(1, "Handshake acknowledge did not return to source domain");

        @(negedge wclk);
        req_src = 1'b0;
        @(negedge rclk);
        resp_dst = 1'b0;
        repeat (8) @(posedge rclk);
        repeat (8) @(posedge wclk);
        #1;
        if (req_valid_dst || ack_src)
            $fatal(1, "Handshake request/acknowledge did not return to idle");

        stable_data_src = 8'h42;
        @(negedge wclk);
        data_valid_src = 1'b1;
        @(negedge wclk);
        data_valid_src = 1'b0;
        repeat (12) @(posedge rclk);
        #1;
        if (!stable_data_seen)
            $fatal(1, "Stabilized data valid was never asserted");
        if (stable_data_observed !== 8'h42)
            $fatal(1, "Stabilized data mismatch: expected 42, got %h",
                   stable_data_observed);

        $display("PASS: tb_cdc_modules (Gray pointer, pulse count, handshake, stable data)");
        $finish;
    end

    initial begin
        #2000;
        $fatal(1, "CDC testbench timed out");
    end
endmodule
