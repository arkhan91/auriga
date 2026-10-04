`timescale 1ns/1ps

module tb_apb_extra;
    localparam int NUM_MASTERS = 2;
    localparam int NUM_SLAVES = 4;
    logic clk = 1'b0;
    logic reset_n = 1'b0;
    logic [NUM_MASTERS-1:0][11:0] master_addr = '0;
    logic [NUM_MASTERS-1:0][31:0] master_wdata = '0;
    logic [NUM_MASTERS-1:0] master_write = '0;
    logic [NUM_MASTERS-1:0] master_valid = '0;
    logic [NUM_MASTERS-1:0] master_ready;
    logic [NUM_MASTERS-1:0][31:0] master_rdata;
    logic [NUM_SLAVES-1:0][11:0] slave_addr;
    logic [NUM_SLAVES-1:0][31:0] slave_wdata;
    logic [NUM_SLAVES-1:0] slave_write;
    logic [NUM_SLAVES-1:0] slave_valid;
    logic [NUM_SLAVES-1:0] slave_select;
    logic [NUM_SLAVES-1:0] slave_ready = '1;
    logic [NUM_SLAVES-1:0][31:0] slave_rdata = '0;

    always #5 clk = ~clk;

    apb_interconnect_lite #(
        .NUM_MASTERS(NUM_MASTERS),
        .NUM_SLAVES(NUM_SLAVES),
        .ADDR_WIDTH(12),
        .DATA_WIDTH(32)
    ) u_apb (
        .pclk_i(clk),
        .presetn_i(reset_n),
        .paddr_m(master_addr),
        .pwdata_m(master_wdata),
        .pwrite_m(master_write),
        .pvalid_m(master_valid),
        .pready_m(master_ready),
        .prdata_m(master_rdata),
        .paddr_s(slave_addr),
        .pwdata_s(slave_wdata),
        .pwrite_s(slave_write),
        .pvalid_s(slave_valid),
        .psel_s(slave_select),
        .pready_s(slave_ready),
        .prdata_s(slave_rdata)
    );

    initial begin
        $dumpfile("wave.vcd");
        $dumpvars(0, tb_apb_extra);

        master_addr[0] = 12'h120;
        master_wdata[0] = 32'h1234_ABCD;
        master_write[0] = 1'b1;
        master_valid[0] = 1'b1;
        repeat (2) @(posedge clk);
        #1;
        reset_n = 1'b1;
        repeat (2) @(posedge clk);
        #1;
        if (slave_valid == '0)
            $fatal(1, "APB interconnect did not route a valid master request");
        if (slave_addr[0] !== master_addr[0] || slave_wdata[0] !== master_wdata[0])
            $fatal(1, "APB interconnect did not forward address/data to slave zero");
        if (!master_ready[0])
            $fatal(1, "APB interconnect did not return ready to granted master");

        $display("PASS: tb_apb_extra (APB request routing and ready response)");
        $finish;
    end
endmodule
