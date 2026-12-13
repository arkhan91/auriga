// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
// *****************************************************************************
// Module: multi_address_decoder
// Description:
//     Extended address decoder with runtime-configurable address ranges.
//     Extends the base address_decoder module to support dynamic configuration
//     of address ranges via configuration inputs. Suitable for reconfigurable
//     SOC designs or systems where address mapping changes at runtime.
//
// Parameters:
//     NUM_SLAVES - Number of slave devices (default: 4)
//     ADDR_WIDTH - Address bus width (default: 32)
//
// Configuration Ports (Runtime):
//     base_addr_i[NUM_SLAVES]  - Base address for each slave (runtime configurable)
//     addr_mask_i[NUM_SLAVES]  - Address mask for each slave (runtime configurable)
//
// Functional Ports:
//     addr_i                - Incoming address to decode
//     cs_o[NUM_SLAVES]      - Chip select output (one-hot per slave)
//     cs_valid_o            - Valid chip select (any slave selected)
//     cs_error_o            - Error (multiple slaves match)
//     selected_slave_o      - Encoded slave index
//     addr_offset_o         - Address offset within selected slave
//
// Design Pattern: Configurable Address Decoder
// Combines address decoding with dynamic configuration support.
//
// Use Cases:
//     - Reconfigurable interconnects
//     - Dynamic memory mapping
//     - Runtime SOC configuration
//     - Parameterized testbenches
//
// Differences from address_decoder:
//     - base_addr and addr_mask are inputs, not parameters
//     - Slower than static decoder (combinatorial vs optimized)
//     - More flexible for simulation and dynamic designs
// *****************************************************************************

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

    // =====================================================================
    // Address Matching Logic (Runtime Configurable)
    // =====================================================================
    
    logic [NUM_SLAVES-1:0] cs_match;
    logic [$clog2(NUM_SLAVES+1)-1:0] match_count;
    
    // Check incoming address against runtime-configured ranges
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
    
    // =====================================================================
    // Output: Chip Select and Error Signals
    // =====================================================================
    
    assign cs_o = cs_match;
    assign cs_valid_o = (match_count > 0);
    assign cs_error_o = (match_count > 1);
    
    // =====================================================================
    // Output: Slave Priority Encoding
    // =====================================================================
    // Convert one-hot chip select to binary slave index
    
    always_comb begin
        selected_slave_o = '0;
        for (int slave = NUM_SLAVES-1; slave >= 0; slave--) begin
            if (cs_o[slave]) begin
                selected_slave_o = slave;
            end
        end
    end
    
    // =====================================================================
    // Output: Address Offset Calculation
    // =====================================================================
    // Calculate address within selected slave's address space
    
    always_comb begin
        addr_offset_o = addr_i;
        for (int slave = 0; slave < NUM_SLAVES; slave++) begin
            if (cs_o[slave]) begin
                addr_offset_o = addr_i - base_addr_i[slave];
            end
        end
    end

endmodule : multi_address_decoder
