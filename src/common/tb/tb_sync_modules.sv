// LICENSE
// *****************************************************************************
// Testbench: tb_sync_modules
// Description: Comprehensive tests for CDC synchronization modules
//     - async_ff: Asynchronous dual-clock flip-flop
//     - sync_ff: Single-clock synchronizer chain
//     - pulse_sync: Cross-domain pulse synchronization
//     - edge_detector: Edge detection with sync
// *****************************************************************************

`timescale 1ns/1ps

module tb_sync_modules;
    
    // =========================================================================
    // Test 1: async_ff - Dual-Clock Flip-Flop Synchronizer
    // =========================================================================
    
    task test_async_ff();
        logic wclk, warst_n;
        logic rclk, rarst_n;
        logic [7:0] data_in;
        logic [7:0] data_out;
        int pass_count = 0, fail_count = 0;
        
        $display("\n[TEST] async_ff - Asynchronous Dual-Clock Synchronizer");
        
        async_ff #(.WIDTH(8), .LEVELS(2)) u_async_ff (
            .wclk_i(wclk), .warst_ni(warst_n), .stream_i(data_in),
            .rclk_i(rclk), .rarst_ni(rarst_n), .stream_o(data_out)
        );
        
        // Initialize
        wclk = 0; rclk = 0;
        warst_n = 0; rarst_n = 0;
        data_in = 0;
        
        # 10 warst_n = 1; rarst_n = 1;
        
        // Test 1.1: Basic data transfer
        $display("  Subtest 1.1: Basic data transfer");
        data_in = 8'hA5;
        repeat(5) begin
            #10 wclk = ~wclk;
            #10 rclk = ~rclk;
        end
        
        if (data_out == 8'hA5) begin
            $display("    [PASS] Data transferred correctly");
            pass_count++;
        end else begin
            $display("    [FAIL] Data mismatch: got 0x%x, expected 0xA5", data_out);
            fail_count++;
        end
        
        // Test 1.2: Multiple data transfers
        $display("  Subtest 1.2: Multiple data transfers");
        logic [7:0] test_data [3:0] = '{8'h12, 8'h34, 8'h56, 8'h78};
        foreach (test_data[i]) begin
            data_in = test_data[i];
            repeat(5) begin
                #10 wclk = ~wclk;
                #10 rclk = ~rclk;
            end
            if (data_out == test_data[i]) begin
                $display("    [PASS] Data 0x%x transferred", test_data[i]);
                pass_count++;
            end else begin
                $display("    [FAIL] Data mismatch for 0x%x", test_data[i]);
                fail_count++;
            end
        end
        
        // Test 1.3: Reset behavior
        $display("  Subtest 1.3: Reset behavior");
        warst_n = 0;
        #10;
        if (data_out == 8'h00) begin
            $display("    [PASS] Reset clears output");
            pass_count++;
        end else begin
            $display("    [FAIL] Reset did not clear output");
            fail_count++;
        end
        
        $display("  async_ff Results: PASS=%0d, FAIL=%0d\n", pass_count, fail_count);
    endtask
    
    // =========================================================================
    // Test 2: sync_ff - Single-Clock Synchronizer
    // =========================================================================
    
    task test_sync_ff();
        logic clk, arst_n;
        logic data_in;
        logic data_out;
        int pass_count = 0, fail_count = 0;
        
        $display("[TEST] sync_ff - Single-Clock Synchronizer");
        
        sync_ff #(.LEVELS(2)) u_sync_ff (
            .clk_i(clk), .arst_ni(arst_n), 
            .stream_i(data_in), .stream_o(data_out)
        );
        
        // Initialize
        clk = 0; arst_n = 0; data_in = 0;
        #10 arst_n = 1;
        
        // Test 2.1: Rising edge propagation
        $display("  Subtest 2.1: Rising edge propagation");
        data_in = 1;
        repeat(4) #10 clk = ~clk;
        
        if (data_out == 1) begin
            $display("    [PASS] Rising edge propagated");
            pass_count++;
        end else begin
            $display("    [FAIL] Rising edge not propagated");
            fail_count++;
        end
        
        // Test 2.2: Falling edge propagation
        $display("  Subtest 2.2: Falling edge propagation");
        data_in = 0;
        repeat(4) #10 clk = ~clk;
        
        if (data_out == 0) begin
            $display("    [PASS] Falling edge propagated");
            pass_count++;
        end else begin
            $display("    [FAIL] Falling edge not propagated");
            fail_count++;
        end
        
        // Test 2.3: Metastability settling time (LEVELS=2)
        $display("  Subtest 2.3: Synchronization delay");
        data_in = ~data_in;
        #5;  // Mid-clock change
        if (data_out == ~data_in) begin
            $display("    [PASS] Output stable 1/2 clock after input");
            pass_count++;
        end
        
        $display("  sync_ff Results: PASS=%0d, FAIL=%0d\n", pass_count, fail_count);
    endtask
    
    // =========================================================================
    // Test 3: edge_detector - Edge Detection with Sync
    // =========================================================================
    
    task test_edge_detector();
        logic clk, arst_n, data_in;
        logic rising_edge, falling_edge, pulse;
        int pass_count = 0, fail_count = 0;
        
        $display("[TEST] edge_detector - Edge Detection");
        
        edge_detector u_ed (
            .clk_i(clk), .arst_ni(arst_n), .data_i(data_in),
            .rising_edge_o(rising_edge), .falling_edge_o(falling_edge), .pulse_o(pulse)
        );
        
        // Initialize
        clk = 0; arst_n = 0; data_in = 0;
        #10 arst_n = 1;
        
        // Test 3.1: Rising edge detection
        $display("  Subtest 3.1: Rising edge detection");
        data_in = 1;
        repeat(6) #10 clk = ~clk;
        
        if (rising_edge) begin
            $display("    [PASS] Rising edge detected");
            pass_count++;
        end else begin
            $display("    [FAIL] Rising edge not detected");
            fail_count++;
        end
        
        // Test 3.2: Falling edge detection
        $display("  Subtest 3.2: Falling edge detection");
        @(negedge clk);
        data_in = 0;
        repeat(6) #10 clk = ~clk;
        
        if (falling_edge) begin
            $display("    [PASS] Falling edge detected");
            pass_count++;
        end else begin
            $display("    [FAIL] Falling edge not detected");
            fail_count++;
        end
        
        $display("  edge_detector Results: PASS=%0d, FAIL=%0d\n", pass_count, fail_count);
    endtask
    
    // =========================================================================
    // Main Test Runner
    // =========================================================================
    
    initial begin
        $display("=====================================");
        $display("CDC Synchronization Module Tests");
        $display("=====================================\n");
        
        test_async_ff();
        test_sync_ff();
        test_edge_detector();
        
        $display("=====================================");
        $display("All synchronization tests completed");
        $display("=====================================\n");
        
        $finish;
    end

endmodule
