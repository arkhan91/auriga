`timescale 1ns/1ps

module tb_arbiter_extra;
    logic clk = 1'b0;
    logic arst_n = 1'b0;
    logic load = 1'b0;
    logic count_up = 1'b1;
    logic [3:0] load_data = '0;
    logic [3:0] count_data;
    logic overflow;
    logic [3:0] requests = '0;
    logic [3:0] grants;
    logic grant_valid;
    logic [2:0] weights [3:0];

    always #5 clk = ~clk;

    counter #(.WIDTH(4)) u_counter (
        .clk_i(clk),
        .arst_ni(arst_n),
        .en_i(1'b1),
        .load_i(load),
        .type_i(count_up),
        .data_i(load_data),
        .data_o(count_data),
        .over_flow_o(overflow)
    );

    priority_arbiter #(.NUM_PORTS(4), .ARB_MODE("FIXED")) u_arbiter (
        .clk_i(clk),
        .arst_ni(arst_n),
        .req_i(requests),
        .grant_o(grants),
        .grant_valid_o(grant_valid),
        .priority_p_i(weights)
    );

    task automatic tick;
        @(posedge clk);
        #1;
    endtask

    initial begin
        $dumpfile("wave.vcd");
        $dumpvars(0, tb_arbiter_extra);

        for (int i = 0; i < 4; i++)
            weights[i] = 3'd1;

        tick();
        arst_n = 1'b1;
        requests = 4'b0000;
        #1;
        if (grant_valid !== 1'b0 || grants !== 4'b0000)
            $fatal(1, "Arbiter granted with no active requests");

        requests = 4'b1010;
        #1;
        if (grant_valid !== 1'b1 || grants !== 4'b0010)
            $fatal(1, "Fixed-priority arbiter selected wrong requester: %b", grants);

        requests = 4'b0100;
        #1;
        if (grants !== 4'b0100)
            $fatal(1, "Arbiter failed to select the sole requester");

        tick();
        if (count_data !== 4'd1)
            $fatal(1, "Counter failed to count up");

        load = 1'b1;
        load_data = 4'hE;
        tick();
        load = 1'b0;
        if (count_data !== 4'hE)
            $fatal(1, "Counter load mismatch");

        count_up = 1'b0;
        tick();
        if (count_data !== 4'hD)
            $fatal(1, "Counter failed to count down");

        load = 1'b1;
        load_data = 4'hF;
        tick();
        load = 1'b0;
        count_up = 1'b1;
        tick();
        if (count_data !== 4'h0 || overflow !== 1'b1)
            $fatal(1, "Counter overflow flag or wrap value mismatch");

        $display("PASS: tb_arbiter_extra (counter up/down/load/overflow, fixed-priority arbiter)");
        $finish;
    end
endmodule
