// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
// *****************************************************************************
// Testbench: tb_utility_modules
// Description: Tests for encoding and utility modules
//     - bin_to_gray: Binary to Gray code conversion
//     - gray_to_bin: Gray to Binary conversion
//     - clk_mux: Clock multiplexer
//     - lfsr: Linear Feedback Shift Register
// *****************************************************************************

`timescale 1ns/1ps

module tb_utility_modules;
    
    logic clk, arst_n;
    int pass_count = 0, fail_count = 0;

    logic [7:0] bin_in;
    logic [7:0] gray_out;
    logic [7:0] test_vals [7:0];
    logic [7:0] expected [7:0];
    logic [7:0] prev_gray;
    logic [7:0] prev_val;
    bit single_bit_change;
    int bit_count = 0;
    int unique_vals;
    logic [7:0] static_val;
    logic [7:0] xor_res;
    logic [1:0] clk_in;
    logic sel;
    logic clk_out;
    
    bin_to_gray #(.WIDTH(8)) u_b2g (
       .bin_data_i(bin_in), .gray_data_o(gray_out)
    ); 
          
    gray_to_bin #(.WIDTH(8)) u_g2b (
        .gray_data_i(gray_in), .bin_data_o(bin_out)
    );
    
    bin_to_gray #(.WIDTH(8)) u_b2g_verify (
        .bin_data_i(bin_out), .gray_data_o(gray_verify)
    );
    clk_mux #(.NUM_CLOCKS(2)) u_mux (
        .clk_in(clk_in), .sel(sel), .clk_out(clk_out)
    );
    lfsr #(.LFSR_WIDTH(8), .DATA_WIDTH(8)) u_lfsr (
        .clk_i(clk), .arst_ni(arst_n), .en_i(en),
        .data_o(data_out)
    );
    // =========================================================================
    // Test 1: Binary to Gray Code Conversion
    // =========================================================================
    
    task test_bin_to_gray();

        
        $display("[TEST] Binary to Gray Code Converter");
        pass_count = 0; fail_count = 0;
        

        
        // Test 1.1: Base cases
        $display("  Subtest 1.1: Base cases");
        test_vals  = '{
            8'h00, 8'h01, 8'h02, 8'h03,
            8'h04, 8'h05, 8'h06, 8'h07
        };
        expected  = '{
            8'h00, 8'h01, 8'h03, 8'h02,
            8'h06, 8'h07, 8'h05, 8'h04
        };
        
        foreach (test_vals[i]) begin
            bin_in = test_vals[i];
            #5;
            if (gray_out == expected[i]) begin
                $display("    [PASS] 0x%x -> 0x%x", bin_in, gray_out);
                pass_count++;
            end else begin
                $display("    [FAIL] 0x%x -> 0x%x (expected 0x%x)", bin_in, gray_out, expected[i]);
                fail_count++;
            end
        end
        
        // Test 1.2: Single-bit transitions
        $display("  Subtest 1.2: Single-bit transitions");
        bin_in = 8'h00; #5;
        prev_gray = gray_out;
        single_bit_change = 1;
        
        for (int i = 1; i < 256; i++) begin
            bin_in = i; #5;
            bit_count = 0;
            xor_res = gray_out ^ prev_gray;
            for (int j = 0; j < 8; j++) begin
                if (xor_res[j]) bit_count++;
            end
            if (bit_count != 1) single_bit_change = 0;
            prev_gray = gray_out;
        end
        
        if (single_bit_change) begin
            $display("    [PASS] Gray code property verified (single-bit transitions)");
            pass_count++;
        end else begin
            $display("    [FAIL] Multi-bit transition detected");
            fail_count++;
        end
        
        $display("  Binary to Gray Results: PASS=%0d, FAIL=%0d\n", pass_count, fail_count);
    endtask
    
    // =========================================================================
    // Test 2: Gray to Binary Conversion (Inverse)
    // =========================================================================
    
    task test_gray_to_bin();
        logic [7:0] gray_in;
        logic [7:0] bin_out;
        logic [7:0] gray_verify;
        
        $display("[TEST] Gray to Binary Converter");
        pass_count = 0; fail_count = 0;
  
        
        // Test 2.1: Conversion accuracy
        $display("  Subtest 2.1: Conversion accuracy");
        for (int i = 0; i < 256; i++) begin
            gray_in = i;
            #5;
            if (gray_verify == gray_in) begin
                if (i % 64 == 0) $display("    [PASS] Value 0x%x converts correctly", bin_out);
                pass_count++;
            end else begin
                $display("    [FAIL] Gray 0x%x: got bin 0x%x, verify gave gray 0x%x", 
                         gray_in, bin_out, gray_verify);
                fail_count++;
            end
        end
        
        $display("  Gray to Binary Results: PASS=%0d, FAIL=%0d\n", pass_count, fail_count);
    endtask
    
    // =========================================================================
    // Test 3: Clock Multiplexer
    // =========================================================================
    
    task test_clk_mux();

        $display("[TEST] Clock Multiplexer");
        pass_count = 0; fail_count = 0;
        

        
        // Test 3.1: Clock selection
        $display("  Subtest 3.1: Clock source selection");
        clk_in[0] = 0;
        clk_in[1] = 0;
        
        // Sel = 0 -> Output = clk_in[0]
        sel = 1'b0;
        #5;
        clk_in[0] = 1;
        #5;
        if (clk_out == 1) begin
            $display("    [PASS] Output follows clk_in[0] when sel=0");
            pass_count++;
        end
        
        // Sel = 1 -> Output = clk_in[1]
        sel = 1'b1;
        clk_in[0] = 0;
        clk_in[1] = 1;
        #5;
        if (clk_out == 1) begin
            $display("    [PASS] Output follows clk_in[1] when sel=1");
            pass_count++;
        end
        
        $display("  Clock Multiplexer Results: PASS=%0d, FAIL=%0d\n", pass_count, fail_count);
    endtask
    
    // =========================================================================
    // Test 4: LFSR - Linear Feedback Shift Register
    // =========================================================================
    
    task test_lfsr();
        logic [7:0] data_out;
        logic en;
        
        $display("[TEST] LFSR - Linear Feedback Shift Register");
        pass_count = 0; fail_count = 0;
        

        
        // Test 4.1: LFSR sequence generation
        $display("  Subtest 4.1: LFSR sequence");
        en = 1;
        prev_val = 0;
        unique_vals = 0;
        
        repeat(256) begin
            @(posedge clk);
            if (data_out != prev_val) unique_vals++;
            prev_val = data_out;
        end
        
        if (unique_vals > 200) begin  // Should generate many unique values
            $display("    [PASS] LFSR generated %d unique values", unique_vals);
            pass_count++;
        end else begin
            $display("    [FAIL] Insufficient unique values: %d", unique_vals);
            fail_count++;
        end
        
        // Test 4.2: Disable/enable
        $display("  Subtest 4.2: Enable/disable control");
        en = 0;
        @(posedge clk);
        static_val = data_out;
        @(posedge clk);
        if (data_out == static_val) begin
            $display("    [PASS] Output held when disabled");
            pass_count++;
        end else begin
            fail_count++;
        end
        
        en = 1;
        @(posedge clk);
        if (data_out != static_val) begin
            $display("    [PASS] Output updates when re-enabled");
            pass_count++;
        end else begin
            fail_count++;
        end
        
        $display("  LFSR Results: PASS=%0d, FAIL=%0d\n", pass_count, fail_count);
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
        $display("Utility Module Tests");
        $display("=====================================\n");
        
        test_bin_to_gray();
        test_gray_to_bin();
        test_clk_mux();
        test_lfsr();
        
        $display("=====================================");
        $display("All utility tests completed");
        $display("=====================================\n");
        
        #1000 $finish;
    end

endmodule
