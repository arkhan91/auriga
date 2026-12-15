// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Passively observes the DMA host port. Each request is published with its
// response when the response is accepted. The monitor also checks the
// handshake rules: A fields stable until accepted, one request outstanding,
// and d_ready high exactly while a response is awaited.
class dma_mem_monitor extends uvm_component;
    virtual dma_uvm_if vif;
    uvm_analysis_port #(dma_mem_item) ap;

    `uvm_component_utils(dma_mem_monitor)

    function new(string name, uvm_component parent);
        super.new(name, parent);
        ap = new("ap", this);
    endfunction

    function void build_phase(uvm_phase phase);
        super.build_phase(phase);
        if (!uvm_config_db#(virtual dma_uvm_if)::get(this, "", "vif", vif))
            `uvm_fatal("DMA_MEM_MON", "Virtual DMA interface was not configured")
    endfunction

    task run_phase(uvm_phase phase);
        dma_mem_item item;
        bit          outstanding = 1'b0;
        bit          a_stalled = 1'b0;
        tl_a_chan_t  stalled_a;
        int unsigned a_wait = 0;

        forever begin
            @(posedge vif.clk_i);
            if (!vif.arst_ni) begin
                outstanding = 1'b0;
                a_stalled = 1'b0;
                a_wait = 0;
                continue;
            end

            if (vif.dma_host.d_ready !== outstanding)
                `uvm_error("DMA_MEM_MON", $sformatf(
                    "d_ready is %0b while a response is %0s", vif.dma_host.d_ready,
                    outstanding ? "awaited" : "not awaited"))

            if (a_stalled && (!vif.dma_host.a_valid || vif.dma_host.a !== stalled_a))
                `uvm_error("DMA_MEM_MON", "A request changed before it was accepted")

            if (outstanding && vif.dma_host.a_valid)
                `uvm_error("DMA_MEM_MON", "A second request was issued while one is outstanding")

            if (outstanding && vif.dma_device.d_valid && vif.dma_host.d_ready) begin
                item.rsp_opcode = vif.dma_device.d.opcode;
                item.rsp_size = vif.dma_device.d.size;
                item.rsp_source = vif.dma_device.d.source;
                item.rsp_denied = vif.dma_device.d.denied;
                item.rsp_corrupt = vif.dma_device.d.corrupt;
                item.rsp_data = vif.dma_device.d.data;
                item.response_cycle = vif.cycle;
                item.latency_cycles = int'(vif.cycle - item.accept_cycle) - 1;
                outstanding = 1'b0;
                ap.write(item);
            end

            if (!outstanding && vif.dma_host.a_valid) begin
                if (vif.dma_device.a_ready) begin
                    item = dma_mem_item::type_id::create("observed");
                    item.opcode = vif.dma_host.a.opcode;
                    item.param = vif.dma_host.a.param;
                    item.size = vif.dma_host.a.size;
                    item.source = vif.dma_host.a.source;
                    item.address = vif.dma_host.a.address;
                    item.mask = vif.dma_host.a.mask;
                    item.data = vif.dma_host.a.data;
                    item.corrupt = vif.dma_host.a.corrupt;
                    item.accept_cycle = vif.cycle;
                    item.a_wait_cycles = a_wait;
                    outstanding = 1'b1;
                    a_stalled = 1'b0;
                    a_wait = 0;
                end else begin
                    a_stalled = 1'b1;
                    stalled_a = vif.dma_host.a;
                    a_wait++;
                end
            end else if (!vif.dma_host.a_valid) begin
                a_stalled = 1'b0;
            end
        end
    endtask
endclass
