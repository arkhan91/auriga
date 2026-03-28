/*
MIT License

Copyright (c) 2020 arkhan91

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

/***************************************************************************************
File name     : cache.sv
Project       : Auriga
Language      : SystemVerilog
Description   : Configurable cache module for RISC-V processor.
                - Supports instruction and data caching.
                - Connects RISC-V core on one side and APB/AHB bus on the other.
                - Handles both read and write operations with configurable size and associativity.
                - Includes support for write-back and write-through policies.
                - Implements an FSM to manage cache states (IDLE, FETCH, WRITEBACK, UPDATE).

Features:
    - Configurable parameters for cache size, associativity, and line size.
    - Hit/miss detection with tag comparison.
    - Read/write operations with dirty bit handling for write-back policy.
    - Interfaces seamlessly with RISC-V core and APB/AHB bus.

Parameters:
    - ADDR_WIDTH    : Width of the memory address bus.
    - DATA_WIDTH    : Width of the data bus.
    - CACHE_SIZE    : Total size of the cache in bytes.
    - LINE_SIZE     : Number of words per cache line.
    - ASSOCIATIVITY : Cache associativity (1 = direct-mapped, 2+ = set-associative).

Interfaces:
    1. **RISC-V Core Interface**
        - core_req_i       : Core request signal.
        - core_addr_i      : Memory address from the core.
        - core_wdata_i     : Write data from the core.
        - core_byte_en_i   : Byte enable for write operations.
        - core_we_i        : Write enable signal.
        - core_re_i        : Read enable signal.
        - core_rdata_o     : Data returned to the core.
        - core_ready_o     : Core ready signal.

    2. **APB/AHB Bus Interface**
        - bus_req_o        : Cache request to the bus.
        - bus_grant_i      : Grant signal from the bus.
        - bus_addr_o       : Address sent to the bus.
        - bus_wdata_o      : Write data sent to the bus.
        - bus_we_o         : Write enable signal for the bus.
        - bus_re_o         : Read enable signal for the bus.
        - bus_rdata_i      : Data received from the bus.
        - bus_ready_i      : Ready signal from the bus.

States:
    - IDLE      : Cache waits for a request from the core.
    - FETCH     : Cache fetches data from the bus on a miss.
    - WRITEBACK : Cache writes dirty data back to memory before fetching new data.
    - UPDATE    : Updates the cache with new data fetched from the bus.

***************************************************************************************/
module cache #(
    parameter int ADDR_WIDTH    = 32,                // Address width
    parameter int DATA_WIDTH    = 32,                // Data width
    parameter int CACHE_SIZE    = 256,               // Cache size in bytes
    parameter int LINE_SIZE     = 4,                 // Cache line size in words
    parameter int ASSOCIATIVITY = 1                  // Associativity (1 for direct-mapped, 2+ for set-associative)
)(
    input  logic                 clk_i,              // Clock
    input  logic                 arst_ni,            // Asynchronous reset (active low)

    // RISC-V Core Interface
    input  logic                    core_req_i,      // Core request (1 = valid)
    input  logic [ADDR_WIDTH-1:0]   core_addr_i,     // Core address
    input  logic [DATA_WIDTH-1:0]   core_wdata_i,    // Core write data
    input  logic [3:0]              core_byte_en_i,  // Byte enables
    input  logic                    core_we_i,       // Core write enable
    input  logic                    core_re_i,       // Core read enable
    output logic [DATA_WIDTH-1:0]   core_rdata_o,    // Core read data
    output logic                    core_ready_o,    // Core ready signal

    // APB/AHB Bus Interface
    output logic                  bus_req_o,         // Bus request
    input  logic                  bus_grant_i,       // Bus grant
    output logic [ADDR_WIDTH-1:0] bus_addr_o,        // Bus address
    output logic [DATA_WIDTH-1:0] bus_wdata_o,       // Bus write data
    output logic                  bus_we_o,          // Bus write enable
    output logic                  bus_re_o,          // Bus read enable
    input  logic [DATA_WIDTH-1:0] bus_rdata_i,       // Bus read data
    input  logic                  bus_ready_i        // Bus ready signal
);

    // Cache Parameters
    localparam int NUM_LINES = CACHE_SIZE / (DATA_WIDTH / 8 * LINE_SIZE * ASSOCIATIVITY);
    localparam int TAG_WIDTH = ADDR_WIDTH - $clog2(NUM_LINES) - $clog2(LINE_SIZE);

    // Cache Data Structures
    typedef struct packed {
        logic [TAG_WIDTH-1:0] tag;  // Cache tag
        logic valid;                // Valid bit
        logic dirty;                // Dirty bit (for write-back)
    } cache_line_t;

    cache_line_t cache_metadata[NUM_LINES];                  // Metadata (tag, valid, dirty)
    logic [DATA_WIDTH-1:0] cache_data[NUM_LINES][LINE_SIZE]; // Cache data

    // Internal Signals
    logic [TAG_WIDTH-1:0] core_tag;
    logic [$clog2(NUM_LINES)-1:0] core_index;
    logic [$clog2(LINE_SIZE)-1:0] core_offset;
    logic hit, miss;

    // Extract Cache Fields
    assign core_tag = core_addr_i[ADDR_WIDTH-1:$clog2(NUM_LINES) + $clog2(LINE_SIZE)];
    assign core_index = core_addr_i[$clog2(NUM_LINES) + $clog2(LINE_SIZE)-1:$clog2(LINE_SIZE)];
    assign core_offset = core_addr_i[$clog2(LINE_SIZE)-1:0];

    // Cache Hit/Miss Logic
    assign hit = (cache_metadata[core_index].tag == core_tag) && cache_metadata[core_index].valid;
    assign miss = !hit;

    // Cache Operation States
    typedef enum logic [1:0] {
        IDLE, FETCH, WRITEBACK, UPDATE
    } state_t;

    state_t state, next_state;

    // Sequential Logic for State Updates
    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            state <= IDLE;
        end else begin
            state <= next_state;
        end
    end

    // Cache FSM: Combinational Logic
    always_comb begin
        next_state = state;
        case (state)
            IDLE: begin
                if (core_req_i) begin
                    if (hit) begin
                        next_state = IDLE; // Hit: no bus transaction needed
                    end else if (miss && cache_metadata[core_index].dirty) begin
                        next_state = WRITEBACK; // Write back dirty line
                    end else begin
                        next_state = FETCH; // Fetch new cache line
                    end
                end
            end
            WRITEBACK: begin
                if (bus_ready_i) begin
                    next_state = FETCH; // Transition to fetching new line after write-back
                end
            end
            FETCH: begin
                if (bus_ready_i) begin
                    next_state = UPDATE; // Update cache after fetching new line
                end
            end
            UPDATE: begin
                next_state = IDLE; // Return to idle after updating cache
            end
        endcase
    end

    // Cache Control Logic
    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            for (int i = 0; i < NUM_LINES; i++) begin
                cache_metadata[i].valid <= 1'b0;
                cache_metadata[i].dirty <= 1'b0;
                cache_metadata[i].tag <= '0;
                for (int j = 0; j < LINE_SIZE; j++) begin
                    cache_data[i][j] <= '0;
                end
            end
        end else if (state == FETCH && bus_ready_i) begin
            cache_metadata[core_index].valid <= 1'b1;
            cache_metadata[core_index].dirty <= 1'b0;
            cache_metadata[core_index].tag <= core_tag;
            cache_data[core_index][core_offset] <= bus_rdata_i;
        end else if (state == WRITEBACK && bus_ready_i) begin
            cache_metadata[core_index].dirty <= 1'b0;
        end else if (core_we_i && hit) begin
            cache_data[core_index][core_offset] <= core_wdata_i;
            cache_metadata[core_index].dirty <= 1'b1;
        end
    end

    // Bus Signals
    assign bus_req_o = (state == FETCH || state == WRITEBACK);
    assign bus_addr_o = (state == FETCH) ? core_addr_i : {cache_metadata[core_index].tag, core_index, '0};
    assign bus_we_o = (state == WRITEBACK);
    assign bus_re_o = (state == FETCH);
    assign bus_wdata_o = cache_data[core_index][core_offset];

    // Core Outputs
    assign core_rdata_o = (hit) ? cache_data[core_index][core_offset] : '0;
    assign core_ready_o = (state == IDLE);

endmodule
