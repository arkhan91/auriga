`timescale 1ns/1ps

module tb_crc_parity_pipeline;
    logic [7:0] crc_data = '0;
    logic [7:0] crc_state = '0;
    logic [7:0] crc_next;
    logic [7:0] parity_data = 8'hA5;
    logic even_parity_in = 1'b0;
    logic odd_parity_in = 1'b1;
    logic even_parity;
    logic even_error;
    logic odd_parity;
    logic odd_error;

    logic clk = 1'b0;
    logic arst_n = 1'b0;
    logic valid_in = 1'b0;
    logic ready_in;
    logic [7:0] pipeline_data_in = '0;
    logic valid_out;
    logic ready_out = 1'b0;
    logic [7:0] pipeline_data_out;

    byte unsigned message [9] = '{
        8'h31, 8'h32, 8'h33, 8'h34, 8'h35, 8'h36, 8'h37, 8'h38, 8'h39
    };

    always #5 clk = ~clk;

    crc #(
        .CRC_WIDTH(8),
        .DATA_WIDTH(8),
        .POLYNOMIAL(8'h07)
    ) u_crc (
        .crc_i(crc_state),
        .data_i(crc_data),
        .crc_o(crc_next)
    );

    parity_checker #(.DATA_WIDTH(8), .ODD_PARITY(1'b0)) u_even_parity (
        .data_i(parity_data),
        .parity_i(even_parity_in),
        .parity_o(even_parity),
        .error_o(even_error)
    );

    parity_checker #(.DATA_WIDTH(8), .ODD_PARITY(1'b1)) u_odd_parity (
        .data_i(parity_data),
        .parity_i(odd_parity_in),
        .parity_o(odd_parity),
        .error_o(odd_error)
    );

    rv_pipeline #(.DATA_WIDTH(8), .STAGES(2)) u_pipeline (
        .clk_i(clk),
        .arst_ni(arst_n),
        .valid_i(valid_in),
        .ready_o(ready_in),
        .data_i(pipeline_data_in),
        .valid_o(valid_out),
        .ready_i(ready_out),
        .data_o(pipeline_data_out)
    );

    initial begin
        $dumpfile("wave.vcd");
        $dumpvars(0, tb_crc_parity_pipeline);

        crc_state = 8'h00;
        for (int i = 0; i < 9; i++) begin
            crc_data = message[i];
            #1;
            crc_state = crc_next;
        end
        #1;
        if (crc_state !== 8'hF4)
            $fatal(1, "CRC-8/ATM check value mismatch: expected F4, got %h", crc_state);

        #1;
        if (even_parity !== 1'b0 || even_error ||
            odd_parity !== 1'b1 || odd_error)
            $fatal(1, "Parity generator/checker rejected valid parity bits");
        even_parity_in = 1'b1;
        odd_parity_in = 1'b0;
        #1;
        if (!even_error || !odd_error)
            $fatal(1, "Parity checker did not detect flipped parity bits");

        repeat (2) @(posedge clk);
        #1;
        if (valid_out)
            $fatal(1, "Pipeline valid was not cleared by reset");
        arst_n = 1'b1;

        @(negedge clk);
        pipeline_data_in = 8'hA1;
        valid_in = 1'b1;
        if (!ready_in)
            $fatal(1, "Empty pipeline did not assert input ready");
        @(posedge clk);
        #1;
        if (valid_out)
            $fatal(1, "Two-stage pipeline produced data before two clock edges");
        @(negedge clk);
        valid_in = 1'b0;
        @(posedge clk);
        #1;
        if (!valid_out || pipeline_data_out !== 8'hA1)
            $fatal(1, "Pipeline did not deliver its input after two stages");

        @(negedge clk);
        ready_out = 1'b0;
        pipeline_data_in = 8'hB2;
        valid_in = 1'b1;
        @(posedge clk);
        @(negedge clk);
        valid_in = 1'b0;
        @(posedge clk);
        #1;
        if (!valid_out || pipeline_data_out !== 8'hA1 || ready_in)
            $fatal(1, "Pipeline did not hold output/backpressure when downstream stalled");

        @(negedge clk);
        pipeline_data_in = 8'hC3;
        valid_in = 1'b1;
        ready_out = 1'b1;
        #1;
        if (!ready_in)
            $fatal(1, "Pipeline failed to accept data while draining a full stage");
        @(posedge clk);
        #1;
        if (!valid_out || pipeline_data_out !== 8'hB2)
            $fatal(1, "Pipeline did not preserve FIFO order under backpressure");

        @(negedge clk);
        valid_in = 1'b0;
        @(posedge clk);
        #1;
        if (!valid_out || pipeline_data_out !== 8'hC3)
            $fatal(1, "Pipeline lost the final queued item");
        @(posedge clk);
        #1;
        if (valid_out)
            $fatal(1, "Pipeline valid did not clear after draining");

        $display("PASS: CRC-8 vector, even/odd parity errors, two-stage elastic pipeline");
        $finish;
    end

    initial begin
        #500;
        $fatal(1, "CRC/parity/pipeline testbench timed out");
    end
endmodule
