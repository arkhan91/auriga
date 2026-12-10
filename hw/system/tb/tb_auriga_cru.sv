// SPDX-License-Identifier: MIT
// Copyright (c) 2026 arkhan91
`timescale 1ns/1ps

module tb_auriga_cru;
    import tlul_pkg::*;

    localparam logic [31:0] CRU_BASE = 32'hF000_0000;
    localparam logic [31:0] REG_STATUS = CRU_BASE + 32'h0000_0000;
    localparam logic [31:0] REG_RESET_CTRL = CRU_BASE + 32'h0000_0004;
    localparam logic [31:0] REG_CLOCK_CTRL = CRU_BASE + 32'h0000_0008;

    logic clk = 1'b0;
    logic arst_n = 1'b0;
    tl_h2d_t host;
    tl_d2h_t device;
    logic system_reset_n;
    logic core_reset_n;
    logic peripheral_reset_n;
    logic peripheral_clock_enable;
    logic response_denied;
    logic [31:0] response_data;
    logic [2:0] response_opcode;
    logic [3:0] source_counter = 4'd0;

    always #5 clk = ~clk;

    auriga_cru u_cru (
        .clk_i(clk),
        .arst_ni(arst_n),
        .host_i(host),
        .device_o(device),
        .system_reset_ni_o(system_reset_n),
        .core_reset_ni_o(core_reset_n),
        .peripheral_reset_ni_o(peripheral_reset_n),
        .peripheral_clock_enable_o(peripheral_clock_enable)
    );

    task automatic access(
        input logic [2:0] opcode,
        input logic [31:0] address,
        input logic [31:0] data,
        output logic denied,
        output logic [31:0] read_data
    );
        @(negedge clk);
        host.a_valid = 1'b1;
        host.a = '0;
        host.a.opcode = opcode;
        host.a.size = 2'd2;
        host.a.source = source_counter;
        host.a.address = address;
        host.a.mask = 4'b1111;
        host.a.data = data;
        host.d_ready = 1'b0;

        @(posedge clk);
        if (!device.a_ready)
            $fatal(1, "CRU did not accept an idle request");

        @(negedge clk);
        host.a_valid = 1'b0;
        host.d_ready = 1'b1;
        if (!device.d_valid)
            $fatal(1, "CRU did not return a response");
        denied = device.d.denied;
        read_data = device.d.data;
        response_opcode = device.d.opcode;
        if (device.d.source != source_counter)
            $fatal(1, "CRU did not preserve the TileLink source");

        @(posedge clk);
        @(negedge clk);
        host.d_ready = 1'b0;
        source_counter++;
    endtask

    logic denied;
    logic [31:0] data;

    initial begin
        host = '0;
        repeat (2) @(posedge clk);
        @(negedge clk);
        arst_n = 1'b1;
        repeat (2) @(posedge clk);
        #1;
        if (!system_reset_n || !core_reset_n || !peripheral_reset_n ||
            !peripheral_clock_enable)
            $fatal(1, "CRU reset defaults or release sequencing failed");

        access(TL_A_GET, REG_STATUS, '0, denied, data);
        if (denied || response_opcode != TL_D_ACCESS_ACK_DATA ||
            data[0] != 1'b1 || data[3] != 1'b1)
            $fatal(1, "CRU status read failed: denied=%b data=%h", denied, data);

        access(TL_A_PUT_FULL, REG_CLOCK_CTRL, 32'b0, denied, data);
        if (denied || peripheral_clock_enable)
            $fatal(1, "Peripheral clock enable could not be disabled");
        access(TL_A_PUT_FULL, REG_CLOCK_CTRL, 32'b1, denied, data);
        if (denied || !peripheral_clock_enable)
            $fatal(1, "Peripheral clock enable could not be restored");

        access(TL_A_PUT_FULL, REG_RESET_CTRL, 32'h2, denied, data);
        if (denied || peripheral_reset_n)
            $fatal(1, "Peripheral reset could not be asserted");
        access(TL_A_GET, REG_STATUS, '0, denied, data);
        if (denied || data[2] != 1'b1)
            $fatal(1, "CRU status did not report asserted peripheral reset");
        access(TL_A_PUT_FULL, REG_RESET_CTRL, 32'h0, denied, data);
        if (denied || !peripheral_reset_n)
            $fatal(1, "Peripheral reset could not be released");

        access(TL_A_PUT_FULL, REG_RESET_CTRL, 32'h1, denied, data);
        if (denied || core_reset_n)
            $fatal(1, "Core reset command did not pulse reset after response");
        @(negedge clk);
        if (!core_reset_n)
            $fatal(1, "Core reset command did not self-clear");

        access(TL_A_GET, CRU_BASE + 32'h0000_000C, '0, denied, data);
        if (!denied)
            $fatal(1, "Unimplemented CRU register was not denied");

        @(negedge clk);
        arst_n = 1'b0;
        #1;
        if (system_reset_n || core_reset_n || peripheral_reset_n)
            $fatal(1, "External reset was not asserted asynchronously");
        repeat (2) @(posedge clk);
        @(negedge clk);
        arst_n = 1'b1;
        @(posedge clk);
        #1;
        if (system_reset_n || core_reset_n || peripheral_reset_n)
            $fatal(1, "CRU reset was released before the synchronizer completed");
        @(posedge clk);
        #1;
        if (!system_reset_n || !core_reset_n || !peripheral_reset_n ||
            !peripheral_clock_enable)
            $fatal(1, "CRU reset outputs did not release synchronously");

        $display("PASS: Auriga TileLink clock/reset controller");
        $finish;
    end

    initial begin
        #100000;
        $fatal(1, "Auriga CRU test timed out");
    end
endmodule
