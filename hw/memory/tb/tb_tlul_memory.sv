// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
`timescale 1ns/1ps

module tb_tlul_memory;
    import tlul_pkg::*;

    logic clk = 1'b0;
    logic rst_n = 1'b1;
    integer target = 0;
    tl_h2d_t request;
    tl_h2d_t ram_host;
    tl_h2d_t rom_host;
    tl_h2d_t tcm_host;
    tl_d2h_t ram_device;
    tl_d2h_t rom_device;
    tl_d2h_t tcm_device;
    tl_d2h_t response;

    tl_h2d_t cache_host;
    tl_d2h_t cache_device;
    logic cache_req = 1'b0;
    logic cache_we = 1'b0;
    logic [31:0] cache_addr = '0;
    logic [31:0] cache_wdata = '0;
    logic [3:0] cache_byte_en = '0;
    logic cache_ready;
    logic cache_error;
    logic [31:0] cache_rdata;

    always #5 clk = ~clk;

    always_comb begin
        ram_host = '0;
        rom_host = '0;
        tcm_host = '0;
        case (target)
            0: ram_host = request;
            1: rom_host = request;
            2: tcm_host = request;
            default: ;
        endcase
        response = '0;
        case (target)
            0: response = ram_device;
            1: response = rom_device;
            2: response = tcm_device;
            default: ;
        endcase
    end

    tlul_ram #(.DEPTH(16), .BASE_ADDR(32'h0000_1000)) u_ram (
        .clk_i(clk), .arst_ni(rst_n), .host_i(ram_host), .device_o(ram_device)
    );
    tlul_rom #(.DEPTH(16), .BASE_ADDR(32'h0000_2000)) u_rom (
        .clk_i(clk), .arst_ni(rst_n), .host_i(rom_host), .device_o(rom_device)
    );
    tlul_tcm #(.DEPTH(16), .BASE_ADDR(32'h0000_3000)) u_tcm (
        .clk_i(clk), .arst_ni(rst_n), .host_i(tcm_host), .device_o(tcm_device)
    );
    tlul_cache #(.CACHE_SIZE_BYTES(256), .LINE_WORDS(4)) u_cache (
        .clk_i(clk), .arst_ni(rst_n),
        .core_req_i(cache_req), .core_we_i(cache_we),
        .core_addr_i(cache_addr), .core_wdata_i(cache_wdata),
        .core_byte_en_i(cache_byte_en), .core_ready_o(cache_ready),
        .core_error_o(cache_error), .core_rdata_o(cache_rdata),
        .tl_o(cache_host), .tl_i(cache_device)
    );
    tlul_ram #(.DEPTH(64), .BASE_ADDR(32'h0000_0000)) u_cache_ram (
        .clk_i(clk), .arst_ni(rst_n), .host_i(cache_host), .device_o(cache_device)
    );

    task automatic access_target(
        input integer selected_target,
        input logic [2:0] opcode,
        input logic [31:0] address,
        input logic [31:0] data,
        input logic [3:0] mask,
        output tl_d_chan_t result
    );
        @(negedge clk);
        target = selected_target;
        request = '0;
        request.a_valid = 1'b1;
        request.a.opcode = opcode;
        request.a.size = 2'd2;
        request.a.source = 4'h3;
        request.a.address = address;
        request.a.mask = mask;
        request.a.data = data;
        #1;
        while (!response.a_ready) @(negedge clk);
        @(posedge clk);
        @(negedge clk);
        request.a_valid = 1'b0;
        while (!response.d_valid) @(negedge clk);
        result = response.d;
        request.d_ready = 1'b1;
        @(posedge clk);
        @(negedge clk);
        request.d_ready = 1'b0;
    endtask

    task automatic cache_access(
        input logic write_enable,
        input logic [31:0] address,
        input logic [31:0] data,
        input logic [3:0] mask,
        output logic [31:0] result
    );
        @(negedge clk);
        cache_req = 1'b1;
        cache_we = write_enable;
        cache_addr = address;
        cache_wdata = data;
        cache_byte_en = mask;
        #1;
        do @(posedge clk); while (!cache_ready);
        result = cache_rdata;
        if (cache_error)
            $fatal(1, "Cache returned an error for address %h", address);
        @(negedge clk);
        cache_req = 1'b0;
        @(posedge clk);
    endtask

    tl_d_chan_t result;
    logic [31:0] cache_result;

    initial begin
        request = '0;
        #1 rst_n = 1'b0;
        repeat (2) @(posedge clk);
        rst_n = 1'b1;

        $display("Testing RAM");
        access_target(0, TL_A_PUT_FULL, 32'h0000_1000,
                      32'hdead_beef, 4'b1111, result);
        if (result.denied || result.opcode != TL_D_ACCESS_ACK)
            $fatal(1, "RAM write was not acknowledged");
        access_target(0, TL_A_GET, 32'h0000_1000, '0, 4'b1111, result);
        if (result.denied || result.data != 32'hdead_beef)
            $fatal(1, "RAM readback mismatch: %h", result.data);
        access_target(0, TL_A_PUT_PARTIAL, 32'h0000_1000,
                      32'h0000_aa00, 4'b0010, result);
        access_target(0, TL_A_GET, 32'h0000_1000, '0, 4'b1111, result);
        if (result.data != 32'hdeadaaef)
            $fatal(1, "RAM byte mask failed: %h", result.data);
        access_target(0, TL_A_GET, 32'h0000_2000, '0, 4'b1111, result);
        if (!result.denied)
            $fatal(1, "RAM did not deny an out-of-range request");

        $display("Testing ROM");
        u_rom.u_rom.gen_rom.u_array.mem[0] = 32'h1234_5678;
        access_target(1, TL_A_GET, 32'h0000_2000, '0, 4'b1111, result);
        if (result.denied || result.data != 32'h1234_5678)
            $fatal(1, "ROM read failed: denied=%b data=%h", result.denied, result.data);
        access_target(1, TL_A_PUT_FULL, 32'h0000_2000,
                      32'hffff_ffff, 4'b1111, result);
        if (!result.denied)
            $fatal(1, "ROM accepted a write");

        $display("Testing TCM");
        access_target(2, TL_A_PUT_FULL, 32'h0000_3004,
                      32'hcafef00d, 4'b1111, result);
        access_target(2, TL_A_GET, 32'h0000_3004, '0, 4'b1111, result);
        if (result.denied || result.data != 32'hcafef00d)
            $fatal(1, "TCM readback mismatch: %h", result.data);

        $display("Testing cache");
        u_cache_ram.gen_ram.u_array.mem[8] = 32'h0102_0304;
        u_cache_ram.gen_ram.u_array.mem[9] = 32'h1112_1314;
        u_cache_ram.gen_ram.u_array.mem[10] = 32'h2122_2324;
        u_cache_ram.gen_ram.u_array.mem[11] = 32'h3132_3334;
        cache_access(1'b0, 32'h0000_0020, '0, 4'b0000, cache_result);
        if (cache_result != 32'h0102_0304)
            $fatal(1, "Cache miss fill read mismatch: %h", cache_result);
        cache_access(1'b0, 32'h0000_0020, '0, 4'b0000, cache_result);
        if (cache_result != 32'h0102_0304)
            $fatal(1, "Cache hit read mismatch: %h", cache_result);
        cache_access(1'b1, 32'h0000_0020, 32'h0000_aa00, 4'b0010, cache_result);
        cache_access(1'b0, 32'h0000_0020, '0, 4'b0000, cache_result);
        if (cache_result != 32'h0102_aa04)
            $fatal(1, "Cache write-through/update mismatch: %h", cache_result);
        if (u_cache_ram.gen_ram.u_array.mem[8] != 32'h0102_aa04)
            $fatal(1, "Cache store did not reach backing RAM");

        $display("PASS: TileLink RAM, ROM, TCM, and cache tests");
        $finish;
    end

    initial begin
        #100000;
        $fatal(1, "TileLink memory test timed out");
    end
endmodule
