// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Module-level testbench for tlul_dma. The DUT's control port and DMA host
// port are driven and observed through dma_uvm_if; there is no fabric.
module dma_uvm_tb;
    import uvm_pkg::*;
    import dma_uvm_pkg::*;

    localparam logic [3:0] SOURCE_ID = 4'd2;

    dma_uvm_if dma_if();

    always #5ns dma_if.clk_i = ~dma_if.clk_i;

    tlul_dma #(.SOURCE_ID(SOURCE_ID)) dut (
        .clk_i(dma_if.clk_i),
        .arst_ni(dma_if.arst_ni),
        .control_host_i(dma_if.control_host),
        .control_device_o(dma_if.control_device),
        .dma_host_o(dma_if.dma_host),
        .dma_device_i(dma_if.dma_device),
        .irq_o(dma_if.irq)
    );

    initial begin
        if ($test$plusargs("WAVE")) begin
            $dumpfile("results/dma_uvm_tb.vcd");
            $dumpvars(0, dma_uvm_tb);
        end
        dma_if.control_host = '0;
        dma_if.control_host.d_ready = 1'b1;
        dma_if.dma_device = '0;
        uvm_config_db#(virtual dma_uvm_if)::set(null, "*", "vif", dma_if);
        uvm_config_db#(int unsigned)::set(null, "*", "source_id", int'(SOURCE_ID));
        run_test();
    end

    initial begin
        #200ms;
        $fatal(1, "DMA UVM testbench timed out");
    end
endmodule
