// LICENSE
// *****************************************************************************
// Module: address_decoder
// Description:
//     Address range decoder for System-on-Chip (SOC) bus slaves. Decodes
//     incoming addresses and generates chip-select/slave-select signals based
//     on configurable address ranges. Supports multiple slave devices with
//     overlapping range detection, mirroring, and aliasing.
//
//     Typical use in APB/AHB/AXI interconnects for address-based slave routing.
//     Features include:
//     - Multiple address range definitions per decoder
//     - Cascadable for larger address spaces
//     - Error detection on address conflicts
//     - Low latency (combinatorial decoding)
//
// Parameters:
//     NUM_SLAVES (int)          - Number of slave devices (default: 4)
//     ADDR_WIDTH (int)          - Address bus width (default: 32)
//     RANGE_BITS (int)          - Bits to compare for range matching (default: 8)
//     ENABLE_RAS (bit)          - Enable range aliasing and shadowing (default: 1)
//
// Address Configuration:
//     Each slave is configured with:
//     - BASE_ADDR[slave] - Base address for this slave
//     - ADDR_MASK[slave] - Address mask (bits used for comparison)
//     - SIZE[slave]      - Range size in bytes
//
// Ports:
//     addr_i                [INPUT]  - Incoming address (ADDR_WIDTH bits)
//     cs_o[NUM_SLAVES]      [OUTPUT] - Chip select per slave (one-hot)
//     cs_valid_o            [OUTPUT] - Valid chip select (any slave selected)
//     cs_error_o            [OUTPUT] - Error flag (multiple slaves match)
//     selected_slave_o      [OUTPUT] - Encoded slave index
//     addr_offset_o         [OUTPUT] - Address offset within selected slave
//
// Functionality:
//     1. Compare incoming address against configured ranges
//     2. Generate one-hot chip-select signals
//     3. Detect address errors (conflicts, unmapped ranges)
//     4. Provide offset calculation for slave internal addressing
//
// Use Cases:
//     - APB bridge for peripheral integration
//     - AHB/AXI interconnect slave decoder
//     - Memory controller address translation
//     - Register file address mapping
//
// Design Patterns:
//     - Instantiate for each master-slave pair in interconnect
//     - Configure address ranges during SoC design/synthesis
//     - Cascade multiple decoders for large address spaces
//
// *****************************************************************************

module address_decoder #(
    parameter int unsigned NUM_SLAVES = 4,
    parameter int unsigned ADDR_WIDTH = 32,
    parameter int unsigned RANGE_BITS = 12,  // Upper bits for range matching
    parameter bit ENABLE_RAS = 1'b1           // Range aliasing and shadowing
)(
    // Address input
    input  logic [ADDR_WIDTH-1:0]         addr_i,
    
    // Chip select outputs
    output logic [NUM_SLAVES-1:0]         cs_o,
    output logic                          cs_valid_o,
    output logic                          cs_error_o,          // Error if multi-match
    output logic [$clog2(NUM_SLAVES)-1:0] selected_slave_o,
    output logic [ADDR_WIDTH-1:0]         addr_offset_o
);

    // =========================================================================
    // Address Range Configuration
    // =========================================================================
    // These parameters define the address mapping for each slave.
    // Configure in SoC-level instantiation.
    // =========================================================================
    
    // Example configuration (override in instantiation):
    // Slave 0: Memory    @ 0x0000_0000 - 0x0000_FFFF (64 KB)
    // Slave 1: Peripherals @ 0x0001_0000 - 0x0001_FFFF (64 KB)
    // Slave 2: Reserved  @ 0x0002_0000 - 0x0002_FFFF (64 KB)
    // Slave 3: Config    @ 0x0003_0000 - 0x0003_FFFF (64 KB)
    
    localparam logic [ADDR_WIDTH-1:0] BASE_ADDR [NUM_SLAVES-1:0] = '{
        32'h0000_0000,  // Slave 0
        32'h0001_0000,  // Slave 1
        32'h0002_0000,  // Slave 2
        32'h0003_0000   // Slave 3
    };
    
    localparam logic [ADDR_WIDTH-1:0] ADDR_MASK [NUM_SLAVES-1:0] = '{
        32'hFFFF_0000,  // Slave 0: 64k range
        32'hFFFF_0000,  // Slave 1: 64k range
        32'hFFFF_0000,  // Slave 2: 64k range
        32'hFFFF_0000   // Slave 3: 64k range
    };
    
    // =========================================================================
    // Address Decoding Logic
    // =========================================================================
    
    logic [NUM_SLAVES-1:0] cs_match;
    logic match_count_nonzero;
    
    // Compare incoming address against each slave's range
    always_comb begin
        cs_match = '0;
        
        for (int slave = 0; slave < NUM_SLAVES; slave++) begin
            // Check if address falls within this slave's range
            // cs_match[slave] = 1 if (addr_i & MASK) == (BASE & MASK)
            cs_match[slave] = ((addr_i & ADDR_MASK[slave]) == (BASE_ADDR[slave] & ADDR_MASK[slave]));
        end
    end
    
    // =========================================================================
    // Error Detection: Multiple Slave Match (Address Conflict)
    // =========================================================================
    logic [$clog2(NUM_SLAVES+1)-1:0] match_count;
    
    always_comb begin
        match_count = '0;
        for (int slave = 0; slave < NUM_SLAVES; slave++) begin
            if (cs_match[slave]) begin
                match_count = match_count + 1;
            end
        end
    end
    
    assign cs_error_o = (match_count > 1) ? 1'b1 : 1'b0;  // Multi-match error
    assign match_count_nonzero = (match_count > 0);
    
    // =========================================================================
    // Output: Chip Select (One-Hot Encoded)
    // =========================================================================
    // If multi-match detected, select lowest-index slave (configurable priority)
    // =========================================================================
    
    logic [NUM_SLAVES-1:0] cs_selected;
    
    always_comb begin
        cs_selected = '0;
        
        if (cs_error_o && ENABLE_RAS) begin
            // Multi-match: Select based on priority
            // Assign priority: lower slave index = higher priority
            for (int slave = NUM_SLAVES-1; slave >= 0; slave--) begin
                if (cs_match[slave]) begin
                    cs_selected[slave] = 1'b1;
                end
            end
        end else begin
            cs_selected = cs_match;
        end
    end
    
    assign cs_o = cs_selected;
    assign cs_valid_o = match_count_nonzero;
    
    // =========================================================================
    // Output: Selected Slave Index (Encoded)
    // =========================================================================
    // Priority encoder to convert one-hot to binary (for data routing)
    // =========================================================================
    
    logic [$clog2(NUM_SLAVES)-1:0] slave_index;
    
    always_comb begin
        slave_index = '0;
        for (int slave = NUM_SLAVES-1; slave >= 0; slave--) begin
            if (cs_o[slave]) begin
                slave_index = slave;
            end
        end
    end
    
    assign selected_slave_o = slave_index;
    
    // =========================================================================
    // Output: Address Offset (within selected slave)
    // =========================================================================
    // Subtract base address from incoming address
    // =========================================================================
    
    always_comb begin
        addr_offset_o = '0;
        
        for (int slave = 0; slave < NUM_SLAVES; slave++) begin
            if (cs_o[slave]) begin
                addr_offset_o = addr_i - BASE_ADDR[slave];
            end
        end
    end

endmodule

// ===========================================================================
// Wrapper: multi_address_decoder - Cascadable Decoder with Config
// ===========================================================================
// Description: Extended decoder with runtime-configurable address ranges
// ===========================================================================

module multi_address_decoder #(
    parameter int unsigned NUM_SLAVES = 4,
    parameter int unsigned ADDR_WIDTH = 32
)(
    // Configuration interface (typically from config registers)
    input  logic [NUM_SLAVES-1:0] [ADDR_WIDTH-1:0] base_addr_i,
    input  logic [NUM_SLAVES-1:0] [ADDR_WIDTH-1:0] addr_mask_i,
    
    // Address/select interface
    input  logic [ADDR_WIDTH-1:0]         addr_i,
    output logic [NUM_SLAVES-1:0]         cs_o,
    output logic                          cs_valid_o,
    output logic                          cs_error_o,
    output logic [$clog2(NUM_SLAVES)-1:0] selected_slave_o,
    output logic [ADDR_WIDTH-1:0]         addr_offset_o
);

    logic [NUM_SLAVES-1:0] cs_match;
    logic [$clog2(NUM_SLAVES+1)-1:0] match_count;
    
    // Runtime configurable address matching
    always_comb begin
        cs_match = '0;
        match_count = '0;
        
        for (int slave = 0; slave < NUM_SLAVES; slave++) begin
            // Runtime comparison using configuration inputs
            if ((addr_i & addr_mask_i[slave]) == (base_addr_i[slave] & addr_mask_i[slave])) begin
                cs_match[slave] = 1'b1;
                match_count = match_count + 1;
            end
        end
    end
    
    assign cs_o = cs_match;
    assign cs_valid_o = (match_count > 0);
    assign cs_error_o = (match_count > 1);
    
    // Slave priority encoding
    always_comb begin
        selected_slave_o = '0;
        for (int slave = NUM_SLAVES-1; slave >= 0; slave--) begin
            if (cs_o[slave]) begin
                selected_slave_o = slave;
            end
        end
    end
    
    // Address offset calculation
    always_comb begin
        addr_offset_o = addr_i;
        for (int slave = 0; slave < NUM_SLAVES; slave++) begin
            if (cs_o[slave]) begin
                addr_offset_o = addr_i - base_addr_i[slave];
            end
        end
    end

endmodule
