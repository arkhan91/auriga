// -----------------------------------------------------------------------------
// Testbench: tb_APB_RAM
// Description:
// This testbench verifies the functionality of the APB_RAM module by performing
// read and write operations and checking the data correctness.
//
// Test Scenarios:
// 1. Write data to a memory location and read it back.
// 2. Perform multiple read/write operations at different addresses.
//
// Monitored Signals:
// - prdata: Data read from the RAM.
// - pready: Indicates the completion of an operation.
// -----------------------------------------------------------------------------

module tb_APB_RAM();

parameter ADDR_WIDTH = 12;
parameter DATA_WIDTH = 32;

reg                   pclk;
reg                   presetn;
reg                   psel;
reg                   penable;
reg                   pwrite;
reg  [ADDR_WIDTH-1:0] paddr;
reg  [DATA_WIDTH-1:0] pwdata;
wire [DATA_WIDTH-1:0] prdata;
wire                  pready;

// Instantiate APB RAM
APB_RAM #(ADDR_WIDTH, DATA_WIDTH) uut (
    .pclk(pclk),
    .presetn(presetn),
    .psel(psel),
    .penable(penable),
    .pwrite(pwrite),
    .paddr(paddr),
    .pwdata(pwdata),
    .prdata(prdata),
    .pready(pready)
);

// Clock generation
always #5 pclk = ~pclk;

initial begin
    // Initialize signals
    pclk = 0;
    presetn = 0;
    psel = 0;
    penable = 0;
    pwrite = 0;
    paddr = 0;
    pwdata = 0;

    // Apply reset
    #10 presetn = 1;

    // Test 1: Write and read back data
    #10 psel = 1; pwrite = 1; penable = 1; paddr = 12'h002; pwdata = 32'hDEADBEEF;
    #10 penable = 0;

    #10 psel = 1; pwrite = 0; penable = 1; paddr = 12'h002;
    #10 penable = 0;

    // Test 2: Write and read another address
    #10 psel = 1; pwrite = 1; penable = 1; paddr = 12'h004; pwdata = 32'h12345678;
    #10 penable = 0;

    #10 psel = 1; pwrite = 0; penable = 1; paddr = 12'h004;
    #10 penable = 0;

    // Finish simulation
    #50 $finish;
end

initial begin
    $monitor("Time=%0t | Addr=0x%h | Write=%b | WData=0x%h | RData=0x%h | Ready=%b",
             $time, paddr, pwrite, pwdata, prdata, pready);
end

endmodule
