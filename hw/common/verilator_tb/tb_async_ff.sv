`timescale 1ns/1ps

module tb_async_ff;
    logic wclk = 1'b0;
    logic rclk = 1'b0;
    logic warst_n = 1'b0;
    logic rarst_n = 1'b0;
    logic [7:0] stream_in = '0;
    logic [7:0] stream_out;

    always #5 wclk = ~wclk;
    always #7 rclk = ~rclk;

    async_ff #(.LEVELS(2), .WIDTH(8)) u_async_ff (
        .wclk_i(wclk),
        .warst_ni(warst_n),
        .stream_i(stream_in),
        .rclk_i(rclk),
        .rarst_ni(rarst_n),
        .stream_o(stream_out)
    );

    initial begin
        $dumpfile("wave.vcd");
        $dumpvars(0, tb_async_ff);

        #1;
        if (stream_out !== 8'h00)
            $fatal(1, "Read-domain reset failed to clear output");

        warst_n = 1'b1;
        rarst_n = 1'b1;
        stream_in = 8'hA5;
        repeat (6) @(posedge rclk);
        #1;
        if (stream_out !== 8'hA5)
            $fatal(1, "First CDC transfer mismatch: expected A5, got %h", stream_out);

        stream_in = 8'h3C;
        repeat (6) @(posedge rclk);
        #1;
        if (stream_out !== 8'h3C)
            $fatal(1, "Second CDC transfer mismatch: expected 3C, got %h", stream_out);

        rarst_n = 1'b0;
        #1;
        if (stream_out !== 8'h00)
            $fatal(1, "Asynchronous read reset failed to clear output");

        $display("PASS: tb_async_ff (different clocks, data transfer, read reset)");
        $finish;
    end
endmodule
