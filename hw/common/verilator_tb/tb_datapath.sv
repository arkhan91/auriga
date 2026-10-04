`timescale 1ns/1ps

module tb_datapath;
    localparam int DATA_WIDTH = 8;
    localparam int NUM_PORTS = 4;

    logic [DATA_WIDTH-1:0] bin_data;
    logic [DATA_WIDTH-1:0] gray_data;
    logic [DATA_WIDTH-1:0] decoded_data;
    logic [NUM_PORTS-1:0][DATA_WIDTH-1:0] mux_data;
    logic [$clog2(NUM_PORTS)-1:0] select;
    logic [DATA_WIDTH-1:0] mux_result;
    logic [NUM_PORTS-1:0][DATA_WIDTH-1:0] demux_data;
    logic [NUM_PORTS-1:0] demux_valid;

    bin_to_gray #(.WIDTH(DATA_WIDTH)) u_bin_to_gray (
        .bin_data_i(bin_data),
        .gray_data_o(gray_data)
    );

    gray_to_bin #(.WIDTH(DATA_WIDTH)) u_gray_to_bin (
        .gray_data_i(gray_data),
        .bin_data_o(decoded_data)
    );

    mux #(.DATA_WIDTH(DATA_WIDTH), .NUM_PORTS(NUM_PORTS)) u_mux (
        .data_i(mux_data),
        .sel_i(select),
        .data_o(mux_result)
    );

    demux #(.DATA_WIDTH(DATA_WIDTH), .NUM_PORTS(NUM_PORTS)) u_demux (
        .data_i(mux_result),
        .sel_i(select),
        .data_o(demux_data),
        .valid_o(demux_valid)
    );

    initial begin
        $dumpfile("wave.vcd");
        $dumpvars(0, tb_datapath);

        mux_data[0] = 8'h12;
        mux_data[1] = 8'h34;
        mux_data[2] = 8'h56;
        mux_data[3] = 8'h78;

        for (int value = 0; value < (1 << DATA_WIDTH); value++) begin
            bin_data = value[DATA_WIDTH-1:0];
            #1;
            if (gray_data !== (bin_data ^ (bin_data >> 1)))
                $fatal(1, "Binary-to-Gray mismatch for %h: got %h", bin_data, gray_data);
            if (decoded_data !== bin_data)
                $fatal(1, "Gray-to-binary round trip mismatch: input %h, got %h", bin_data, decoded_data);
        end

        for (int port = 0; port < NUM_PORTS; port++) begin
            select = port[$clog2(NUM_PORTS)-1:0];
            #1;
            if (mux_result !== mux_data[port])
                $fatal(1, "Mux selected wrong data for port %0d", port);
            if (demux_valid !== (NUM_PORTS'(1) << port))
                $fatal(1, "Demux valid is not one-hot for port %0d: %b", port, demux_valid);
            for (int output_port = 0; output_port < NUM_PORTS; output_port++) begin
                if (demux_data[output_port] !== ((output_port == port) ? mux_data[port] : '0))
                    $fatal(1, "Demux data mismatch for selected port %0d, output %0d",
                           port, output_port);
            end
        end

        $display("PASS: tb_datapath (256 Gray-code round trips, mux/demux ports)");
        $finish;
    end
endmodule
