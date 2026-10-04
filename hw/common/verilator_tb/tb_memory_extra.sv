`timescale 1ns/1ps

module tb_memory_extra;
    logic wclk = 1'b0;
    logic rclk = 1'b0;
    logic rst_n = 1'b0;
    logic write_enable = 1'b0;
    logic read_enable = 1'b0;
    logic [7:0] write_data = '0;
    logic [7:0] read_data;
    logic full;
    logic empty;
    logic memory_clk = 1'b0;
    logic memory_write_enable = 1'b0;
    logic memory_read_enable = 1'b0;
    logic [1:0] memory_address = '0;
    logic [7:0] memory_write_data = '0;
    logic [7:0] sram_read_data;
    logic [7:0] dp_read_data;
    logic fifo_write_enable = 1'b0;
    logic fifo_read_enable = 1'b0;
    logic [7:0] fifo_write_data = '0;
    logic fifo_full;
    logic fifo_empty;

    always #5 wclk = ~wclk;
    always #7 rclk = ~rclk;
    always #4 memory_clk = ~memory_clk;

    async_fifo #(.DATA_WIDTH(8), .FIFO_DEPTH(4)) u_async_fifo (
        .wr_clk(wclk),
        .rd_clk(rclk),
        .rst_n(rst_n),
        .wr_en(write_enable),
        .rd_en(read_enable),
        .wr_data(write_data),
        .rd_data(read_data),
        .full(full),
        .empty(empty)
    );

    sram #(.DATA_WIDTH(8), .DEPTH(4)) u_sram (
        .clk_i(memory_clk),
        .req_i(1'b1),
        .we_i(memory_write_enable),
        .addr_i(memory_address),
        .wdata_i(memory_write_data),
        .be_i(8'hFF),
        .rdata_o(sram_read_data)
    );

    dp_memory #(.DATA_WIDTH(8), .DEPTH(4)) u_dp_memory (
        .clk_i(memory_clk),
        .we_i(memory_write_enable),
        .wdata_i(memory_write_data),
        .waddr_i(memory_address),
        .re_i(memory_read_enable),
        .raddr_i(memory_address),
        .rdata_o(dp_read_data)
    );

    fifo_scd #(.WIDTH(8), .DEPTH(4)) u_fifo_scd (
        .wclk_i(memory_clk),
        .warst_ni(rst_n),
        .wdata_i(fifo_write_data),
        .wen_i(fifo_write_enable),
        .full_o(fifo_full),
        .fifo_almost_full_o(),
        .overflow_o(),
        .rclk_i(memory_clk),
        .rarst_ni(rst_n),
        .ren_i(fifo_read_enable),
        .rdata_o(),
        .empty_o(fifo_empty),
        .fifo_almost_empty_o(),
        .underflow_o()
    );

    initial begin
        $dumpfile("wave.vcd");
        $dumpvars(0, tb_memory_extra);

        rst_n = 1'b0;
        #1;
        if (empty !== 1'b1)
            $fatal(1, "Async FIFO should reset empty");

        rst_n = 1'b1;
        memory_address = 2'd1;
        memory_write_data = 8'h5A;
        memory_write_enable = 1'b1;
        memory_read_enable = 1'b1;
        @(posedge memory_clk);
        #1;
        memory_write_enable = 1'b0;
        @(posedge memory_clk);
        #1;
        memory_read_enable = 1'b0;
        if (dp_read_data !== 8'h5A)
            $fatal(1, "Dual-port memory readback mismatch: got %h", dp_read_data);

        memory_write_enable = 1'b1;
        @(posedge memory_clk);
        #1;
        memory_write_enable = 1'b0;
        @(posedge memory_clk);
        #1;
        if (sram_read_data !== 8'h5A)
            $fatal(1, "SRAM readback mismatch: got %h", sram_read_data);

        if (fifo_empty !== 1'b1)
            $fatal(1, "Single-clock FIFO should reset empty");
        fifo_write_data = 8'hA1;
        fifo_write_enable = 1'b1;
        repeat (4) @(posedge memory_clk);
        #1;
        fifo_write_enable = 1'b0;
        if (fifo_full !== 1'b1)
            $fatal(1, "Single-clock FIFO did not assert full after filling");

        write_data = 8'hD2;
        write_enable = 1'b1;
        @(posedge wclk);
        #1;
        write_enable = 1'b0;
        repeat (4) @(posedge rclk);
        #1;
        if (empty !== 1'b0)
            $fatal(1, "Async FIFO did not expose written data");

        read_enable = 1'b1;
        @(posedge rclk);
        #1;
        read_enable = 1'b0;
        if (read_data !== 8'hD2)
            $fatal(1, "Async FIFO read mismatch: got %h", read_data);

        $display("PASS: tb_memory_extra (async_fifo write/read)");
        $finish;
    end
endmodule
