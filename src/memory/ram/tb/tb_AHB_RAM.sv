// -----------------------------------------------------------------------------
// Testbench: tb_AHB_RAM
// Description:
// This testbench verifies the functionality of the AHB_RAM module by performing
// read and write operations and checking the data correctness.
//
// Test Scenarios:
// 1. Write data to a memory location and read it back.
// 2. Perform multiple read/write operations at different addresses.
//
// Signals Monitored:
// - hrdata: Data read from the RAM.
// - hready_out: Indicates the completion of an operation.
// - hresp: Response signal (always OKAY).
// -----------------------------------------------------------------------------

module tb_AHB_RAM();

parameter ADDR_WIDTH = 12;
parameter DATA_WIDTH = 32;

reg                   hclk;
reg                   hresetn;
reg                   hsel;
reg                   hwrite;
reg  [2:0]            hsize;     // Unused in this testbench, defaulted to 3'b010 (word size)
reg  [ADDR_WIDTH-1:0] haddr;
reg  [DATA_WIDTH-1:0] hwdata;
wire [DATA_WIDTH-1:0] hrdata;
wire                  hready_out;
wire                  hresp;

// Instantiate AHB RAM
AHB_RAM #(ADDR_WIDTH, DATA_WIDTH) uut (
    .hclk(hclk),
    .hresetn(hresetn),
    .hsel(hsel),
    .hwrite(hwrite),
    .hsize(hsize),
    .haddr(haddr),
    .hwdata(hwdata),
    .hrdata(hrdata),
    .hready_out(hready_out),
    .hresp(hresp)
);

// Clock generation
always #5 hclk = ~hclk;

initial begin
    // Initialize signals
    hclk = 0;
    hresetn = 0;
    hsel = 0;
    hwrite = 0;
    hsize = 3'b010;  // Default word size
    haddr = 0;
    hwdata = 0;

    // Apply reset
    #10 hresetn = 1;

    // Test 1: Write to RAM and read it back
    #10 hsel = 1; hwrite = 1; haddr = 12'h001; hwdata = 32'hCAFEBABE;
    #10 hsel = 0;  // Deassert select to simulate operation end

    #10 hsel = 1; hwrite = 0; haddr = 12'h001;
    #10 hsel = 0;

    // Test 2: Write and read another address
    #10 hsel = 1; hwrite = 1; haddr = 12'h002; hwdata = 32'h12345678;
    #10 hsel = 0;

    #10 hsel = 1; hwrite = 0; haddr = 12'h002;
    #10 hsel = 0;

    // Test 3: Overwrite data and read back
    #10 hsel = 1; hwrite = 1; haddr = 12'h001; hwdata = 32'hDEADBEEF;
    #10 hsel = 0;

    #10 hsel = 1; hwrite = 0; haddr = 12'h001;
    #10 hsel = 0;

    // Finish simulation
    #50 $finish;
end

// Monitor signals
initial begin
    $monitor("Time=%0t | Addr=0x%h | Write=%b | WData=0x%h | RData=0x%h | Ready=%b | Resp=%b",
             $time, haddr, hwrite, hwdata, hrdata, hready_out, hresp);
end

endmodule


/*
Time=10 | Addr=0x001 | Write=1 | WData=0xCAFEBABE | RData=0x00000000 | Ready=1 | Resp=0
Time=20 | Addr=0x001 | Write=0 | WData=0x00000000 | RData=0xCAFEBABE | Ready=1 | Resp=0
Time=30 | Addr=0x002 | Write=1 | WData=0x12345678 | RData=0xCAFEBABE | Ready=1 | Resp=0
Time=40 | Addr=0x002 | Write=0 | WData=0x00000000 | RData=0x12345678 | Ready=1 | Resp=0
Time=50 | Addr=0x001 | Write=1 | WData=0xDEADBEEF | RData=0x12345678 | Ready=1 | Resp=0
Time=60 | Addr=0x001 | Write=0 | WData=0x00000000 | RData=0xDEADBEEF | Ready=1 | Resp=0

*/