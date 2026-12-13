// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
`timescale 1ns/1ps

// Memory subsystem: each region answers at its own window, writes to the ROM and
// accesses outside a memory's depth (but inside its decode window) are denied,
// and regions do not alias each other.
module tb_auriga_memory_subsystem;
    import tlul_pkg::*;

    localparam logic [31:0] ROM_BASE = 32'h0001_0000;
    localparam logic [31:0] RAM_BASE = 32'h0001_1000;
    localparam logic [31:0] TCM_BASE = 32'h0001_2000;

    logic clk = 1'b0;
    logic rst_n = 1'b0;
    tl_h2d_t host [3];
    tl_d2h_t device [3];
    tl_d_chan_t result;

    always #5 clk = ~clk;

    // 16-word memories in 4 KiB windows: most of each window is unbacked.
    auriga_memory_subsystem #(
        .ROM_WORDS(16), .RAM_WORDS(16), .TCM_WORDS(16),
        .ROM_BASE(ROM_BASE), .RAM_BASE(RAM_BASE), .TCM_BASE(TCM_BASE)
    ) u_dut (
        .clk_i(clk), .arst_ni(rst_n),
        .rom_host_i(host[0]), .rom_device_o(device[0]),
        .ram_host_i(host[1]), .ram_device_o(device[1]),
        .tcm_host_i(host[2]), .tcm_device_o(device[2])
    );

    task automatic access(
        input integer port,
        input logic [2:0] opcode,
        input logic [31:0] address,
        input logic [31:0] data,
        input logic [3:0] mask,
        input logic [1:0] size,
        output tl_d_chan_t response
    );
        @(negedge clk);
        host[port] = '0;
        host[port].a_valid = 1'b1;
        host[port].a.opcode = opcode;
        host[port].a.size = size;
        host[port].a.source = 4'(port + 1);
        host[port].a.address = address;
        host[port].a.mask = mask;
        host[port].a.data = data;
        #1;
        if (!device[port].a_ready)
            $fatal(1, "Memory %0d busy at request time", port);
        @(posedge clk);
        @(negedge clk);
        host[port].a_valid = 1'b0;
        if (!device[port].d_valid)
            $fatal(1, "Memory %0d gave no response", port);
        response = device[port].d;
        host[port].d_ready = 1'b1;
        @(posedge clk);
        @(negedge clk);
        host[port].d_ready = 1'b0;
        if (response.source != 4'(port + 1))
            $fatal(1, "Memory %0d did not return the request source", port);
    endtask

    task automatic write_word(input integer port, input logic [31:0] address, input logic [31:0] data);
        access(port, TL_A_PUT_FULL, address, data, 4'b1111, 2'd2, result);
        if (result.denied)
            $fatal(1, "Write of %08h denied", address);
    endtask

    task automatic read_word(input integer port, input logic [31:0] address, output logic [31:0] data);
        access(port, TL_A_GET, address, '0, 4'b1111, 2'd2, result);
        if (result.denied)
            $fatal(1, "Read of %08h denied", address);
        data = result.data;
    endtask

    logic [31:0] data;

    initial begin
        for (int port = 0; port < 3; port++)
            host[port] = '0;
        // The ROM is preloaded in simulation through its array.
        for (int word = 0; word < 16; word++)
            u_dut.u_boot_rom.u_rom.gen_rom.u_array.mem[word] = 32'hB007_0000 + word;
        repeat (2) @(posedge clk);
        rst_n = 1'b1;

        read_word(0, ROM_BASE + 32'h08, data);
        if (data != 32'hB007_0002)
            $fatal(1, "ROM word 2 reads %08h", data);
        access(0, TL_A_PUT_FULL, ROM_BASE + 32'h08, 32'h0, 4'b1111, 2'd2, result);
        if (!result.denied)
            $fatal(1, "ROM accepted a write");
        read_word(0, ROM_BASE + 32'h08, data);
        if (data != 32'hB007_0002)
            $fatal(1, "A denied ROM write changed the ROM: %08h", data);

        // RAM and TCM store independently of each other
        write_word(1, RAM_BASE + 32'h04, 32'h1111_1111);
        write_word(2, TCM_BASE + 32'h04, 32'h2222_2222);
        read_word(1, RAM_BASE + 32'h04, data);
        if (data != 32'h1111_1111)
            $fatal(1, "RAM readback %08h", data);
        read_word(2, TCM_BASE + 32'h04, data);
        if (data != 32'h2222_2222)
            $fatal(1, "TCM readback %08h", data);

        // Byte and halfword stores keep neighbouring bytes
        write_word(1, RAM_BASE + 32'h10, 32'hA1B2_C3D4);
        access(1, TL_A_PUT_FULL, RAM_BASE + 32'h12, 32'h00EE_0000, 4'b0100, 2'd0, result);
        if (result.denied)
            $fatal(1, "Byte store denied");
        access(1, TL_A_PUT_FULL, RAM_BASE + 32'h10, 32'h0000_9988, 4'b0011, 2'd1, result);
        if (result.denied)
            $fatal(1, "Halfword store denied");
        read_word(1, RAM_BASE + 32'h10, data);
        if (data != 32'hA1EE_9988)
            $fatal(1, "Sub-word stores gave %08h", data);

        // Inside the window but beyond the memory: denied, no wrap-around
        access(1, TL_A_GET, RAM_BASE + 32'h40, '0, 4'b1111, 2'd2, result);
        if (!result.denied)
            $fatal(1, "RAM read beyond its depth was not denied");
        access(1, TL_A_PUT_FULL, RAM_BASE + 32'h40, 32'hDEAD_BEEF, 4'b1111, 2'd2, result);
        if (!result.denied)
            $fatal(1, "RAM write beyond its depth was not denied");
        access(2, TL_A_PUT_FULL, TCM_BASE + 32'h800, 32'hDEAD_BEEF, 4'b1111, 2'd2, result);
        if (!result.denied)
            $fatal(1, "TCM write beyond its depth was not denied");
        read_word(1, RAM_BASE, data);
        if (data != 32'h0 && data !== 32'hx)
            $fatal(1, "A denied write wrapped into the memory: %08h", data);

        // Misaligned and inconsistent requests are denied
        access(1, TL_A_GET, RAM_BASE + 32'h06, '0, 4'b1111, 2'd2, result);
        if (!result.denied)
            $fatal(1, "Misaligned word read was not denied");
        access(1, TL_A_GET, RAM_BASE, '0, 4'b0011, 2'd2, result);
        if (!result.denied)
            $fatal(1, "Word read with a partial mask was not denied");

        $display("PASS: Auriga memory subsystem");
        $finish;
    end

    initial begin
        #100000;
        $fatal(1, "Memory subsystem test timed out");
    end
endmodule
