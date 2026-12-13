// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
// *****************************************************************************
// Module: tb_utils
// Description:
//     Test utilities and common functions for testbenches.
//     Provides clock generation, reset management, and reporting utilities.
// *****************************************************************************

`ifndef TB_UTILS_SVH
`define TB_UTILS_SVH

// Clock generation with configurable period
class ClockGenerator;
    logic clk;
    real period_ns;
    bit stop_flag;
    
    function new(real period);
        this.period_ns = period;
        this.clk = 0;
        this.stop_flag = 0;
    endfunction
    
    task generate_clock();
        while (!stop_flag) begin
            #(period_ns/2) clk = ~clk;
        end
    endtask
    
    task stop();
        stop_flag = 1;
    endtask
endclass

// Reset generator - active low
task reset_sequence(output logic arst_n, input logic clk, input int reset_cycles = 5);
    arst_n = 0;
    repeat(reset_cycles) @(posedge clk);
    arst_n = 1;
endtask

// Wait for N clock cycles
task wait_cycles(input logic clk, input int cycles);
    repeat(cycles) @(posedge clk);
endtask

// Test result tracking
class TestResults;
    int pass_count;
    int fail_count;
    string test_name;
    
    function new(string name);
        test_name = name;
        pass_count = 0;
        fail_count = 0;
    endfunction
    
    task check_equal(logic [31:0] actual, logic [31:0] expected, string msg);
        if (actual == expected) begin
            pass_count++;
            $display("[PASS] %s: %s (actual=0x%x, expected=0x%x)", test_name, msg, actual, expected);
        end else begin
            fail_count++;
            $display("[FAIL] %s: %s (actual=0x%x, expected=0x%x)", test_name, msg, actual, expected);
        end
    endtask
    
    task print_results();
        $display("\n========================================");
        $display("Test Results for: %s", test_name);
        $display("  PASS: %0d", pass_count);
        $display("  FAIL: %0d", fail_count);
        $display("  TOTAL: %0d", pass_count + fail_count);
        $display("========================================\n");
    endtask
endclass

// Edge detection for synchronization verification
function automatic bit detect_rising_edge(logic signal, logic prev_signal);
    return (!prev_signal && signal);
endfunction

function automatic bit detect_falling_edge(logic signal, logic prev_signal);
    return (prev_signal && !signal);
endfunction

// Delay measurement for CDC paths
task measure_propagation_delay(input logic source, output logic dest, output int delay);
    int start_time, end_time;
    start_time = $time;
    wait(dest != source);
    end_time = $time;
    delay = end_time - start_time;
endtask

`endif
