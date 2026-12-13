// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
`timescale 1ns/1ps

module tb_tlul_core_bridge;
    import tlul_pkg::*;

    logic clk = 1'b0;
    logic rst_n = 1'b1;
    logic inst_req = 1'b1;
    logic [31:0] inst_addr = 32'h0000_0040;
    logic inst_busy;
    logic inst_grant;
    logic [31:0] inst_data;
    logic inst_valid;
    logic inst_error;
    logic data_req = 1'b0;
    logic [31:0] data_addr = '0;
    logic [31:0] data_wdata = '0;
    logic [3:0] data_wstrb = '0;
    logic data_read = 1'b0;
    logic data_write = 1'b0;
    logic data_grant;
    logic [31:0] data_rdata;
    logic data_error;
    tl_h2d_t inst_host;
    tl_d2h_t inst_device;
    tl_h2d_t data_host;
    tl_d2h_t data_device;

    always #5 clk = ~clk;

    tlul_core_bridge u_bridge (
        .clk_i(clk), .arst_ni(rst_n),
        .inst_req_i(inst_req), .inst_addr_i(inst_addr),
        .inst_busy_o(inst_busy),
        .inst_grant_o(inst_grant), .inst_data_o(inst_data),
        .inst_valid_o(inst_valid), .inst_error_o(inst_error),
        .inst_tl_o(inst_host), .inst_tl_i(inst_device),
        .data_req_i(data_req), .data_addr_i(data_addr),
        .data_wdata_i(data_wdata), .data_wstrb_i(data_wstrb),
        .data_read_i(data_read), .data_write_i(data_write),
        .data_grant_o(data_grant), .data_rdata_o(data_rdata),
        .data_error_o(data_error), .data_tl_o(data_host),
        .data_tl_i(data_device)
    );
    tlul_ram #(.DEPTH(64), .BASE_ADDR(32'h0000_0000)) u_imem (
        .clk_i(clk), .arst_ni(rst_n), .host_i(inst_host), .device_o(inst_device)
    );
    tlul_ram #(.DEPTH(64), .BASE_ADDR(32'h0000_0000)) u_dmem (
        .clk_i(clk), .arst_ni(rst_n), .host_i(data_host), .device_o(data_device)
    );

    initial begin
        #1 rst_n = 1'b0;
        repeat (2) @(posedge clk);
        rst_n = 1'b1;
        u_imem.gen_ram.u_array.mem[16] = 32'h0050_0093;
        u_imem.gen_ram.u_array.mem[17] = 32'h0010_0113;

        while (!inst_valid) @(negedge clk);
        if (!inst_grant || inst_error || inst_data != 32'h0050_0093)
            $fatal(1, "Instruction bridge read failed: %h", inst_data);
        @(negedge clk);
        inst_addr = 32'h0000_0044;
        @(negedge clk);
        while (!inst_valid) @(negedge clk);
        if (inst_data != 32'h0010_0113)
            $fatal(1, "Instruction bridge did not issue the next fetch");

        @(negedge clk);
        inst_req = 1'b0;
        data_req = 1'b1;
        data_write = 1'b1;
        data_addr = 32'h0000_0082;
        data_wdata = 32'h00aa_0000;
        data_wstrb = 4'b0100;
        while (!data_grant) @(negedge clk);
        if (data_error)
            $fatal(1, "Data bridge reported an error for an in-range store");

        @(negedge clk);
        data_req = 1'b0;
        data_write = 1'b0;
        data_read = 1'b1;
        @(negedge clk);
        data_req = 1'b1;
        while (!data_grant) @(negedge clk);
        if (data_error || data_rdata != 32'h00aa_0000)
            $fatal(1, "Data bridge readback failed: %h", data_rdata);

        $display("PASS: TileLink core instruction/data bridge");
        $finish;
    end

    initial begin
        #100000;
        $fatal(1, "TileLink core bridge test timed out");
    end
endmodule
