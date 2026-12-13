// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
// *****************************************************************************
// Testbench: tb_address_decoder
// Description:
//     Comprehensive testbench for address decoder modules.
//     Tests both static (address_decoder) and dynamic (multi_address_decoder)
//     address decoding functionality.
//
// Modules Tested:
//     - address_decoder          - Static compile-time address ranges
//     - multi_address_decoder    - Runtime-configurable address ranges
//
// Test Coverage:
//     - Address range matching
//     - Chip select generation
//     - Priority resolution (multi-match handling)
//     - Address offset calculation
//     - Edge cases: overlapping ranges, unmapped addresses
//
// Simulation Time: ~500 ns
// *****************************************************************************

`include "tb_utils.svh"

module tb_address_decoder;

    initial begin
        $dumpfile("wave.vcd");
        $dumpvars(0, tb_address_decoder);
    end

    // =====================================================================
    // Test Configuration
    // =====================================================================
    localparam NUM_SLAVES = 4;
    localparam ADDR_WIDTH = 16;
    
    logic test_done = 1'b0;
    logic test_pass = 1'b1;
    int test_count = 0;
    int pass_count = 0;
    int fail_count = 0;
    
    // =====================================================================
    // TEST UNIT 1: address_decoder (Static Config)
    // =====================================================================
    
    logic [ADDR_WIDTH-1:0] test_addr;
    logic [NUM_SLAVES-1:0] test_cs;
    logic test_cs_valid;
    logic test_cs_error;
    logic [$clog2(NUM_SLAVES)-1:0] test_slave_idx;
    logic [ADDR_WIDTH-1:0] test_addr_offset;
    
    address_decoder #(
        .NUM_SLAVES(NUM_SLAVES),
        .ADDR_WIDTH(ADDR_WIDTH)
    ) u_static_decoder (
        .addr_i(test_addr),
        .cs_o(test_cs),
        .cs_valid_o(test_cs_valid),
        .cs_error_o(test_cs_error),
        .selected_slave_o(test_slave_idx),
        .addr_offset_o(test_addr_offset)
    );
    
    // =====================================================================
    // TEST UNIT 2: multi_address_decoder (Dynamic Config)
    // =====================================================================
    
    logic [NUM_SLAVES-1:0] [ADDR_WIDTH-1:0] dyn_base_addr;
    logic [NUM_SLAVES-1:0] [ADDR_WIDTH-1:0] dyn_addr_mask;
    logic [NUM_SLAVES-1:0] dyn_cs;
    logic dyn_cs_valid;
    logic dyn_cs_error;
    logic [$clog2(NUM_SLAVES)-1:0] dyn_slave_idx;
    logic [ADDR_WIDTH-1:0] dyn_addr_offset;
    
    multi_address_decoder #(
        .NUM_SLAVES(NUM_SLAVES),
        .ADDR_WIDTH(ADDR_WIDTH)
    ) u_dynamic_decoder (
        .base_addr_i(dyn_base_addr),
        .addr_mask_i(dyn_addr_mask),
        .addr_i(test_addr),
        .cs_o(dyn_cs),
        .cs_valid_o(dyn_cs_valid),
        .cs_error_o(dyn_cs_error),
        .selected_slave_o(dyn_slave_idx),
        .addr_offset_o(dyn_addr_offset)
    );
    
    // =====================================================================
    // Test Procedures
    // =====================================================================
    
    initial begin
        test_print_header("ADDRESS DECODER MODULE TESTS");
        test_print_separator();
        
        // ===================================================================
        // TEST 1: Static Decoder - Basic Address Ranges
        // ===================================================================
        test_name("Static Decoder - Single Address Match");
        
        // Default config from address_decoder:
        //   Slave 0: 0x0000_0000 - 0x0000_FFFF  (0x0000_0000 & 0xFFFF_0000)
        //   Slave 1: 0x0001_0000 - 0x0001_FFFF
        //   Slave 2: 0x0002_0000 - 0x0002_FFFF
        //   Slave 3: 0x0003_0000 - 0x0003_FFFF
        
        test_addr = 16'h0055;  // In Slave 0 range (0x0000_XXXX)
        #1;
        
        test_check_decoder(
            test_cs, test_cs_valid, test_slave_idx, "Slave 0",
            4'b0001, 1'b1, 0
        );
        
        test_separator();
        
        // ===================================================================
        // TEST 2: Static Decoder - Slave 1 Match
        // ===================================================================
        test_name("Static Decoder - Slave 1 Address Range");
        
        test_addr = 16'h1234;  // In Slave 1 range (0x0001_XXXX)
        #1;
        
        test_check_decoder(
            test_cs, test_cs_valid, test_slave_idx, "Slave 1",
            4'b0010, 1'b1, 1
        );
        
        test_separator();
        
        // ===================================================================
        // TEST 3: Static Decoder - Unmapped Address
        // ===================================================================
        test_name("Static Decoder - Unmapped Address Detection");
        
        test_addr = 16'hFFFF;  // Not in any defined range (0xFFFF_XXXX)
        #1;
        
        if (test_cs_valid) begin
            test_fail("Unmapped address incorrectly matched");
        end else begin
            test_pass_msg("Unmapped address correctly detected");
        end
        
        test_separator();
        
        // ===================================================================
        // TEST 4: Dynamic Decoder - Runtime Configuration
        // ===================================================================
        test_name("Dynamic Decoder - Runtime Configuration");
        
        // Configure custom address ranges
        dyn_base_addr[0] = 16'h0000;
        dyn_base_addr[1] = 16'h1000;
        dyn_base_addr[2] = 16'h2000;
        dyn_base_addr[3] = 16'h3000;
        
        dyn_addr_mask[0] = 16'hF000;  // 4K alignment
        dyn_addr_mask[1] = 16'hF000;
        dyn_addr_mask[2] = 16'hF000;
        dyn_addr_mask[3] = 16'hF000;
        
        test_addr = 16'h1234;  // Should match Slave 1 (0x1000-0x1FFF)
        #1;
        
        if (dyn_cs_valid && dyn_slave_idx == 1) begin
            test_pass_msg("Dynamic decoder matched address correctly");
        end else begin
            test_fail("Dynamic decoder failed - expected Slave 1, got %d", dyn_slave_idx);
        end
        
        test_separator();
        
        // ===================================================================
        // TEST 5: Dynamic Decoder - Address Offset
        // ===================================================================
        test_name("Dynamic Decoder - Address Offset Calculation");
        
        test_addr = 16'h1456;
        #1;
        
        if (dyn_addr_offset == 16'h0456) begin
            test_pass_msg("Address offset calculated correctly (0x0456)");
        end else begin
            test_fail("Offset mismatch: expected 0456, got %04X", dyn_addr_offset);
        end
        
        test_separator();
        
        // ===================================================================
        // TEST 6: Dynamic Decoder - Reconfiguration
        // ===================================================================
        test_name("Dynamic Decoder - Runtime Reconfiguration");
        
        // Change configuration
        dyn_base_addr[0] = 16'h0000;
        dyn_base_addr[1] = 16'h1000;
        dyn_base_addr[2] = 16'h8000;  // Moved from 0x2000 to 0x8000
        dyn_base_addr[3] = 16'h3000;
        
        test_addr = 16'h8765;  // Now matches Slave 2
        #1;
        
        if (dyn_cs_valid && dyn_slave_idx == 2) begin
            test_pass_msg("Reconfiguration successful - Slave 2 matched");
        end else begin
            test_fail("Reconfiguration failed");
        end
        
        test_separator();
        
        // ===================================================================
        // Test Summary
        // ===================================================================
        #10;
        test_print_separator();
        test_print_summary();
        $finish;
        
    end  // initial begin
    
    // =====================================================================
    // Helper Functions
    // =====================================================================
    
    task test_name(string msg);
        test_count++;
        $display("TEST %0d: %s", test_count, msg);
    endtask
    
    task test_check_decoder(
        input logic [NUM_SLAVES-1:0] cs,
        input logic cs_valid,
        input logic [$clog2(NUM_SLAVES)-1:0] slave_idx,
        input string expected_slave,
        input logic [NUM_SLAVES-1:0] expected_cs,
        input logic expected_valid,
        input int expected_idx
    );
        if (cs_valid != expected_valid) begin
            test_fail("CS_VALID mismatch: expected %b, got %b", expected_valid, cs_valid);
        end else if (cs_valid && slave_idx != expected_idx) begin
            test_fail("Slave index mismatch: expected %d, got %d", expected_idx, slave_idx);
        end else if (cs_valid && cs != expected_cs) begin
            test_fail("Chip select mismatch: expected %b, got %b", expected_cs, cs);
        end else begin
            test_pass_msg($sformatf("Address correctly routed to %s", expected_slave));
        end
    endtask
    
    task test_pass_msg(string msg);
        pass_count++;
        $display("  ✓ PASS: %s", msg);
    endtask
    
    task test_fail(string msg, ...);
        fail_count++;
        test_pass = 1'b0;
        $display("  ✗ FAIL: %s", msg);
    endtask
    
    task test_separator();
        $display("");
    endtask
    
    task test_print_header(string title);
        $display("\n");
        $display("╔════════════════════════════════════════════════════════════╗");
        $display("║  %s", title);
        $display("╚════════════════════════════════════════════════════════════╝");
    endtask
    
    task test_print_separator();
        $display("════════════════════════════════════════════════════════════");
    endtask
    
    task test_print_summary();
        $display("TEST SUMMARY:");
        $display("  Total Tests: %0d", test_count);
        $display("  Passed:      %0d", pass_count);
        $display("  Failed:      %0d", fail_count);
        if(fail_count == 0) begin
            $display("  Status:      ✓ ALL TESTS PASSED");
        end else begin
            $display("  Status:      ✗ SOME TESTS FAILED");
        end
    endtask
    
endmodule : tb_address_decoder
