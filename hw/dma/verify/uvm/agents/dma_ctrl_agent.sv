// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Control-port agent. Active mode drives register accesses; passive mode only
// monitors, for reuse when another master owns the port.
class dma_ctrl_agent extends uvm_agent;
    uvm_sequencer #(dma_ctrl_item) sequencer;
    dma_ctrl_driver                driver;
    dma_ctrl_monitor               monitor;

    `uvm_component_utils(dma_ctrl_agent)

    function new(string name, uvm_component parent);
        super.new(name, parent);
    endfunction

    function void build_phase(uvm_phase phase);
        super.build_phase(phase);
        monitor = dma_ctrl_monitor::type_id::create("monitor", this);
        if (get_is_active() == UVM_ACTIVE) begin
            sequencer = uvm_sequencer#(dma_ctrl_item)::type_id::create("sequencer", this);
            driver = dma_ctrl_driver::type_id::create("driver", this);
        end
    endfunction

    function void connect_phase(uvm_phase phase);
        super.connect_phase(phase);
        if (get_is_active() == UVM_ACTIVE)
            driver.seq_item_port.connect(sequencer.seq_item_export);
    endfunction
endclass
