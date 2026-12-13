// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
`timescale 1ns/1ps

module tb_tlul_interconnect;
    import tlul_pkg::*;

    localparam int NUM_MASTERS = 2;
    localparam int NUM_SLAVES = 2;

    logic clk = 1'b0;
    logic rst_n = 1'b1;
    logic [31:0] base [NUM_SLAVES];
    logic [31:0] mask [NUM_SLAVES];
    tl_h2d_t host_i [NUM_MASTERS];
    tl_d2h_t host_o [NUM_MASTERS];
    tl_h2d_t device_o [NUM_SLAVES];
    tl_d2h_t device_i [NUM_SLAVES];
    tl_h2d_t ram0_host;
    tl_h2d_t ram1_host;
    tl_d2h_t ram0_device;
    tl_d2h_t ram1_device;
    tl_d_chan_t result;
    tl_d_chan_t result0;
    tl_d_chan_t result1;

    always #5 clk = ~clk;

    assign ram0_host = device_o[0];
    assign ram1_host = device_o[1];
    assign device_i[0] = ram0_device;
    assign device_i[1] = ram1_device;

    tlul_interconnect #(.NUM_MASTERS(NUM_MASTERS), .NUM_SLAVES(NUM_SLAVES)) u_fabric (
        .clk_i(clk), .arst_ni(rst_n),
        .slave_base_i(base), .slave_mask_i(mask),
        .host_i(host_i), .host_o(host_o),
        .device_o(device_o), .device_i(device_i)
    );
    tlul_ram #(.DEPTH(16), .BASE_ADDR(32'h0000_0000)) u_ram0 (
        .clk_i(clk), .arst_ni(rst_n), .host_i(ram0_host), .device_o(ram0_device)
    );
    tlul_ram #(.DEPTH(16), .BASE_ADDR(32'h0000_1000)) u_ram1 (
        .clk_i(clk), .arst_ni(rst_n), .host_i(ram1_host), .device_o(ram1_device)
    );

    task automatic access_host(
        input integer index,
        input logic [2:0] opcode,
        input logic [31:0] address,
        input logic [31:0] data,
        input logic [3:0] byte_mask,
        output tl_d_chan_t response
    );
        @(negedge clk);
        host_i[index] = '0;
        host_i[index].a_valid = 1'b1;
        host_i[index].a.opcode = opcode;
        host_i[index].a.size = 2'd2;
        host_i[index].a.source = 4'(index);
        host_i[index].a.address = address;
        host_i[index].a.mask = byte_mask;
        host_i[index].a.data = data;
        #1;
        while (!host_o[index].a_ready) @(negedge clk);
        @(posedge clk);
        @(negedge clk);
        host_i[index].a_valid = 1'b0;
        while (!host_o[index].d_valid) @(negedge clk);
        response = host_o[index].d;
        host_i[index].d_ready = 1'b1;
        @(posedge clk);
        @(negedge clk);
        host_i[index].d_ready = 1'b0;
    endtask

    task automatic drive_request(
        input integer index,
        input logic [2:0] opcode,
        input logic [31:0] address,
        input logic [31:0] data
    );
        host_i[index].a_valid = 1'b1;
        host_i[index].a = '0;
        host_i[index].a.opcode = opcode;
        host_i[index].a.size = 2'd2;
        host_i[index].a.source = 4'(index);
        host_i[index].a.address = address;
        host_i[index].a.mask = 4'b1111;
        host_i[index].a.data = data;
    endtask

    // Two hosts talking to two different devices must not wait for each other,
    // and a slow host must not hold back the response of the other one.
    task automatic check_parallel_transfers();
        @(negedge clk);
        drive_request(0, TL_A_PUT_FULL, 32'h0000_000c, 32'hdead_0001);
        drive_request(1, TL_A_PUT_FULL, 32'h0000_100c, 32'hdead_0002);
        host_i[0].d_ready = 1'b0;
        host_i[1].d_ready = 1'b0;
        #1;
        if (!host_o[0].a_ready || !host_o[1].a_ready)
            $fatal(1, "Requests to different devices were serialized");
        @(negedge clk);
        host_i[0].a_valid = 1'b0;
        host_i[1].a_valid = 1'b0;
        if (!host_o[0].d_valid || !host_o[1].d_valid)
            $fatal(1, "Both responses should be outstanding at the same time");
        if (host_o[0].d.source != 4'd0 || host_o[1].d.source != 4'd1)
            $fatal(1, "Concurrent responses were routed to the wrong host");
        host_i[1].d_ready = 1'b1;
        @(negedge clk);
        host_i[1].d_ready = 1'b0;
        if (host_o[1].d_valid || !host_o[0].d_valid)
            $fatal(1, "Host 1 completion disturbed the pending response of host 0");
        host_i[0].d_ready = 1'b1;
        @(negedge clk);
        host_i[0].d_ready = 1'b0;
        if (host_o[0].d_valid)
            $fatal(1, "Response of host 0 was not consumed");
    endtask

    // Two hosts competing for one device share it round-robin.
    task automatic check_arbitration_fairness();
        integer grants [NUM_MASTERS];
        integer winner;

        grants[0] = 0;
        grants[1] = 0;
        @(negedge clk);
        drive_request(0, TL_A_GET, 32'h0000_0000, '0);
        drive_request(1, TL_A_GET, 32'h0000_0004, '0);
        host_i[0].d_ready = 1'b1;
        host_i[1].d_ready = 1'b1;
        repeat (24) begin
            #1;
            if (host_o[0].a_ready && host_o[1].a_ready)
                $fatal(1, "Two hosts were granted the same device in one cycle");
            winner = host_o[0].a_ready ? 0 : (host_o[1].a_ready ? 1 : -1);
            @(negedge clk);
            if (winner >= 0)
                grants[winner]++;
        end
        host_i[0].a_valid = 1'b0;
        host_i[1].a_valid = 1'b0;
        repeat (4) @(negedge clk);
        host_i[0].d_ready = 1'b0;
        host_i[1].d_ready = 1'b0;
        if (grants[0] < 4 || grants[1] < 4 ||
            grants[0] > grants[1] + 1 || grants[1] > grants[0] + 1)
            $fatal(1, "Round-robin arbitration is unfair: %0d vs %0d", grants[0], grants[1]);
    endtask

    initial begin
        for (int master = 0; master < NUM_MASTERS; master++)
            host_i[master] = '0;
        base[0] = 32'h0000_0000;
        base[1] = 32'h0000_1000;
        mask[0] = 32'hffff_fff0;
        mask[1] = 32'hffff_fff0;
        #1 rst_n = 1'b0;
        repeat (2) @(posedge clk);
        rst_n = 1'b1;

        access_host(0, TL_A_PUT_FULL, 32'h0000_0008,
                    32'h1122_3344, 4'b1111, result);
        if (result.denied || result.opcode != TL_D_ACCESS_ACK)
            $fatal(1, "Fabric did not return RAM write response");
        access_host(0, TL_A_GET, 32'h0000_0008, '0, 4'b1111, result);
        if (result.denied || result.data != 32'h1122_3344)
            $fatal(1, "Fabric did not return data from device 0");
        access_host(1, TL_A_PUT_FULL, 32'h0000_1004,
                    32'haabb_ccdd, 4'b1111, result);
        access_host(1, TL_A_GET, 32'h0000_1004, '0, 4'b1111, result);
        if (result.denied || result.data != 32'haabb_ccdd ||
            result.source != 4'd1)
            $fatal(1, "Fabric returned incorrect slave data or source");
        fork
            access_host(0, TL_A_PUT_FULL, 32'h0000_0004,
                        32'h5566_7788, 4'b1111, result0);
            access_host(1, TL_A_PUT_FULL, 32'h0000_1008,
                        32'h99aa_bbcc, 4'b1111, result1);
        join
        if (result0.denied || result1.denied)
            $fatal(1, "Fabric failed to arbitrate simultaneous masters");
        access_host(0, TL_A_GET, 32'h0000_3000, '0, 4'b1111, result);
        if (!result.denied || result.opcode != TL_D_ACCESS_ACK_DATA)
            $fatal(1, "Fabric failed to deny an unmapped request");

        check_parallel_transfers();
        check_arbitration_fairness();

        $display("PASS: TileLink multi-master address routing and error response");
        $finish;
    end

    initial begin
        #100000;
        $fatal(1, "TileLink interconnect test timed out");
    end
endmodule
