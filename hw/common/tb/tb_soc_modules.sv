// LICENSE
// *****************************************************************************
// Testbench: tb_soc_modules
// Description: Comprehensive tests for SOC infrastructure modules
//     - address_decoder: Address range decoding
//     - bus_interconnect: Multi-master/multi-slave bus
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
    // Test 2: Bus Interconnect
    // =========================================================================
    
    task test_bus_interconnect();
        // Master signals
        logic [1:0] [31:0] m_addr;
        logic [1:0] [7:0]  m_wdata;
        logic [1:0]        m_we;
        logic [1:0]        m_valid;
        logic [1:0]        m_ready;
        logic [1:0] [7:0]  m_rdata;
        
        // Slave signals
        logic [3:0] [31:0] s_addr;
        logic [3:0] [7:0]  s_wdata;
        logic [3:0]        s_we;
        logic [3:0]        s_valid;
        logic [3:0]        s_cs;
        logic [3:0]        s_ready;
        logic [3:0] [7:0]  s_rdata;
        
        $display("[TEST] Bus Interconnect");
        pass_count = 0; fail_count = 0;
        
        bus_interconnect #(
            .NUM_MASTERS(2), .NUM_SLAVES(4),
            .ADDR_WIDTH(32), .DATA_WIDTH(8)
        ) u_ic (
            .clk_i(clk), .arst_ni(arst_n),
            .master_addr_i(m_addr), .master_wdata_i(m_wdata),
            .master_we_i(m_we), .master_valid_i(m_valid),
            .master_ready_o(m_ready),
            .master_rdata_o(m_rdata), .master_rvalid_o(),
            .slave_addr_o(s_addr), .slave_wdata_o(s_wdata),
            .slave_we_o(s_we), .slave_valid_o(s_valid),
            .slave_cs_o(s_cs),
            .slave_ready_i(s_ready), .slave_rdata_i(s_rdata),
            .slave_rvalid_i(4'b1111)
        );
        
        // Initialize
        m_addr = '0; m_wdata = '0; m_we = '0; m_valid = '0;
        s_ready = 4'b1111; s_rdata = '0;
        
        // Test 2.1: Single master write
        $display("  Subtest 2.1: Single master write");
        m_addr[0] = 32'h0000_1000;
        m_wdata[0] = 8'hAA;
        m_we[0] = 1;
        m_valid[0] = 1;
        #20;
        m_valid[0] = 0;
        
        if (s_valid[0] && s_we[0] && s_wdata[0] == 8'hAA) begin
            $display("    [PASS] Write routed to slave 0");
            pass_count++;
        end else begin
            $display("    [FAIL] Write routing failed");
            fail_count++;
        end
        
        // Test 2.2: Master arbitration
        $display("  Subtest 2.2: Master arbitration");
        m_valid[0] = 1;
        m_valid[1] = 1;
        m_addr[0] = 32'h0000_0000;
        m_addr[1] = 32'h0001_0000;
        m_wdata[0] = 8'h11;
        m_wdata[1] = 8'h22;
        #20;
        
        // One master should be granted
        if ((s_valid[0] || s_valid[1]) && !(s_valid[0] && s_valid[1])) begin
            $display("    [PASS] Arbitration working (mutual exclusion)");
            pass_count++;
        end else begin
            $display("    [FAIL] Arbitration failed");
            fail_count++;
        end
        
        // Test 2.3: Read data multiplexing
        $display("  Subtest 2.3: Read data multiplexing");
        m_valid = '0; #20;
        m_addr[0] = 32'h0001_2345;
        m_we[0] = 0;
        m_valid[0] = 1;
        s_rdata[1] = 8'h55;
        #20;
        
        if (m_rdata[0] == 8'h55) begin
            $display("    [PASS] Read data multiplexed correctly");
            pass_count++;
        end else begin
            $display("    [FAIL] Read data mismatch");
            fail_count++;
        end
        
        $display("  Bus Interconnect Results: PASS=%0d, FAIL=%0d\n", pass_count, fail_count);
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
        test_bus_interconnect();
        
        $display("=====================================");
        $display("All SOC tests completed");
        $display("=====================================\n");
        
        #1000 $finish;
    end

endmodule
