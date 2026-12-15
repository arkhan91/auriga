// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Memory-side agent: a reactive responder and a passive monitor. Passive mode
// leaves the DMA host port to another model.
class dma_mem_agent extends uvm_agent;
    dma_mem_model     model;
    dma_mem_cfg       cfg;
    dma_mem_responder responder;
    dma_mem_monitor   monitor;

    `uvm_component_utils(dma_mem_agent)

    function new(string name, uvm_component parent);
        super.new(name, parent);
    endfunction

    function void build_phase(uvm_phase phase);
        super.build_phase(phase);
        monitor = dma_mem_monitor::type_id::create("monitor", this);
        if (get_is_active() == UVM_ACTIVE) begin
            responder = dma_mem_responder::type_id::create("responder", this);
            responder.model = model;
            responder.cfg = cfg;
        end
    endfunction
endclass
