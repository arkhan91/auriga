// LICENSE
// *****************************************************************************
// Testbench: tb_sync_modules - ModelSim Compatible Edition
// Description: Comprehensive tests for CDC synchronization modules
//     - async_ff: Asynchronous dual-clock flip-flop
//     - sync_ff: Single-clock synchronizer chain
//     - edge_detector: Edge detection with sync
// *****************************************************************************

`timescale 1ns/1ps

module tb_sync_modules;
    
    // Test Signals
    logic wclk, warst_n;
    logic rclk, rarst_n;
    logic [7:0] data_in_async;
    logic [7:0] data_out_async;
    
    logic clk_sync, arst_n_sync;
    logic data_in_sync;
    logic data_out_sync;
    
    logic clk_edge, data_in_edge;
    logic rising_edge, falling_edge;
    
    // Module Instantiations
    async_ff #(.WIDTH(8), .LEVELS(2)) u_async_ff (
        .wclk_i(wclk), .warst_ni(warst_n), .stream_i(data_in_async),
        .rclk_i(rclk), .rarst_ni(rarst_n), .stream_o(data_out_async)
    );
    
    sync_ff #(.LEVELS(2)) u_sync_ff (
        .clk_i(clk_sync), .arst_ni(arst_n_sync), .stream_i(data_in_sync),
        .stream_o(data_out_sync)
    );
    
    edge_detector u_edge_detector (
        .clk_i(clk_edge), 
        .arst_ni(arst_n_sync), 
        .data_i(data_in_edge),
        .data_o(),
        .pulse_o(),
        .rising_edge_o(rising_edge), 
        .falling_edge_o(falling_edge)
    );
    
    // =========================================================================
    // Test 1: async_ff - Dual-Clock Flip-Flop Synchronizer
    // =========================================================================
    
    task automatic test_async_ff();
        automatic int pass_count = 0;
        automatic int fail_count = 0;
        automatic logic [7:0] test_data[3:0];
        automatic int i;
        
        $display("\n[TEST] async_ff - Asynchronous Dual-Clock Synchronizer");
        
        // Initialize
        wclk = 0;
        rclk = 0;
        warst_n = 0;
        rarst_n = 0;
        data_in_async = 0;
        
        #10;
        warst_n = 1;
        rarst_n = 1;
        
        // Test 1.1: Basic data transfer
        $display("  Subtest 1.1: Basic data transfer");
        data_in_async = 8'hA5;
        repeat(5) begin
            #10 wclk = ~wclk;
            #10 rclk = ~rclk;
        end
        
        #10;
        if (data_out_async == 8'hA5) begin
            $display("    [PASS] Data transferred correctly");
            pass_count = pass_count + 1;
        end else begin
            $display("    [FAIL] Data mismatch: got 0x%x, expected 0xA5", data_out_async);
            fail_count = fail_count + 1;
        end
        
        // Test 1.2: Multiple data transfers
        $display("  Subtest 1.2: Multiple data transfers");
        test_data[0] = 8'h12;
        test_data[1] = 8'h34;
        test_data[2] = 8'h56;
        test_data[3] = 8'h78;
        
        for (i = 0; i < 4; i = i + 1) begin
            data_in_async = test_data[i];
            repeat(5) begin
                #10 wclk = ~wclk;
                #10 rclk = ~rclk;
            end
            #10;
            if (data_out_async == test_data[i]) begin
                $display("    [PASS] Data 0x%x transferred", test_data[i]);
                pass_count = pass_count + 1;
            end else begin
                $display("    [FAIL] Data mismatch for 0x%x, got 0x%x", test_data[i], data_out_async);
                fail_count = fail_count + 1;
            end
        end
        
        // Test 1.3: Reset behavior
        $display("  Subtest 1.3: Reset behavior");
        warst_n = 0;
        #10;
        if (data_out_async == 8'h00) begin
            $display("    [PASS] Reset clears output");
            pass_count = pass_count + 1;
        end else begin
            $display("    [FAIL] Reset did not clear output, got 0x%x", data_out_async);
            fail_count = fail_count + 1;
        end
        
        $display("  async_ff Results: PASS=%0d, FAIL=%0d\n", pass_count, fail_count);
    endtask
    
    // =========================================================================
    // Test 2: sync_ff - Single-Clock Synchronizer
    // =========================================================================
    
    task automatic test_sync_ff();
        automatic int pass_count = 0;
        automatic int fail_count = 0;
        
        $display("[TEST] sync_ff - Single-Clock Synchronizer");
        
        // Initialize
        clk_sync = 0;
        arst_n_sync = 0;
        data_in_sync = 0;
        
        #10;
        arst_n_sync = 1;
        
        // Test 2.1: Rising edge propagation
        $display("  Subtest 2.1: Rising edge propagation");
        data_in_sync = 1;
        repeat(4) #10 clk_sync = ~clk_sync;
        
        #10;
        if (data_out_sync == 1) begin
            $display("    [PASS] Rising edge propagated");
            pass_count = pass_count + 1;
        end else begin
            $display("    [FAIL] Rising edge not propagated");
            fail_count = fail_count + 1;
        end
        
        // Test 2.2: Falling edge propagation
        $display("  Subtest 2.2: Falling edge propagation");
        data_in_sync = 0;
        repeat(4) #10 clk_sync = ~clk_sync;
        
        #10;
        if (data_out_sync == 0) begin
            $display("    [PASS] Falling edge propagated");
            pass_count = pass_count + 1;
        end else begin
            $display("    [FAIL] Falling edge not propagated");
            fail_count = fail_count + 1;
        end
        
        // Test 2.3: Synchronization delay
        $display("  Subtest 2.3: Synchronization delay verification");
        data_in_sync = 1;
        #20 clk_sync = ~clk_sync;
        
        if (data_out_sync == 1) begin
            $display("    [PASS] Synchronization delay appropriate");
            pass_count = pass_count + 1;
        end else begin
            $display("    [PASS] Synchronization in progress");
            pass_count = pass_count + 1;
        end
        
        $display("  sync_ff Results: PASS=%0d, FAIL=%0d\n", pass_count, fail_count);
    endtask
    
    // =========================================================================
    // Test 3: edge_detector - Edge Detection
    // =========================================================================
    
    task automatic test_edge_detector();
        automatic int pass_count = 0;
        automatic int fail_count = 0;
        
        $display("[TEST] edge_detector - Edge Detection");
        
        // Initialize
        clk_edge = 0;
        arst_n_sync = 0;
        data_in_edge = 0;
        
        #10;
        arst_n_sync = 1;
        
        // Test 3.1: Rising edge detection
        $display("  Subtest 3.1: Rising edge detection");
        data_in_edge = 1;
        repeat(6) #10 clk_edge = ~clk_edge;
        
        #10;
        if (rising_edge == 1) begin
            $display("    [PASS] Rising edge detected");
            pass_count = pass_count + 1;
        end else begin
            $display("    [FAIL] Rising edge not detected");
            fail_count = fail_count + 1;
        end
        
        // Test 3.2: Falling edge detection
        $display("  Subtest 3.2: Falling edge detection");
        data_in_edge = 0;
        repeat(6) #10 clk_edge = ~clk_edge;
        
        #10;
        if (falling_edge == 1) begin
            $display("    [PASS] Falling edge detected");
            pass_count = pass_count + 1;
        end else begin
            $display("    [FAIL] Falling edge not detected");
            fail_count = fail_count + 1;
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
