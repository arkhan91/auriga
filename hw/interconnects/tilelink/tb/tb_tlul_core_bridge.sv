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

    // Second bridge, behind slow slaves, for the flush test.
    logic flush = 1'b0;
    logic [31:0] slow_value;
    logic inst_req2 = 1'b0;
    logic [31:0] inst_addr2 = '0;
    logic inst_busy2, inst_valid2, inst_grant2, inst_error2;
    logic [31:0] inst_data2;
    logic data_req2 = 1'b0;
    logic data_read2 = 1'b0;
    logic [31:0] data_addr2 = '0;
    logic data_grant2, data_error2;
    logic [31:0] data_rdata2;
    tl_h2d_t inst_host2, data_host2;
    tl_d2h_t inst_device2, data_device2;
    // The bridge has no data-side busy output; the slave's pending response stands for it.
    logic data_busy2;
    assign data_busy2 = data_slave.pending;

    always #5 clk = ~clk;

    tlul_core_bridge u_bridge2 (
        .clk_i(clk), .arst_ni(rst_n), .flush_i(flush),
        .inst_req_i(inst_req2), .inst_addr_i(inst_addr2),
        .inst_busy_o(inst_busy2),
        .inst_grant_o(inst_grant2), .inst_data_o(inst_data2),
        .inst_valid_o(inst_valid2), .inst_error_o(inst_error2),
        .inst_tl_o(inst_host2), .inst_tl_i(inst_device2),
        .data_req_i(data_req2), .data_addr_i(data_addr2),
        .data_wdata_i(32'b0), .data_wstrb_i(4'b0),
        .data_read_i(data_read2), .data_write_i(1'b0),
        .data_grant_o(data_grant2), .data_rdata_o(data_rdata2),
        .data_error_o(data_error2), .data_tl_o(data_host2),
        .data_tl_i(data_device2)
    );
    tb_slow_slave #(.LATENCY(6)) inst_slave (
        .clk_i(clk), .arst_ni(rst_n), .host_i(inst_host2), .device_o(inst_device2),
        .value_i(slow_value)
    );
    tb_slow_slave #(.LATENCY(6)) data_slave (
        .clk_i(clk), .arst_ni(rst_n), .host_i(data_host2), .device_o(data_device2),
        .value_i(slow_value)
    );

    tlul_core_bridge u_bridge (
        .clk_i(clk), .arst_ni(rst_n), .flush_i(flush),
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

        // ---- Core reset while requests are in flight ------------------
        // The slow slaves answer 6 cycles after the request, so the 2-cycle flush ends before
        // the response arrives: the stale value must be dropped and the fabric must not hang.
        slow_value = 32'hAAAA_0001;
        inst_req2 = 1'b1;
        inst_addr2 = 32'h0000_0100;
        data_req2 = 1'b1;
        data_read2 = 1'b1;
        data_addr2 = 32'h0000_0200;
        while (!(inst_busy2 && data_busy2)) @(negedge clk);
        flush = 1'b1;
        inst_req2 = 1'b0;
        data_req2 = 1'b0;
        repeat (2) @(negedge clk);
        slow_value = 32'hBBBB_0002;
        flush = 1'b0;
        inst_req2 = 1'b1;
        data_req2 = 1'b1;
        begin
            int guard = 0;
            while (!(inst_valid2 && data_grant2) && guard < 100) begin
                @(negedge clk);
                guard++;
            end
            if (guard >= 100)
                $fatal(1, "The bridge never recovered after a core reset with requests in flight");
        end
        if (inst_data2 !== 32'hBBBB_0002 || data_rdata2 !== 32'hBBBB_0002)
            $fatal(1, "Stale response after a core reset: inst %h data %h", inst_data2, data_rdata2);
        inst_req2 = 1'b0;
        data_req2 = 1'b0;
        repeat (10) @(negedge clk);
        if (inst_slave.responses_taken != inst_slave.requests_accepted ||
            data_slave.responses_taken != data_slave.requests_accepted)
            $fatal(1, "A response is still pending in the fabric: inst %0d/%0d data %0d/%0d",
                   inst_slave.responses_taken, inst_slave.requests_accepted,
                   data_slave.responses_taken, data_slave.requests_accepted);
        if (inst_slave.requests_accepted != 2 || data_slave.requests_accepted != 2)
            $fatal(1, "Expected the flushed and the repeated request on each port");

        $display("PASS: TileLink core instruction/data bridge");
        $finish;
    end

    initial begin
        #100000;
        $fatal(1, "TileLink core bridge test timed out");
    end
endmodule

// One-request-at-a-time TileLink slave that answers LATENCY cycles after the request with the
// value present at the request, and holds the response until it is taken.
module tb_slow_slave #(
    parameter int LATENCY = 6
) (
    input  logic              clk_i,
    input  logic              arst_ni,
    input  tlul_pkg::tl_h2d_t host_i,
    output tlul_pkg::tl_d2h_t device_o,
    input  logic [31:0]       value_i
);
    import tlul_pkg::*;

    logic        pending = 1'b0;
    int          countdown = 0;
    logic [31:0] value_q = '0;
    tl_a_chan_t  request_q = '0;
    int          requests_accepted = 0;
    int          responses_taken = 0;

    always_comb begin
        device_o = '0;
        device_o.a_ready = !pending;
        device_o.d_valid = pending && countdown == 0;
        device_o.d.opcode = (request_q.opcode == TL_A_GET) ? TL_D_ACCESS_ACK_DATA : TL_D_ACCESS_ACK;
        device_o.d.size = request_q.size;
        device_o.d.source = request_q.source;
        device_o.d.data = value_q;
    end

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            pending <= 1'b0;
        end else if (host_i.a_valid && device_o.a_ready) begin
            pending <= 1'b1;
            countdown <= LATENCY;
            value_q <= value_i;
            request_q <= host_i.a;
            requests_accepted <= requests_accepted + 1;
        end else if (pending) begin
            if (countdown != 0) begin
                countdown <= countdown - 1;
            end else if (host_i.d_ready) begin
                pending <= 1'b0;
                responses_taken <= responses_taken + 1;
            end
        end
    end
endmodule
