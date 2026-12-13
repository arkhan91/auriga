// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
`timescale 1ns/1ps

module tb_sync_modules;
    logic wclk = 1'b0;
    logic rclk = 1'b0;
    logic sync_clk = 1'b0;
    logic edge_clk = 1'b0;

    logic warst_n = 1'b0;
    logic rarst_n = 1'b0;
    logic sync_arst_n = 1'b0;
    logic edge_arst_n = 1'b0;

    logic [7:0] async_data_in = '0;
    logic [7:0] async_data_out;
    logic sync_data_in = 1'b0;
    logic sync_data_out;
    logic edge_data_in = 1'b0;
    logic edge_data_out;
    logic edge_pulse;
    logic rising_edge;
    logic falling_edge;

    always #5 wclk = ~wclk;
    always #7 rclk = ~rclk;
    always #4 sync_clk = ~sync_clk;
    always #6 edge_clk = ~edge_clk;

    async_ff #(.WIDTH(8), .LEVELS(2)) u_async_ff (
        .wclk_i(wclk),
        .warst_ni(warst_n),
        .stream_i(async_data_in),
        .rclk_i(rclk),
        .rarst_ni(rarst_n),
        .stream_o(async_data_out)
    );

    sync_ff #(.LEVELS(2)) u_sync_ff (
        .clk_i(sync_clk),
        .arst_ni(sync_arst_n),
        .stream_i(sync_data_in),
        .stream_o(sync_data_out)
    );

    edge_detector #(.LEVELS(2)) u_edge_detector (
        .clk_i(edge_clk),
        .arst_ni(edge_arst_n),
        .data_i(edge_data_in),
        .data_o(edge_data_out),
        .pulse_o(edge_pulse),
        .rising_edge_o(rising_edge),
        .falling_edge_o(falling_edge)
    );

    initial begin
        $dumpfile("wave.vcd");
        $dumpvars(0, tb_sync_modules);

        repeat (2) @(posedge wclk);
        repeat (2) @(posedge rclk);
        repeat (2) @(posedge sync_clk);
        repeat (2) @(posedge edge_clk);
        #1;
        if (async_data_out !== 8'h00 || sync_data_out !== 1'b0 ||
            edge_data_out !== 1'b0 || edge_pulse !== 1'b0)
            $fatal(1, "Synchronizer or edge-detector reset outputs are not clear");

        warst_n = 1'b1;
        rarst_n = 1'b1;
        async_data_in = 8'hA5;
        repeat (5) @(posedge rclk);
        #1;
        if (async_data_out !== 8'hA5)
            $fatal(1, "async_ff transfer mismatch: expected A5, got %h", async_data_out);

        async_data_in = 8'h3C;
        repeat (5) @(posedge rclk);
        #1;
        if (async_data_out !== 8'h3C)
            $fatal(1, "async_ff second transfer mismatch: expected 3C, got %h",
                   async_data_out);

        rarst_n = 1'b0;
        #1;
        if (async_data_out !== 8'h00)
            $fatal(1, "async_ff read-domain reset did not clear output");

        sync_arst_n = 1'b1;
        @(negedge sync_clk);
        sync_data_in = 1'b1;
        @(posedge sync_clk);
        #1;
        if (sync_data_out !== 1'b0)
            $fatal(1, "sync_ff output changed before both stages propagated");
        @(posedge sync_clk);
        #1;
        if (sync_data_out !== 1'b1)
            $fatal(1, "sync_ff rising value failed to propagate through two stages");

        @(negedge sync_clk);
        sync_data_in = 1'b0;
        repeat (2) @(posedge sync_clk);
        #1;
        if (sync_data_out !== 1'b0)
            $fatal(1, "sync_ff falling value failed to propagate through two stages");

        edge_arst_n = 1'b1;
        @(negedge edge_clk);
        edge_data_in = 1'b1;
        repeat (2) @(posedge edge_clk);
        #1;
        if (edge_data_out !== 1'b1 || !rising_edge || !edge_pulse || falling_edge)
            $fatal(1, "edge_detector rising transition was not reported correctly");
        @(posedge edge_clk);
        #1;
        if (rising_edge || edge_pulse)
            $fatal(1, "edge_detector rising indication was not a single-cycle event");

        @(negedge edge_clk);
        edge_data_in = 1'b0;
        repeat (2) @(posedge edge_clk);
        #1;
        if (edge_data_out !== 1'b0 || !falling_edge || !edge_pulse || rising_edge)
            $fatal(1, "edge_detector falling transition was not reported correctly");
        @(posedge edge_clk);
        #1;
        if (falling_edge || edge_pulse)
            $fatal(1, "edge_detector falling indication was not a single-cycle event");

        $display("PASS: tb_sync_modules (async_ff, sync_ff latency, edge_detector events)");
        $finish;
    end

    initial begin
        #2000;
        $fatal(1, "synchronizer testbench timed out");
    end
endmodule
