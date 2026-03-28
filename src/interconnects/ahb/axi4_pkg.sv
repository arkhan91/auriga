// File: ahb_lite_if.sv
interface ahb_lite_if #(parameter ADDR_WIDTH = 32, DATA_WIDTH = 32);
logic [ADDR_WIDTH-1:0] haddr;
logic [2:0] hburst;
logic hready;
logic [2:0] hsize;
logic [1:0] htrans;
logic [DATA_WIDTH-1:0] hwdata;
logic [DATA_WIDTH-1:0] hrdata;
logic hwrite;
logic hsel;
logic hresp;
endinterface
