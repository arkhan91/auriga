`timescale 1ns/1ps

module tb_cdc_extra;
    logic wclk = 1'b0;
    logic rclk = 1'b0;
    logic warst_n = 1'b0;
    logic rarst_n = 1'b0;
    logic [7:0] stream_in = '0;
    logic enable_in = 1'b0;
    logic [7:0] stream_en_out;
    logic enable_out;
    logic [7:0] stream_ack_out;
    logic enable_ack_out;
    logic acknowledge;
    logic [7:0] bus_in = '0;
    logic write_pulse = 1'b0;
    logic write_ack;
    logic [7:0] bus_out;
    logic read_pulse;
    logic saw_read_pulse = 1'b0;

    always #5 wclk = ~wclk;
    always #7 rclk = ~rclk;
    always @(posedge rclk) begin
        if (read_pulse)
            saw_read_pulse <= 1'b1;
    end

    async_ff_en #(.LEVELS(2), .WIDTH(8)) u_async_ff_en (
        .wclk_i(wclk),
        .warst_ni(warst_n),
        .stream_i(stream_in),
        .en_i(enable_in),
        .rclk_i(rclk),
        .rarst_ni(rarst_n),
        .stream_o(stream_en_out),
        .en_o(enable_out)
    );

    async_ff_en_ack #(.LEVELS(2), .WIDTH(8)) u_async_ff_en_ack (
        .wclk_i(wclk),
        .warst_ni(warst_n),
        .stream_i(stream_in),
        .en_i(enable_in),
        .ack_o(acknowledge),
        .rclk_i(rclk),
        .rarst_ni(rarst_n),
        .stream_o(stream_ack_out),
        .en_o(enable_ack_out)
    );

    bus_sync #(.LEVELS(2), .WIDTH(8)) u_bus_sync (
        .wclk_i(wclk),
        .warst_ni(warst_n),
        .stream_i(bus_in),
        .wpulse_i(write_pulse),
        .wack_o(write_ack),
        .rclk_i(rclk),
        .rarst_ni(rarst_n),
        .stream_o(bus_out),
        .pulse_o(read_pulse)
    );

    initial begin
        $dumpfile("wave.vcd");
        $dumpvars(0, tb_cdc_extra);

        #1;
        if (stream_en_out !== 8'h00 || stream_ack_out !== 8'h00 || bus_out !== 8'h00)
            $fatal(1, "CDC module reset outputs were not clear");

        warst_n = 1'b1;
        rarst_n = 1'b1;
        stream_in = 8'hA6;
        enable_in = 1'b1;
        bus_in = 8'h3C;
        write_pulse = 1'b1;
        @(posedge wclk);
        #1;
        write_pulse = 1'b0;

        repeat (8) @(posedge rclk);
        #1;
        if (stream_en_out !== 8'hA6)
            $fatal(1, "async_ff_en data transfer mismatch: got %h", stream_en_out);
        if (stream_ack_out !== 8'hA6)
            $fatal(1, "async_ff_en_ack data transfer mismatch: got %h", stream_ack_out);
        if (enable_out !== 1'b1 || enable_ack_out !== 1'b1)
            $fatal(1, "Enabled CDC transfer did not propagate its enable: en=%b ack_en=%b",
                   enable_out, enable_ack_out);
        if (acknowledge !== 1'b1)
            $fatal(1, "async_ff_en_ack did not assert its acknowledgement");
        if (bus_out !== 8'h3C)
            $fatal(1, "bus_sync data transfer mismatch: got %h", bus_out);
        if (!write_ack || !saw_read_pulse)
            $fatal(1, "bus_sync did not complete its request/acknowledge handshake");

        write_pulse = 1'b0;
        enable_in = 1'b0;
        $display("PASS: tb_cdc_extra (async_ff_en, async_ff_en_ack, bus_sync)");
        $finish;
    end
endmodule
