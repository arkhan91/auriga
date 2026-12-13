// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
// *****************************************************************************
// Testbench: tb_control_modules
// Description: Comprehensive tests for control and arbitration modules
//     - counter: Up/down counter with load
//     - priority_arbiter: Multi-port arbitration
//     - mux_demux: Multiplexer/demultiplexer
// *****************************************************************************

`timescale 1ns/1ps

module tb_control_modules;

    initial begin
        $dumpfile("wave.vcd");
        $dumpvars(0, tb_control_modules);
    end
    
    logic clk, arst_n;
    int pass_count = 0, fail_count = 0;
    
    // =========================================================================
    // Test 1: Counter - Up/Down Counter with Load
    // =========================================================================
    
    task test_counter();
        logic [7:0] data_in, data_out;
        logic load, type_i;  // type_i: 1=count up, 0=count down
        logic overflow;
        
        $display("[TEST] Counter - Up/Down Counter");
        pass_count = 0; fail_count = 0;
        
        counter #(.WIDTH(8)) u_counter (
            .clk_i(clk), .arst_ni(arst_n),
            .load_i(load), .type_i(type_i), .data_i(data_in),
            .data_o(data_out), .over_flow_o(overflow)
        );
        
        // Test 1.1: Reset value
        $display("  Subtest 1.1: Initial reset value");
        if (data_out == 8'h00) begin
            $display("    [PASS] Counter initialized to 0x00");
            pass_count++;
        end else begin
            $display("    [FAIL] Expected 0x00, got 0x%x", data_out);
            fail_count++;
        end
        
        // Test 1.2: Count up
        $display("  Subtest 1.2: Count up");
        type_i = 1; load = 0;  // Count up mode
        repeat(10) #20;
        if (data_out == 8'h0A) begin
            $display("    [PASS] Counted to 0x%x", data_out);
            pass_count++;
        end else begin
            $display("    [FAIL] Expected 0x0A, got 0x%x", data_out);
            fail_count++;
        end
        
        // Test 1.3: Load function
        $display("  Subtest 1.3: Load function");
        data_in = 8'h42; load = 1;
        #20;
        load = 0;
        #20;
        if (data_out == 8'h42) begin
            $display("    [PASS] Loaded value 0x42");
            pass_count++;
        end else begin
            $display("    [FAIL] Load failed, got 0x%x", data_out);
            fail_count++;
        end
        
        // Test 1.4: Count down
        $display("  Subtest 1.4: Count down");
        type_i = 0;  // Count down mode
        repeat(5) #20;
        if (data_out == 8'h3D) begin
            $display("    [PASS] Counted down to 0x%x", data_out);
            pass_count++;
        end else begin
            $display("    [FAIL] Expected 0x3D, got 0x%x", data_out);
            fail_count++;
        end
        
        $display("  Counter Results: PASS=%0d, FAIL=%0d\n", pass_count, fail_count);
    endtask
    
    // =========================================================================
    // Test 2: Priority Arbiter - Round-Robin Arbitration
    // =========================================================================
    
    task test_priority_arbiter();
        logic [3:0] req_i;
        logic [3:0] grant_o;
        logic grant_valid;
        
        $display("[TEST] Priority Arbiter - Round-Robin");
        pass_count = 0; fail_count = 0;
        
        priority_arbiter #(.NUM_PORTS(4), .ARB_MODE("RR")) u_arb (
            .clk_i(clk), .arst_ni(arst_n),
            .req_i(req_i), .grant_o(grant_o), .grant_valid_o(grant_valid)
        );
        
        // Test 2.1: No requests
        $display("  Subtest 2.1: No requests");
        req_i = 4'b0000;
        #20;
        if (!grant_valid) begin
            $display("    [PASS] No grant when no requests");
            pass_count++;
        end else begin
            $display("    [FAIL] Invalid grant");
            fail_count++;
        end
        
        // Test 2.2: Single request
        $display("  Subtest 2.2: Single request");
        req_i = 4'b0100;  // Port 2 requests
        #20;
        if (grant_o == 4'b0100 && grant_valid) begin
            $display("    [PASS] Port 2 granted");
            pass_count++;
        end else begin
            $display("    [FAIL] Grant mismatch");
            fail_count++;
        end
        
        // Test 2.3: Multiple requests (round-robin)
        $display("  Subtest 2.3: Multiple requests");
        req_i = 4'b1111;  // All ports request
        #20;
        int first_grant = grant_o;
        #40;  // Wait for pointer advancement
        int second_grant = grant_o;
        if (first_grant != second_grant) begin
            $display("    [PASS] Round-robin rotation working");
            pass_count++;
        end else begin
            $display("    [FAIL] Pointer not advancing");
            fail_count++;
        end
        
        $display("  Priority Arbiter Results: PASS=%0d, FAIL=%0d\n", pass_count, fail_count);
    endtask
    
    // =========================================================================
    // Test 3: Multiplexer/Demultiplexer
    // =========================================================================
    
    task test_mux_demux();
        logic [7:0] mux_in [3:0];
        logic [1:0] sel;
        logic [7:0] mux_out;
        logic [3:0] demux_valid;
        logic [7:0] demux_out [3:0];
        
        $display("[TEST] Multiplexer/Demultiplexer");
        pass_count = 0; fail_count = 0;
        
        mux #(.DATA_WIDTH(8), .NUM_PORTS(4)) u_mux (
            .data_i(mux_in), .sel_i(sel), .data_o(mux_out)
        );
        
        demux #(.DATA_WIDTH(8), .NUM_PORTS(4)) u_demux (
            .data_i(mux_out), .sel_i(sel), .data_o(demux_out), .valid_o(demux_valid)
        );
        
        // Test 3.1: Mux selection
        $display("  Subtest 3.1: Multiplexer selection");
        mux_in[0] = 8'h11;
        mux_in[1] = 8'h22;
        mux_in[2] = 8'h33;
        mux_in[3] = 8'h44;
        
        sel = 2'b00; #10;
        if (mux_out == 8'h11) begin
            $display("    [PASS] Mux selected port 0: 0x%x", mux_out);
            pass_count++;
        end
        
        sel = 2'b10; #10;
        if (mux_out == 8'h33) begin
            $display("    [PASS] Mux selected port 2: 0x%x", mux_out);
            pass_count++;
        end
        
        // Test 3.2: Demux routing
        $display("  Subtest 3.2: Demultiplexer routing");
        sel = 2'b01; #10;
        if (demux_valid[1] && demux_out[1] == mux_out) begin
            $display("    [PASS] Demux routed to port 1");
            pass_count++;
        end else begin
            $display("    [FAIL] Demux routing failed");
            fail_count++;
        end
        
        $display("  Mux/Demux Results: PASS=%0d, FAIL=%0d\n", pass_count, fail_count);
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
        $display("Control Module Tests");
        $display("=====================================\n");
        
        test_counter();
        test_priority_arbiter();
        test_mux_demux();
        
        $display("=====================================");
        $display("All control tests completed");
        $display("=====================================\n");
        
        #1000 $finish;
    end

endmodule
