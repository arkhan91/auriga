// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
// *****************************************************************************
// Testbench: tb_soc_modules
// Description: Address decoder regression; TileLink fabric tests are maintained
//     under hw/interconnects/tilelink/tb/.
// *****************************************************************************

`timescale 1ns/1ps

module tb_soc_modules;

    initial begin
        $dumpfile("wave.vcd");
        $dumpvars(0, tb_soc_modules);
    end
    
    logic clk, arst_n;
    int pass_count = 0, fail_count = 0;
    
    // =========================================================================
    // Test 1: Address Decoder
    // =========================================================================
    
    task test_address_decoder();
        logic [31:0] addr;
        logic [3:0] cs;
        logic cs_valid, cs_error;
        logic [1:0] slave_idx;
        logic [31:0] offset;
        
        $display("[TEST] Address Decoder");
        pass_count = 0; fail_count = 0;
        
        address_decoder #(.NUM_SLAVES(4), .ADDR_WIDTH(32)) u_decoder (
            .addr_i(addr),
            .cs_o(cs), .cs_valid_o(cs_valid), .cs_error_o(cs_error),
            .selected_slave_o(slave_idx), .addr_offset_o(offset)
        );
        
        // Configuration (hardcoded in decoder):
        // Slave 0: 0x0000_0000 - 0x0000_FFFF
        // Slave 1: 0x0001_0000 - 0x0001_FFFF
        // Slave 2: 0x0002_0000 - 0x0002_FFFF
        // Slave 3: 0x0003_0000 - 0x0003_FFFF
        
        // Test 1.1: Slave 0 address range
        $display("  Subtest 1.1: Slave 0 selection");
        addr = 32'h0000_1234;
        #10;
        if (cs_valid && cs[0] && !cs_error) begin
            $display("    [PASS] Slave 0 selected for 0x%x", addr);
            pass_count++;
        end else begin
            $display("    [FAIL] Slave 0 not selected");
            fail_count++;
        end
        
        // Test 1.2: Slave 2 address range
        $display("  Subtest 1.2: Slave 2 selection");
        addr = 32'h0002_5678;
        #10;
        if (cs_valid && cs[2] && slave_idx == 2) begin
            $display("    [PASS] Slave 2 selected for 0x%x", addr);
            pass_count++;
        end else begin
            $display("    [FAIL] Slave 2 not selected");
            fail_count++;
        end
        
        // Test 1.3: Address offset calculation
        $display("  Subtest 1.3: Address offset");
        addr = 32'h0001_ABCD;
        #10;
        if (offset == 32'h0000_ABCD) begin
            $display("    [PASS] Offset calculated correctly: 0x%x", offset);
            pass_count++;
        end else begin
            $display("    [FAIL] Offset mismatch: 0x%x", offset);
            fail_count++;
        end
        
        // Test 1.4: Unmapped address
        $display("  Subtest 1.4: Unmapped address");
        addr = 32'hFFFF_0000;
        #10;
        if (!cs_valid) begin
            $display("    [PASS] Unmapped address detected");
            pass_count++;
        end else begin
            $display("    [FAIL] Should not select any slave");
            fail_count++;
        end
        
        $display("  Address Decoder Results: PASS=%0d, FAIL=%0d\n", pass_count, fail_count);
    endtask
    
    // =========================================================================
    // Clock and Reset Generation
    // =========================================================================
    
    initial begin
        clk = 0;
        forever #10 clk = ~clk;
    end
    
    initial begin
        arst_n = 0;
        #100 arst_n = 1;
    end
    
    // =========================================================================
    // Main Test Runner
    // =========================================================================
    
    initial begin
        @(posedge arst_n);
        #100;
        
        $display("=====================================");
        $display("SOC Module Tests");
        $display("=====================================\n");
        
        test_address_decoder();
        
        $display("=====================================");
        $display("All SOC tests completed");
        $display("=====================================\n");
        
        #1000 $finish;
    end

endmodule
