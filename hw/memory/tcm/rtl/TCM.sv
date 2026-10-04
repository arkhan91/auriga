// -----------------------------------------------------------------------------
// Module: TCM (Tightly Coupled Memory)
// Description:
// This module implements a Tightly Coupled Memory (TCM) that can be used with 
// a RISC-V processor. The TCM provides low-latency memory access and supports
// read and write operations controlled via an enable signal.
//
// Parameters:
// - ADDR_WIDTH: Width of the memory address (default: 12).
// - DATA_WIDTH: Width of the memory data (default: 32).
// - TCM_DEPTH: Number of memory locations (calculated as 2^ADDR_WIDTH).
//
// Ports:
// - clk: Clock signal.
// - reset_n: Active-low reset signal.
// - tcm_en: Enable signal for accessing TCM.
// - tcm_wr: Write enable signal. (1 = Write, 0 = Read)
// - tcm_addr: Address for accessing memory.
// - tcm_wdata: Data to write into memory (valid if tcm_wr is 1).
// - tcm_rdata: Data read from memory (valid if tcm_wr is 0).
// - tcm_ready: Indicates the operation (read/write) is completed.
// -----------------------------------------------------------------------------

module TCM #(parameter ADDR_WIDTH = 12, DATA_WIDTH = 32, TCM_DEPTH = 1 << ADDR_WIDTH) (
    input  wire                   clk,
    input  wire                   reset_n,
    input  wire                   tcm_en,    // Enable TCM access
    input  wire                   tcm_wr,    // Write enable
    input  wire [ADDR_WIDTH-1:0]  tcm_addr,  // Address
    input  wire [DATA_WIDTH-1:0]  tcm_wdata, // Write data
    output wire [DATA_WIDTH-1:0]  tcm_rdata, // Read data
    output wire                   tcm_ready  // Ready signal
);

    // Tightly coupled memory array
    reg [DATA_WIDTH-1:0] tcm_mem[0:TCM_DEPTH-1];
    reg                  ready;

    assign tcm_ready = ready;               // Ready signal
    assign tcm_rdata = tcm_mem[tcm_addr];   // Data read from memory

    always @(posedge clk or negedge reset_n) begin
        if (!reset_n) begin
            ready <= 1'b0;  // Reset the ready signal
        end else begin
            if (tcm_en) begin
                ready <= 1'b1; // Operation is ready
                if (tcm_wr) begin
                    tcm_mem[tcm_addr] <= tcm_wdata; // Write data to memory
                end
            end else begin
                ready <= 1'b0; // Disable ready signal
            end
        end
    end

endmodule
