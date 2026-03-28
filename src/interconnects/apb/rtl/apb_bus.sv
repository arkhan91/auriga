// **************************************************************************************
// Module: apb_bus
// Description:
//     Connects multiple APB master interfaces to multiple APB slave interfaces.
//     Handles address decoding based on user-defined address ranges.
// **************************************************************************************

module apb_bus #(
    import apb_pkg::*,
    parameter int ADDR_WIDTH = ADDR_WIDTH,
    parameter int DATA_WIDTH = DATA_WIDTH,
    parameter int NUM_SLAVES = NUM_SLAVES
)(
    input  logic                        pclk,          // APB clock
    input  logic                        presetn,       // APB reset (active low)

    // Master Interfaces
    input  apb_master_if #(.ADDR_WIDTH(ADDR_WIDTH), .DATA_WIDTH(DATA_WIDTH)) masters_if [*],

    // Slave Interfaces
    output apb_slave_if  #(.ADDR_WIDTH(ADDR_WIDTH), .DATA_WIDTH(DATA_WIDTH)) slaves_if [NUM_SLAVES],

    // Address Ranges from Package
    input  slave_addr_t                 slave_addr_ranges [NUM_SLAVES]
);

    // Internal Signals for Address Decoding
    logic [NUM_SLAVES-1:0] addr_decoded [*];
    logic [NUM_SLAVES-1:0] selected_psel [*];
    logic [DATA_WIDTH-1:0] prdata_mux [*][NUM_SLAVES];
    logic [NUM_SLAVES-1:0] pready_mux [*][NUM_SLAVES];
    logic [NUM_SLAVES-1:0] pslverr_mux [*][NUM_SLAVES];

    // Generate Address Decoding and Slave Signal Routing
    generate
        genvar m, s;
        for (m = 0; m < $size(masters_if); m++) begin : master_loop
            for (s = 0; s < NUM_SLAVES; s++) begin : slave_loop
                // Decode address for each slave
                assign addr_decoded[m][s] = (masters_if[m].paddr >= slave_addr_ranges[s].addr_low) && 
                                            (masters_if[m].paddr <= slave_addr_ranges[s].addr_high);
                
                // Generate psel for each slave based on address decoding
                assign selected_psel[m][s] = masters_if[m].psel && addr_decoded[m][s];
                
                // Connect APB signals to slaves
                assign slaves_if[s].paddr    = masters_if[m].paddr;
                assign slaves_if[s].psel     = selected_psel[m][s];
                assign slaves_if[s].penable  = masters_if[m].penable;
                assign slaves_if[s].pwrite   = masters_if[m].pwrite;
                assign slaves_if[s].pwdata   = masters_if[m].pwdata;
                
                // Collect responses from slaves
                assign prdata_mux[m][s]   = slaves_if[s].prdata;
                assign pready_mux[m][s]   = slaves_if[s].pready;
                assign pslverr_mux[m][s]  = slaves_if[s].pslverr;
            end
        end
    endgenerate

    // Aggregate Read Data and Response Signals
    generate
        genvar m;
        for (m = 0; m < $size(masters_if); m++) begin : master_response
            // Multiplex read data based on address decoding
            always_comb begin
                masters_if[m].prdata  = '0;
                masters_if[m].pready  = 1'b0;
                masters_if[m].pslverr = 1'b0;
                for (int s = 0; s < NUM_SLAVES; s++) begin
                    if (addr_decoded[m][s]) begin
                        masters_if[m].prdata  = prdata_mux[m][s];
                        masters_if[m].pready  = pready_mux[m][s];
                        masters_if[m].pslverr = pslverr_mux[m][s];
                    end
                end
            end
        end
    endgenerate

endmodule : apb_bus
