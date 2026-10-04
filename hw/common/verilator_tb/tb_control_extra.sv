`timescale 1ns/1ps

module tb_control_extra;
    logic clk_a = 1'b0;
    logic clk_b = 1'b0;
    logic clk = 1'b0;
    logic clk_out;
    logic clk_switched;
    logic [1:0] selected_clock;
    logic sel_i = 1'b0;
    logic rst_n = 1'b0;
    logic counter_rst_n = 1'b0;
    logic enable = 1'b0;
    logic load = 1'b0;
    logic count_up = 1'b1;
    logic [2:0] load_value = '0;
    logic [2:0] count_value;
    logic overflow;
    logic src_pulse = 1'b0;
    logic pulse_out;
    logic [1:0] synced_resets;
    bit saw_switched_clock = 1'b0;

    always #5 clk_a = ~clk_a;
    always #7 clk_b = ~clk_b;
    always #4 clk = ~clk;
    wire [1:0] reset_clocks = {clk_b, clk_a};

    clock_mux #(.NUM_CLOCKS(2)) u_clock_mux (
        .clk_in(selected_clock),
        .sel(sel_i),
        .clk_out(clk_out)
    );

    clk_switch u_clk_switch (
        .clk_a_i(clk_a),
        .clk_b_i(clk_b),
        .sel_i(sel_i),
        .rst_ni(rst_n),
        .clk_o(clk_switched)
    );

    counter_val #(.DEPTH(4), .WIDTH(3)) u_counter_val (
        .clk_i(clk),
        .arst_ni(counter_rst_n),
        .en_i(enable),
        .load_i(load),
        .type_i(count_up),
        .data_i(load_value),
        .data_o(count_value),
        .over_flow_o(overflow)
    );

    pulse_sync u_pulse_sync (
        .wclk_i(clk_a),
        .warst_ni(rst_n),
        .wpulse_i(src_pulse),
        .rclk_i(clk_b),
        .rarst_ni(rst_n),
        .pulse_o(pulse_out)
    );

    reset_sync #(.NUM_DOMAINS(2), .LEVELS(2)) u_reset_sync (
        .arst_ni(rst_n),
        .clk_i(reset_clocks),
        .arst_no(synced_resets)
    );

    always @(posedge clk_b) begin
        if (clk_switched)
            saw_switched_clock <= 1'b1;
    end

    task automatic tick;
        @(posedge clk);
        #1;
    endtask

    initial begin
        $dumpfile("wave.vcd");
        $dumpvars(0, tb_control_extra);

        selected_clock = 2'b00;
        #1;
        if (synced_resets !== 2'b00)
            $fatal(1, "Reset synchronizer did not assert reset");

        rst_n = 1'b1;
        repeat (5) @(posedge clk_a);
        repeat (5) @(posedge clk_b);
        #1;
        if (synced_resets !== 2'b11)
            $fatal(1, "Reset synchronizer failed to release both domains");

        counter_rst_n = 1'b1;
        enable = 1'b1;
        tick();
        if (count_value !== 3'd1)
            $fatal(1, "counter_val failed to increment");
        tick();
        tick();
        tick();
        tick();
        if (count_value !== 3'd0 || overflow !== 1'b0)
            $fatal(1, "counter_val failed to wrap at DEPTH");

        load = 1'b1;
        load_value = 3'd2;
        tick();
        load = 1'b0;
        if (count_value !== 3'd2)
            $fatal(1, "counter_val failed to load");

        selected_clock = 2'b01;
        #1;
        if (clk_out !== 1'b1)
            $fatal(1, "clock_mux failed to select clock input zero");
        selected_clock = 2'b00;
        #1;
        sel_i = 1'b1;
        #1;
        selected_clock = 2'b10;
        #1;
        if (clk_out !== 1'b1)
            $fatal(1, "clock_mux failed to select clock input one");
        selected_clock = 2'b00;
        #1;

        sel_i = 1'b0;
        repeat (4) @(negedge clk_a);
        if (!saw_switched_clock)
            $fatal(1, "clk_switch did not pass the selected source clock");

        src_pulse = 1'b1;
        @(posedge clk_a);
        src_pulse = 1'b0;
        repeat (5) @(posedge clk_a);
        if (pulse_out !== 1'b0)
            $fatal(1, "pulse_sync output did not return low after its pulse");

        $display("PASS: tb_control_extra (counter_val, clock_mux, clk_switch, pulse_sync, reset_sync)");
        $finish;
    end
endmodule
