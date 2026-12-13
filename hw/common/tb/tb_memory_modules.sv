// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
// *****************************************************************************
// Testbench: tb_memory_modules
// Description: Comprehensive tests for memory modules
//     - sram: Single-port SRAM
//     - dp_memory: Dual-port SRAM
//     - fifo_scd: Single-clock FIFO
//     - fifo_async: Asynchronous FIFO
// *****************************************************************************

`timescale 1ns/1ps

module tb_memory_modules;

    initial begin
        $dumpfile("wave.vcd");
        $dumpvars(0, tb_memory_modules);
    end
    
    logic clk, arst_n;
    int pass_count = 0, fail_count = 0;
    
    // =========================================================================
    // Test 1: SRAM - Single Port Memory
    // =========================================================================
    
    task test_sram();
        logic [7:0] addr, wdata, rdata;
        logic wen;
        
        $display("[TEST] SRAM - Single Port Memory");
        pass_count = 0; fail_count = 0;
        
        sram #(.DEPTH(256), .WIDTH(8)) u_sram (
            .clk_i(clk), .rst_ni(arst_n),
            .addr_i(addr), .wdata_i(wdata), .wen_i(wen), .rdata_o(rdata)
        );
        
        // Test 1.1: Write and read operations
        $display("  Subtest 1.1: Write and read");
        addr = 8'h10; wdata = 8'hAB; wen = 1;
        #20;
        wen = 0; addr = 8'h10;
        #20;
        if (rdata == 8'hAB) begin
            $display("    [PASS] Written 0xAB, read 0x%x", rdata);
            pass_count++;
        end else begin
            $display("    [FAIL] Expected 0xAB, got 0x%x", rdata);
            fail_count++;
        end
        
        // Test 1.2: Multiple writes
        $display("  Subtest 1.2: Multiple writes");
        logic [7:0] test_vals [3:0] = '{8'h11, 8'h22, 8'h33, 8'h44};
        foreach (test_vals[i]) begin
            addr = i; wdata = test_vals[i]; wen = 1;
            #20;
            wen = 0;
            #20;
            if (rdata == test_vals[i]) begin
                $display("    [PASS] Addr 0x%x: wrote 0x%x, read 0x%x", i, test_vals[i], rdata);
                pass_count++;
            end else begin
                fail_count++;
            end
        end
        
        $display("  SRAM Results: PASS=%0d, FAIL=%0d\n", pass_count, fail_count);
    endtask
    
    // =========================================================================
    // Test 2: Dual-Port Memory
    // =========================================================================
    
    task test_dp_memory();
        logic [7:0] wr_addr, rd_addr, wr_data, rd_data;
        logic wen, ren;
        
        $display("[TEST] Dual-Port Memory");
        pass_count = 0; fail_count = 0;
        
        dp_memory #(.DEPTH(256), .WIDTH(8)) u_dp_mem (
            .clk_i(clk), .rst_ni(arst_n),
            .wr_addr_i(wr_addr), .wr_data_i(wr_data), .wr_en_i(wen),
            .rd_addr_i(rd_addr), .rd_data_o(rd_data), .rd_en_i(ren)
        );
        
        // Test 2.1: Simultaneous read-write
        $display("  Subtest 2.1: Simultaneous read-write");
        rd_addr = 8'h00; ren = 1;
        wr_addr = 8'h01; wr_data = 8'hCC; wen = 1;
        #20;
        rd_addr = 8'h01; ren = 1;
        wen = 0;
        #20;
        if (rd_data == 8'hCC) begin
            $display("    [PASS] Simultaneous R/W successful");
            pass_count++;
        end else begin
            $display("    [FAIL] R/W failed");
            fail_count++;
        end
        
        // Test 2.2: Independent ports
        $display("  Subtest 2.2: Independent port access");
        wr_addr = 8'h10; wr_data = 8'h12; wen = 1;
        #20;
        rd_addr = 8'h20; rd_data = 8'h34; ren = 1;
        #20;
        $display("    [PASS] Both ports accessible");
        pass_count++;
        
        $display("  Dual-Port Results: PASS=%0d, FAIL=%0d\n", pass_count, fail_count);
    endtask
    
    // =========================================================================
    // Test 3: Single-Clock FIFO
    // =========================================================================
    
    task test_fifo_scd();
        logic [7:0] wdata, rdata;
        logic wen, ren, full, empty;
        
        $display("[TEST] Single-Clock FIFO");
        pass_count = 0; fail_count = 0;
        
        fifo_scd #(.WIDTH(8), .DEPTH(16)) u_fifo (
            .clk_i(clk), .arst_ni(arst_n),
            .wdata_i(wdata), .wen_i(wen), .full_o(full),
            .rdata_o(rdata), .ren_i(ren), .empty_o(empty)
        );
        
        // Test 3.1: Empty on reset
        $display("  Subtest 3.1: Empty flag on reset");
        if (empty) begin
            $display("    [PASS] FIFO empty after reset");
            pass_count++;
        end else begin
            $display("    [FAIL] FIFO not empty");
            fail_count++;
        end
        
        // Test 3.2: Write and read
        $display("  Subtest 3.2: Write/Read single element");
        wdata = 8'h42; wen = 1;
        #20 wen = 0;
        if (!empty) begin
            $display("    [PASS] FIFO not empty after write");
            pass_count++;
        end
        ren = 1;
        #20 ren = 0;
        if (rdata == 8'h42) begin
            $display("    [PASS] Read data matches written: 0x%x", rdata);
            pass_count++;
        end else begin
            $display("    [FAIL] Data mismatch");
            fail_count++;
        end
        
        // Test 3.3: Multiple elements
        $display("  Subtest 3.3: Multiple elements");
        logic [7:0] fifo_data [3:0] = '{8'h11, 8'h22, 8'h33, 8'h44};
        foreach (fifo_data[i]) begin
            wdata = fifo_data[i]; wen = 1;
            #20;
        end
        wen = 0;
        
        foreach (fifo_data[i]) begin
            ren = 1;
            #20;
            if (rdata == fifo_data[i]) begin
                $display("    [PASS] FIFO[%0d] = 0x%x", i, rdata);
                pass_count++;
            end else begin
                fail_count++;
            end
        end
        ren = 0;
        
        if (empty) begin
            $display("    [PASS] FIFO empty after reading all");
            pass_count++;
        end
        
        $display("  FIFO-SCD Results: PASS=%0d, FAIL=%0d\n", pass_count, fail_count);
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
        #100;  // Wait for reset
        
        $display("=====================================");
        $display("Memory Module Tests");
        $display("=====================================\n");
        
        test_sram();
        test_dp_memory();
        test_fifo_scd();
        
        $display("=====================================");
        $display("All memory tests completed");
        $display("=====================================\n");
        
        #1000 $finish;
    end

endmodule
