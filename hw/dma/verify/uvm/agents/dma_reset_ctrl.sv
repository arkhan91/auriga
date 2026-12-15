// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Owns the reset pin. Tests apply reset between register accesses; the
// monitors detect it from the pin and the scoreboard flushes its state.
class dma_reset_ctrl extends uvm_component;
    virtual dma_uvm_if vif;

    `uvm_component_utils(dma_reset_ctrl)

    function new(string name, uvm_component parent);
        super.new(name, parent);
    endfunction

    function void build_phase(uvm_phase phase);
        super.build_phase(phase);
        if (!uvm_config_db#(virtual dma_uvm_if)::get(this, "", "vif", vif))
            `uvm_fatal("DMA_RST", "Virtual DMA interface was not configured")
    endfunction

    task apply(int unsigned cycles = 3);
        @(negedge vif.clk_i);
        vif.arst_ni = 1'b0;
        repeat (cycles) @(negedge vif.clk_i);
        vif.arst_ni = 1'b1;
        @(negedge vif.clk_i);
    endtask
endclass
