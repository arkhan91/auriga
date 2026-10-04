`timescale 1ns/1ps

module tb_utility_extra;
    logic clk = 1'b0;
    logic arst_n = 1'b1;
    logic enable = 1'b0;
    logic [7:0] data_poly_1d;
    logic [7:0] data_poly_07;

    always #5 clk = ~clk;

    lfsr #(
        .LFSR_WIDTH(8),
        .DATA_WIDTH(8),
        .POLYNOMIAL(8'h1D),
        .SEED(8'hDE)
    ) u_lfsr_poly_1d (
        .clk_i(clk),
        .arst_ni(arst_n),
        .en_i(enable),
        .data_o(data_poly_1d)
    );

    lfsr #(
        .LFSR_WIDTH(8),
        .DATA_WIDTH(8),
        .POLYNOMIAL(8'h07),
        .SEED(8'hDE)
    ) u_lfsr_poly_07 (
        .clk_i(clk),
        .arst_ni(arst_n),
        .en_i(enable),
        .data_o(data_poly_07)
    );

    initial begin
        $dumpfile("wave.vcd");
        $dumpvars(0, tb_utility_extra);

        #1;
        arst_n = 1'b0;
        #1;
        if (data_poly_1d !== 8'hDE || data_poly_07 !== 8'hDE)
            $fatal(1, "LFSR reset seed mismatch: poly1d=%h poly07=%h",
                   data_poly_1d, data_poly_07);

        arst_n = 1'b1;
        repeat (2) @(posedge clk);
        #1;
        if (data_poly_1d !== 8'hDE || data_poly_07 !== 8'hDE)
            $fatal(1, "LFSR advanced while disabled");

        enable = 1'b1;
        @(posedge clk);
        #1;
        if (data_poly_1d !== 8'hBD || data_poly_07 !== 8'hBC)
            $fatal(1, "Polynomial-dependent LFSR step mismatch: poly1d=%h poly07=%h",
                   data_poly_1d, data_poly_07);

        arst_n = 1'b0;
        #1;
        if (data_poly_1d !== 8'hDE || data_poly_07 !== 8'hDE)
            $fatal(1, "Asynchronous LFSR reset did not reload its parameterized seed");

        $display("PASS: tb_utility_extra (LFSR seed, enable, taps, and asynchronous reset)");
        $finish;
    end

    initial begin
        #200;
        $fatal(1, "LFSR testbench timed out");
    end
endmodule
