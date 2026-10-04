// **************************************************************************************
// Module: apb_system
// Description:
//     Top-level module that instantiates the APB bus, master and slave interfaces,
//     requestor and responder modules. Configures address ranges and bus attributes
//     through the package file.
// **************************************************************************************

`timescale 1ns/1ps

module apb_system;

    // Import APB package
    import apb_pkg::*;

    // Parameters from package
    localparam ADDR_WIDTH = ADDR_WIDTH;
    localparam DATA_WIDTH = DATA_WIDTH;
    localparam NUM_SLAVES = NUM_SLAVES;
    localparam NUM_MASTERS = 2; // Example with 2 masters

    // Clock and reset signals
    logic pclk;
    logic presetn;

    // Generate clock
    initial begin
        pclk = 0;
        forever #5 pclk = ~pclk; // 10ns clock period
    end

    // Generate reset
    initial begin
        presetn = 0;
        #20 presetn = 1; // Deassert reset after 20ns
    end

    // Master Interface Instances
    apb_master_if #(
        .ADDR_WIDTH(ADDR_WIDTH),
        .DATA_WIDTH(DATA_WIDTH)
    ) master_if [NUM_MASTERS] (
        .pclk(pclk),
        .presetn(presetn)
    );

    // Slave Interface Instances
    apb_slave_if #(
        .ADDR_WIDTH(ADDR_WIDTH),
        .DATA_WIDTH(DATA_WIDTH)
    ) slave_if [NUM_SLAVES] (
        .pclk(pclk),
        .presetn(presetn)
    );

    // Instantiate APB Bus
    apb_bus #(
        .ADDR_WIDTH(ADDR_WIDTH),
        .DATA_WIDTH(DATA_WIDTH),
        .NUM_SLAVES(NUM_SLAVES)
    ) u_apb_bus (
        .pclk(pclk),
        .presetn(presetn),
        .masters_if(master_if),
        .slaves_if(slave_if),
        .slave_addr_ranges(SLAVE_ADDR_RANGES)
    );

    // Requestor Module Instances
    requestor #(
        .ADDR_WIDTH(ADDR_WIDTH),
        .DATA_WIDTH(DATA_WIDTH)
    ) requestor_inst [NUM_MASTERS] (
        .clk(pclk),
        .resetn(presetn),
        .req_addr(master_if[0].paddr),    // Connect to master 0
        .req_write(master_if[0].pwrite),
        .req_wdata(master_if[0].pwdata),
        .resp_rdata(master_if[0].prdata),
        .resp_ready(master_if[0].pready),
        .resp_error(master_if[0].pslverr)
    );

    // Additional requestor for master 1
    requestor #(
        .ADDR_WIDTH(ADDR_WIDTH),
        .DATA_WIDTH(DATA_WIDTH)
    ) requestor_inst_1 (
        .clk(pclk),
        .resetn(presetn),
        .req_addr(master_if[1].paddr),    // Connect to master 1
        .req_write(master_if[1].pwrite),
        .req_wdata(master_if[1].pwdata),
        .resp_rdata(master_if[1].prdata),
        .resp_ready(master_if[1].pready),
        .resp_error(master_if[1].pslverr)
    );

    // Responder Module Instances
    responder #(
        .ADDR_WIDTH(ADDR_WIDTH),
        .DATA_WIDTH(DATA_WIDTH),
        .MEMORY_DEPTH(256)
    ) responder_inst [NUM_SLAVES] (
        .clk(pclk),
        .resetn(presetn),
        .slave_if(slave_if)
        // .stored_data() // Optional: connect to monitor stored data
    );

    // Simulation Stimulus (optional)
    initial begin
        // Wait for reset to deassert
        @(negedge presetn);
        @(posedge presetn);

        // Example transactions can be added here or controlled by the requestor modules
    end

endmodule : apb_system
