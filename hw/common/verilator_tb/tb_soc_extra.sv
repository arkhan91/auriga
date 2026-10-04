`timescale 1ns/1ps

module tb_soc_extra;
    logic [31:0] address = '0;
    logic [3:0] static_cs;
    logic static_valid;
    logic static_error;
    logic [1:0] static_slave;
    logic [31:0] static_offset;
    logic [3:0][31:0] base_addresses = '0;
    logic [3:0][31:0] address_masks = '0;
    logic [3:0] dynamic_cs;
    logic dynamic_valid;
    logic dynamic_error;
    logic [1:0] dynamic_slave;
    logic [31:0] dynamic_offset;

    address_decoder #(.NUM_SLAVES(4), .ADDR_WIDTH(32)) u_static_decoder (
        .addr_i(address),
        .cs_o(static_cs),
        .cs_valid_o(static_valid),
        .cs_error_o(static_error),
        .selected_slave_o(static_slave),
        .addr_offset_o(static_offset)
    );

    multi_address_decoder #(.NUM_SLAVES(4), .ADDR_WIDTH(32)) u_dynamic_decoder (
        .base_addr_i(base_addresses),
        .addr_mask_i(address_masks),
        .addr_i(address),
        .cs_o(dynamic_cs),
        .cs_valid_o(dynamic_valid),
        .cs_error_o(dynamic_error),
        .selected_slave_o(dynamic_slave),
        .addr_offset_o(dynamic_offset)
    );

    initial begin
        $dumpfile("wave.vcd");
        $dumpvars(0, tb_soc_extra);

        address = 32'h0001_1234;
        #1;
        if (static_cs !== 4'b0010 || !static_valid || static_error ||
            static_slave !== 2'd1 || static_offset !== 32'h1234)
            $fatal(1, "Static address decode mismatch: cs=%b slave=%0d offset=%h",
                   static_cs, static_slave, static_offset);

        base_addresses[0] = 32'h1000_0000;
        base_addresses[1] = 32'h2000_0000;
        base_addresses[2] = 32'h3000_0000;
        base_addresses[3] = 32'h4000_0000;
        for (int i = 0; i < 4; i++)
            address_masks[i] = 32'hF000_0000;

        address = 32'h2000_0456;
        #1;
        if (dynamic_cs !== 4'b0010 || !dynamic_valid || dynamic_error ||
            dynamic_slave !== 2'd1 || dynamic_offset !== 32'h456)
            $fatal(1, "Dynamic address decode mismatch: cs=%b slave=%0d offset=%h",
                   dynamic_cs, dynamic_slave, dynamic_offset);

        address = 32'h5000_0000;
        #1;
        if (dynamic_valid || dynamic_cs !== 4'b0000)
            $fatal(1, "Dynamic address decoder matched an unmapped address");

        $display("PASS: tb_soc_extra (static and runtime-configurable address decoders)");
        $finish;
    end
endmodule
