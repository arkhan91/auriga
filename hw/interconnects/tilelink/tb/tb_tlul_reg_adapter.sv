// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
`timescale 1ns/1ps

// tlul_reg_adapter: protocol checking and side-effect gating in front of a small
// register file. Register 0x00 is read/write, 0x04 counts reads (a read side
// effect), 0x08 rejects writes through reg_error, everything else is unmapped.
module tb_tlul_reg_adapter;
    import tlul_pkg::*;

    logic clk = 1'b0;
    logic arst_n = 1'b0;
    tl_h2d_t host;
    tl_d2h_t device;
    logic        reg_we;
    logic        reg_re;
    logic [7:0]  reg_addr;
    logic [31:0] reg_wdata;
    logic [3:0]  reg_be;
    logic [31:0] reg_rdata;
    logic        reg_error;

    logic [31:0] data_q;
    logic [31:0] read_count_q;
    int unsigned we_pulses;
    int unsigned re_pulses;

    always #5 clk = ~clk;

    tlul_reg_adapter #(.ADDR_WIDTH(8)) u_dut (
        .clk_i(clk), .arst_ni(arst_n), .host_i(host), .device_o(device),
        .reg_we_o(reg_we), .reg_re_o(reg_re), .reg_addr_o(reg_addr),
        .reg_wdata_o(reg_wdata), .reg_be_o(reg_be),
        .reg_rdata_i(reg_rdata), .reg_error_i(reg_error)
    );

    always_comb begin
        reg_rdata = 32'b0;
        reg_error = 1'b0;
        case (reg_addr)
            8'h00: reg_rdata = data_q;
            8'h04: reg_rdata = read_count_q;
            8'h08: reg_error = reg_we;
            default: reg_error = 1'b1;
        endcase
    end

    always_ff @(posedge clk or negedge arst_n) begin
        if (!arst_n) begin
            data_q <= '0;
            read_count_q <= '0;
            we_pulses <= 0;
            re_pulses <= 0;
        end else begin
            if (reg_we) we_pulses <= we_pulses + 1;
            if (reg_re) re_pulses <= re_pulses + 1;
            if (reg_we && !reg_error && reg_addr == 8'h00)
                for (int lane = 0; lane < 4; lane++)
                    if (reg_be[lane])
                        data_q[lane*8 +: 8] <= reg_wdata[lane*8 +: 8];
            if (reg_re && !reg_error && reg_addr == 8'h04)
                read_count_q <= read_count_q + 1;
        end
    end

    task automatic access(
        input logic [2:0] opcode, input logic [31:0] address, input logic [31:0] data,
        input logic [3:0] mask, input logic [1:0] size, input logic corrupt,
        output tl_d_chan_t response
    );
        @(negedge clk);
        host = '0;
        host.a_valid = 1'b1;
        host.a.opcode = opcode;
        host.a.size = size;
        host.a.source = 4'h9;
        host.a.address = address;
        host.a.mask = mask;
        host.a.data = data;
        host.a.corrupt = corrupt;
        #1;
        if (!device.a_ready)
            $fatal(1, "Adapter busy at request time");
        @(posedge clk);
        @(negedge clk);
        host.a_valid = 1'b0;
        if (!device.d_valid)
            $fatal(1, "Adapter gave no response");
        response = device.d;
        host.d_ready = 1'b1;
        @(posedge clk);
        @(negedge clk);
        host.d_ready = 1'b0;
        if (response.source != 4'h9)
            $fatal(1, "Adapter did not return the source");
    endtask

    tl_d_chan_t response;
    int unsigned we_before;
    int unsigned re_before;

    initial begin
        host = '0;
        repeat (2) @(posedge clk);
        arst_n = 1'b1;

        access(TL_A_PUT_FULL, 32'h4000_0000, 32'h1234_5678, 4'b1111, 2'd2, 1'b0, response);
        if (response.denied || response.opcode != TL_D_ACCESS_ACK)
            $fatal(1, "Full write denied");
        access(TL_A_GET, 32'h4000_0000, '0, 4'b1111, 2'd2, 1'b0, response);
        if (response.denied || response.opcode != TL_D_ACCESS_ACK_DATA || response.data != 32'h1234_5678)
            $fatal(1, "Read returned %08h", response.data);

        // Partial write touches only the enabled lanes
        access(TL_A_PUT_PARTIAL, 32'h4000_0000, 32'hAABB_CCDD, 4'b0101, 2'd2, 1'b0, response);
        if (response.denied)
            $fatal(1, "Partial write denied");
        access(TL_A_GET, 32'h4000_0000, '0, 4'b1111, 2'd2, 1'b0, response);
        if (response.data != 32'h12BB_56DD)
            $fatal(1, "Partial write gave %08h", response.data);

        // A read's side effect happens exactly once per read
        access(TL_A_GET, 32'h4000_0004, '0, 4'b1111, 2'd2, 1'b0, response);
        access(TL_A_GET, 32'h4000_0004, '0, 4'b1111, 2'd2, 1'b0, response);
        access(TL_A_GET, 32'h4000_0004, '0, 4'b1111, 2'd2, 1'b0, response);
        if (response.data != 32'd2)
            $fatal(1, "Third read of the counter returned %0d, expected 2", response.data);

        // Protocol violations: denied, zero data, and no pulse on the register side
        we_before = we_pulses;
        re_before = re_pulses;
        access(TL_A_PUT_FULL, 32'h4000_0000, 32'hFFFF_FFFF, 4'b1111, 2'd2, 1'b1, response);
        if (!response.denied) $fatal(1, "Corrupt write was not denied");
        access(TL_A_PUT_FULL, 32'h4000_0000, 32'hFFFF_FFFF, 4'b0011, 2'd2, 1'b0, response);
        if (!response.denied) $fatal(1, "Full write with a partial mask was not denied");
        access(TL_A_PUT_PARTIAL, 32'h4000_0000, 32'hFFFF_FFFF, 4'b0000, 2'd2, 1'b0, response);
        if (!response.denied) $fatal(1, "Partial write with an empty mask was not denied");
        access(TL_A_PUT_FULL, 32'h4000_0002, 32'hFFFF_FFFF, 4'b1111, 2'd2, 1'b0, response);
        if (!response.denied) $fatal(1, "Misaligned write was not denied");
        access(TL_A_PUT_FULL, 32'h4000_0000, 32'hFFFF_FFFF, 4'b0001, 2'd0, 1'b0, response);
        if (!response.denied) $fatal(1, "Byte write was not denied");
        access(TL_A_GET, 32'h4000_0004, '0, 4'b0011, 2'd2, 1'b0, response);
        if (!response.denied || response.data != 0) $fatal(1, "Read with a partial mask was not denied");
        access(3'b010, 32'h4000_0000, '0, 4'b1111, 2'd2, 1'b0, response);
        if (!response.denied) $fatal(1, "Unsupported opcode was not denied");
        if (we_pulses != we_before || re_pulses != re_before)
            $fatal(1, "Protocol violations reached the register side");
        access(TL_A_GET, 32'h4000_0000, '0, 4'b1111, 2'd2, 1'b0, response);
        if (response.data != 32'h12BB_56DD)
            $fatal(1, "A denied write changed the register: %08h", response.data);
        access(TL_A_GET, 32'h4000_0004, '0, 4'b1111, 2'd2, 1'b0, response);
        if (response.data != 32'd3)
            $fatal(1, "A denied read still counted: %0d", response.data);

        // The register block rejects an offset: denied, and no side effect
        access(TL_A_GET, 32'h4000_0040, '0, 4'b1111, 2'd2, 1'b0, response);
        if (!response.denied || response.data != 0) $fatal(1, "Unmapped read was not denied");
        access(TL_A_PUT_FULL, 32'h4000_0008, 32'h1, 4'b1111, 2'd2, 1'b0, response);
        if (!response.denied) $fatal(1, "Write rejected by the register block was not denied");

        $display("PASS: TileLink register adapter");
        $finish;
    end

    initial begin
        #100000;
        $fatal(1, "Register adapter test timed out");
    end
endmodule
