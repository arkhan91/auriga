// -----------------------------------------------------------------------------
// Testbench: tb_TCM
// Description:
// This testbench verifies the functionality of the TCM module through a series
// of read and write operations. It checks the correctness of data storage and
// retrieval within the TCM.
//
// Test Scenarios:
// - Write data to a specific memory location and verify its correctness by reading.
// - Perform multiple write and read operations at different memory addresses.
//
// Signals Monitored:
// - tcm_rdata: Data read from memory.
// - tcm_ready: Indicates operation completion.
// -----------------------------------------------------------------------------

module tb_TCM();

parameter ADDR_WIDTH = 12;  // Address width
parameter DATA_WIDTH = 32;  // Data width
parameter TCM_DEPTH  = 1 << ADDR_WIDTH; // Depth of memory

reg                   clk;         // Clock signal
reg                   reset_n;     // Active-low reset signal
reg                   tcm_en;      // Enable signal for TCM access
reg                   tcm_wr;      // Write enable signal
reg  [ADDR_WIDTH-1:0] tcm_addr;    // Address signal
reg  [DATA_WIDTH-1:0] tcm_wdata;   // Write data
wire [DATA_WIDTH-1:0] tcm_rdata;   // Read data
wire                  tcm_ready;   // Ready signal

// Instantiate the TCM
TCM #(ADDR_WIDTH, DATA_WIDTH, TCM_DEPTH) tcm_inst (
    .clk(clk),
    .reset_n(reset_n),
    .tcm_en(tcm_en),
    .tcm_wr(tcm_wr),
    .tcm_addr(tcm_addr),
    .tcm_wdata(tcm_wdata),
    .tcm_rdata(tcm_rdata),
    .tcm_ready(tcm_ready)
);

// Clock generation
always #5 clk = ~clk; // 10 ns clock period

initial begin
    // Initialize
    clk      = 0;
    reset_n  = 0;
    tcm_en   = 0;
    tcm_wr   = 0;
    tcm_addr = 0;
    tcm_wdata = 0;

    // Apply reset
    #10 reset_n = 1;

    // Test 1: Write to memory
    #10 tcm_en = 1;
        tcm_wr = 1;
        tcm_addr = 12'h005;
        tcm_wdata = 32'hDEADBEEF;  // Write specific data
    #10 tcm_en = 0;

    // Test 2: Read from memory
    #10 tcm_en = 1;
        tcm_wr = 0;
        tcm_addr = 12'h005;        // Read from same address
    #10 tcm_en = 0;

    // Test 3: Write and read at another address
    #10 tcm_en = 1;
        tcm_wr = 1;
        tcm_addr = 12'h00A;
        tcm_wdata = 32'h12345678;  // Write another data
    #10 tcm_en = 0;
    #10 tcm_en = 1;
        tcm_wr = 0;
        tcm_addr = 12'h00A;        // Read from new address
    #10 tcm_en = 0;

    // Finish simulation
    #50 $finish;
end

// Monitor signals
initial begin
    $monitor("Time=%0t, Reset=%b, EN=%b, WR=%b, Addr=0x%h, WData=0x%h, RData=0x%h, Ready=%b",
             $time, reset_n, tcm_en, tcm_wr, tcm_addr, tcm_wdata, tcm_rdata, tcm_ready);
end

endmodule
