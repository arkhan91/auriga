// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
`timescale 1ns/1ps

module tb_auriga_irq_ctrl;
    import tlul_pkg::*;

    localparam int NUM_SOURCES = 6;
    localparam logic [11:0] PENDING     = 12'h000;
    localparam logic [11:0] ENABLE      = 12'h004;
    localparam logic [11:0] TRIGGER     = 12'h008;
    localparam logic [11:0] THRESHOLD   = 12'h00C;
    localparam logic [11:0] CLAIM       = 12'h010;
    localparam logic [11:0] ACTIVE      = 12'h014;
    localparam logic [11:0] PENDING_SET = 12'h018;
    localparam logic [11:0] PRIORITY0   = 12'h080;

    logic clk = 1'b0;
    logic arst_n = 1'b0;
    tl_h2d_t host;
    tl_d2h_t device;
    logic [NUM_SOURCES-1:0] sources = '0;
    logic irq;
    logic [3:0] source_counter = 4'd0;

    always #5 clk = ~clk;

    auriga_irq_ctrl #(.NUM_SOURCES(NUM_SOURCES)) u_irq_ctrl (
        .clk_i(clk),
        .arst_ni(arst_n),
        .host_i(host),
        .device_o(device),
        .sources_i(sources),
        .irq_o(irq)
    );

    task automatic access(
        input logic [2:0] opcode,
        input logic [11:0] address,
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
        host.a.address = {20'h40005, address};
        host.a.mask = 4'b1111;
        host.a.data = data;
        host.d_ready = 1'b0;
        @(posedge clk);
        if (!device.a_ready)
            $fatal(1, "IRQ controller did not accept an idle request");
        @(negedge clk);
        host.a_valid = 1'b0;
        host.d_ready = 1'b1;
        if (!device.d_valid)
            $fatal(1, "IRQ controller did not respond");
        denied = device.d.denied;
        read_data = device.d.data;
        if (device.d.source != source_counter)
            $fatal(1, "IRQ controller did not preserve the source");
        @(posedge clk);
        @(negedge clk);
        host.d_ready = 1'b0;
        source_counter++;
    endtask

    task automatic rd(input logic [11:0] address, output logic [31:0] value);
        logic denied;
        access(TL_A_GET, address, '0, denied, value);
        if (denied)
            $fatal(1, "Read of IRQ register %03h was denied", address);
    endtask

    task automatic wr(input logic [11:0] address, input logic [31:0] value);
        logic denied;
        logic [31:0] ignored;
        access(TL_A_PUT_FULL, address, value, denied, ignored);
        if (denied)
            $fatal(1, "Write of IRQ register %03h was denied", address);
    endtask

    logic [31:0] data;
    logic denied;
    logic [31:0] ignored;

    initial begin
        host = '0;
        repeat (2) @(posedge clk);
        @(negedge clk);
        arst_n = 1'b1;

        // Defaults: nothing enabled, priority 1, threshold 0
        rd(PENDING, data);
        if (data != 0) $fatal(1, "Pending is not clear after reset");
        rd(ENABLE, data);
        if (data != 0) $fatal(1, "Enable is not clear after reset");
        rd(PRIORITY0 + 12'h8, data);
        if (data != 1) $fatal(1, "Default priority is not 1");

        // A disabled source pends but does not interrupt
        sources[2] = 1'b1;
        repeat (3) @(posedge clk);
        rd(PENDING, data);
        if (data != 32'b000100) $fatal(1, "Level source did not pend: %08h", data);
        if (irq) $fatal(1, "A disabled source raised the interrupt");
        wr(ENABLE, 32'b000100);
        @(posedge clk);
        #1;
        if (!irq) $fatal(1, "An enabled pending source did not raise the interrupt");

        // Claim returns the source number, takes it out of pending, and drops irq
        rd(CLAIM, data);
        if (data != 3) $fatal(1, "Claim returned %0d instead of 3", data);
        @(posedge clk);
        #1;
        if (irq) $fatal(1, "Interrupt stayed high after the claim");
        rd(ACTIVE, data);
        if (data != 32'b000100) $fatal(1, "Source is not in service: %08h", data);
        // The line is still high, but the source is in service: no second interrupt
        repeat (3) @(posedge clk);
        if (irq) $fatal(1, "A level source re-pended while in service");
        rd(CLAIM, data);
        if (data != 0) $fatal(1, "An empty claim returned %0d", data);

        // Completing while the line is still high pends it again
        wr(CLAIM, 32'd3);
        repeat (2) @(posedge clk);
        #1;
        if (!irq) $fatal(1, "A still-asserted level source did not pend again");
        sources[2] = 1'b0;
        rd(CLAIM, data);
        if (data != 3) $fatal(1, "Second claim returned %0d", data);
        wr(CLAIM, 32'd3);
        repeat (2) @(posedge clk);
        if (irq) $fatal(1, "Source pended after its line dropped");
        rd(ACTIVE, data);
        if (data != 0) $fatal(1, "Complete did not clear in-service state");

        // Priorities and ties: highest priority first, lowest number on a tie
        wr(ENABLE, 32'b111111);
        wr(PRIORITY0 + 12'h0, 32'd2);   // source 1
        wr(PRIORITY0 + 12'h4, 32'd5);   // source 2
        wr(PRIORITY0 + 12'h8, 32'd5);   // source 3
        wr(PRIORITY0 + 12'hC, 32'd1);   // source 4
        wr(PENDING_SET, 32'b001111);
        rd(CLAIM, data);
        if (data != 2) $fatal(1, "Highest priority with lowest number should be 2, got %0d", data);
        rd(CLAIM, data);
        if (data != 3) $fatal(1, "Next should be 3, got %0d", data);
        rd(CLAIM, data);
        if (data != 1) $fatal(1, "Next should be 1, got %0d", data);
        rd(CLAIM, data);
        if (data != 4) $fatal(1, "Next should be 4, got %0d", data);
        rd(CLAIM, data);
        if (data != 0) $fatal(1, "Nothing should be left, got %0d", data);
        for (int id = 1; id <= 4; id++)
            wr(CLAIM, 32'(id));

        // Threshold masks sources at or below it
        wr(THRESHOLD, 32'd2);
        wr(PENDING_SET, 32'b001111);
        rd(CLAIM, data);
        if (data != 2) $fatal(1, "Threshold test claim should be 2, got %0d", data);
        rd(CLAIM, data);
        if (data != 3) $fatal(1, "Threshold test claim should be 3, got %0d", data);
        rd(CLAIM, data);
        if (data != 0) $fatal(1, "Sources at or below the threshold must not be claimable");
        if (irq) $fatal(1, "Interrupt raised for a source below the threshold");
        wr(THRESHOLD, 32'd0);
        wr(CLAIM, 32'd2);
        wr(CLAIM, 32'd3);
        rd(CLAIM, data);
        if (data != 1) $fatal(1, "After lowering the threshold source 1 should be next, got %0d", data);
        rd(CLAIM, data);
        if (data != 4) $fatal(1, "Then source 4, got %0d", data);
        wr(CLAIM, 32'd1);
        wr(CLAIM, 32'd4);

        // Priority 0 disables a source
        wr(PRIORITY0 + 12'h10, 32'd0);  // source 5
        wr(PENDING_SET, 32'b010000);
        repeat (2) @(posedge clk);
        if (irq) $fatal(1, "Priority 0 did not disable the source");
        rd(CLAIM, data);
        if (data != 0) $fatal(1, "Priority 0 source was claimable");
        wr(PRIORITY0 + 12'h10, 32'd3);
        @(posedge clk);
        #1;
        if (!irq) $fatal(1, "Source did not fire after its priority was raised");
        rd(CLAIM, data);
        if (data != 5) $fatal(1, "Expected source 5, got %0d", data);
        wr(CLAIM, 32'd5);

        // Edge sources: one pend per rising edge, also while in service
        wr(TRIGGER, 32'b100000);        // source 6 is edge triggered
        sources[5] = 1'b1;
        @(posedge clk);
        @(posedge clk);
        sources[5] = 1'b0;
        repeat (2) @(posedge clk);
        rd(PENDING, data);
        if (data != 32'b100000) $fatal(1, "Edge did not pend: %08h", data);
        rd(CLAIM, data);
        if (data != 6) $fatal(1, "Expected source 6, got %0d", data);
        sources[5] = 1'b1;              // second event while in service
        repeat (2) @(posedge clk);
        rd(PENDING, data);
        if (data != 32'b100000) $fatal(1, "Edge during service was lost: %08h", data);
        sources[5] = 1'b0;
        wr(CLAIM, 32'd6);
        rd(CLAIM, data);
        if (data != 6) $fatal(1, "Pended edge was not delivered after complete");
        wr(CLAIM, 32'd6);
        rd(CLAIM, data);
        if (data != 0) $fatal(1, "A single edge delivered twice");

        // An edge source that simply stays high is one event, not a level
        sources[5] = 1'b1;
        repeat (3) @(posedge clk);
        rd(CLAIM, data);
        if (data != 6) $fatal(1, "Edge on a held line did not pend");
        wr(CLAIM, 32'd6);
        repeat (4) @(posedge clk);
        rd(CLAIM, data);
        if (data != 0) $fatal(1, "A held edge source pended again");
        sources[5] = 1'b0;

        // Out-of-range complete is harmless; denied accesses are denied
        wr(PENDING_SET, 32'b000001);
        rd(CLAIM, data);
        wr(CLAIM, 32'd9);
        wr(CLAIM, 32'd31);
        wr(CLAIM, 32'd0);
        rd(ACTIVE, data);
        if (data != 32'b000001) $fatal(1, "Out-of-range complete changed state: %08h", data);
        wr(CLAIM, 32'd1);
        access(TL_A_PUT_FULL, PENDING, 32'h0, denied, ignored);
        if (!denied) $fatal(1, "Write to PENDING was not denied");
        access(TL_A_PUT_FULL, ACTIVE, 32'h0, denied, ignored);
        if (!denied) $fatal(1, "Write to ACTIVE was not denied");
        access(TL_A_GET, PENDING_SET, '0, denied, data);
        if (!denied) $fatal(1, "Read of PENDING_SET was not denied");
        access(TL_A_GET, PRIORITY0 + 12'(4 * NUM_SOURCES), '0, denied, data);
        if (!denied) $fatal(1, "Priority beyond the last source was not denied");
        access(TL_A_GET, 12'h100, '0, denied, data);
        if (!denied) $fatal(1, "Unmapped offset was not denied");

        $display("PASS: Auriga interrupt controller");
        $finish;
    end

    initial begin
        #500000;
        $fatal(1, "Auriga interrupt controller test timed out");
    end
endmodule
