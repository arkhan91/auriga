`timescale 1ns/1ps

module tb_sequential;
    logic clk = 1'b0;
    logic arst_n = 1'b0;
    logic counter_enable = 1'b0;
    logic sync_input = 1'b0;
    logic [2:0] counter_value;
    logic sync_output;

    always #5 clk = ~clk;

    counter_up #(.DEPTH(5), .WIDTH(3)) u_counter (
        .clk_i(clk),
        .arst_ni(arst_n),
        .en_i(counter_enable),
        .data_o(counter_value)
    );

    sync_ff #(.LEVELS(3)) u_sync_ff (
        .clk_i(clk),
        .arst_ni(arst_n),
        .stream_i(sync_input),
        .stream_o(sync_output)
    );

    task automatic tick;
        @(posedge clk);
        #1;
    endtask

    initial begin
        $dumpfile("wave.vcd");
        $dumpvars(0, tb_sequential);

        tick();
        if (counter_value !== 3'd0 || sync_output !== 1'b0)
            $fatal(1, "Asynchronous reset did not initialize outputs");

        arst_n = 1'b1;
        counter_enable = 1'b1;
        tick();
        if (counter_value !== 3'd1)
            $fatal(1, "Counter failed to increment from zero");
        tick();
        if (counter_value !== 3'd2)
            $fatal(1, "Counter failed to increment to two");

        counter_enable = 1'b0;
        tick();
        if (counter_value !== 3'd2)
            $fatal(1, "Counter changed while disabled");

        counter_enable = 1'b1;
        tick();
        if (counter_value !== 3'd3)
            $fatal(1, "Counter failed to resume after enable");
        tick();
        if (counter_value !== 3'd4)
            $fatal(1, "Counter failed to reach depth minus one");
        tick();
        if (counter_value !== 3'd5)
            $fatal(1, "Counter failed to reach depth");
        tick();
        if (counter_value !== 3'd0)
            $fatal(1, "Counter failed to wrap at depth");

        sync_input = 1'b1;
        tick();
        if (sync_output !== 1'b0)
            $fatal(1, "Synchronizer propagated input before all stages");
        tick();
        if (sync_output !== 1'b0)
            $fatal(1, "Synchronizer propagated input before all stages");
        tick();
        if (sync_output !== 1'b1)
            $fatal(1, "Synchronizer failed to propagate input through all stages");

        sync_input = 1'b0;
        tick();
        tick();
        tick();
        if (sync_output !== 1'b0)
            $fatal(1, "Synchronizer failed to propagate falling input");

        arst_n = 1'b0;
        #1;
        if (counter_value !== 3'd0 || sync_output !== 1'b0)
            $fatal(1, "Asynchronous reset did not clear outputs immediately");

        $display("PASS: tb_sequential (counter enable/wrap, 3-stage synchronizer, reset)");
        $finish;
    end
endmodule
