`timescale 1ns/1ps

module tb_buffer_extra;
    localparam int DATA_WIDTH = 8;
    localparam int NUM_PORTS = 4;

    logic clk = 1'b0;
    logic arst_n = 1'b0;
    logic [$clog2(NUM_PORTS)-1:0] mux_select = '0;
    logic [NUM_PORTS-1:0][DATA_WIDTH-1:0] mux_inputs = '0;
    logic [DATA_WIDTH-1:0] mux_result;
    logic [DATA_WIDTH-1:0] demux_input = '0;
    logic [$clog2(NUM_PORTS)-1:0] demux_select = '0;
    logic [NUM_PORTS-1:0][DATA_WIDTH-1:0] demux_results;
    logic [NUM_PORTS-1:0] demux_valid;
    logic [NUM_PORTS-1:0] input_valid = '0;
    logic [NUM_PORTS-1:0] input_ready;
    logic [NUM_PORTS-1:0][DATA_WIDTH-1:0] input_data = '0;
    logic output_valid;
    logic output_ready = 1'b0;
    logic [DATA_WIDTH-1:0] output_data;
    logic [$clog2(NUM_PORTS)-1:0] source_port;
    logic write_enable = 1'b0;
    logic [3:0] write_address = '0;
    logic [DATA_WIDTH-1:0] write_data = '0;
    logic [3:0] read_address = '0;
    logic [DATA_WIDTH-1:0] read_data;

    always #5 clk = ~clk;

    mux_pipe #(.DATA_WIDTH(DATA_WIDTH), .NUM_PORTS(NUM_PORTS), .LATENCY(1)) u_mux_pipe (
        .clk_i(clk),
        .arst_ni(arst_n),
        .sel_i(mux_select),
        .data_i(mux_inputs),
        .data_o(mux_result)
    );

    demux_pipe #(.DATA_WIDTH(DATA_WIDTH), .NUM_PORTS(NUM_PORTS), .LATENCY(1)) u_demux_pipe (
        .clk_i(clk),
        .arst_ni(arst_n),
        .data_i(demux_input),
        .sel_i(demux_select),
        .data_o(demux_results),
        .valid_o(demux_valid)
    );

    mux_controller #(.DATA_WIDTH(DATA_WIDTH), .NUM_PORTS(NUM_PORTS)) u_mux_controller (
        .clk_i(clk),
        .arst_ni(arst_n),
        .valid_i(input_valid),
        .ready_o(input_ready),
        .data_i(input_data),
        .valid_o(output_valid),
        .ready_i(output_ready),
        .data_o(output_data),
        .source_port_o(source_port)
    );

    instruction_buffer #(.DATA_WIDTH(DATA_WIDTH), .ADDR_WIDTH(4)) u_instruction_buffer (
        .clk_i(clk),
        .arst_ni(arst_n),
        .we_i(write_enable),
        .waddr_i(write_address),
        .wdata_i(write_data),
        .re_i(1'b1),
        .raddr_i(read_address),
        .rdata_o(read_data)
    );

    task automatic tick;
        @(posedge clk);
        #1;
    endtask

    initial begin
        $dumpfile("wave.vcd");
        $dumpvars(0, tb_buffer_extra);

        mux_inputs[0] = 8'h11;
        mux_inputs[1] = 8'h22;
        mux_inputs[2] = 8'h33;
        mux_inputs[3] = 8'h44;
        mux_select = 2'd2;
        demux_input = 8'hA5;
        demux_select = 2'd1;
        input_valid[2] = 1'b1;
        input_data[2] = 8'hC3;
        output_ready = 1'b1;

        arst_n = 1'b1;
        #1;
        tick();
        tick();
        if (mux_result !== 8'h33)
            $fatal(1, "mux_pipe selected incorrect data");
        tick();
        if (demux_valid !== 4'b0010 || demux_results[1] !== 8'hA5)
            $fatal(1, "demux_pipe selected incorrect output");

        #1;
        if (output_valid !== 1'b1 || output_data !== 8'hC3 ||
            source_port !== 2'd2 || input_ready !== 4'b0100)
            $fatal(1, "mux_controller failed to route the valid ready input");

        write_address = 4'd6;
        write_data = 8'h5A;
        write_enable = 1'b1;
        tick();
        write_enable = 1'b0;
        read_address = 4'd6;
        #1;
        if (read_data !== 8'h5A)
            $fatal(1, "instruction_buffer readback mismatch: got %h", read_data);

        arst_n = 1'b0;
        #1;
        if (mux_result !== 8'h00 || demux_valid !== 4'b0000)
            $fatal(1, "Pipelined mux/demux reset failed");

        $display("PASS: tb_buffer_extra (mux_pipe, demux_pipe, mux_controller, instruction_buffer)");
        $finish;
    end
endmodule
