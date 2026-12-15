// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Turns dma_ctrl_item requests into TileLink-UL handshakes on the control
// port. Requests are driven on the falling edge; the response is captured on
// the rising edge that accepts it. Reset is applied only between items.
class dma_ctrl_driver extends uvm_driver #(dma_ctrl_item);
    virtual dma_uvm_if vif;

    `uvm_component_utils(dma_ctrl_driver)

    function new(string name, uvm_component parent);
        super.new(name, parent);
    endfunction

    function void build_phase(uvm_phase phase);
        super.build_phase(phase);
        if (!uvm_config_db#(virtual dma_uvm_if)::get(this, "", "vif", vif))
            `uvm_fatal("DMA_CTRL_DRV", "Virtual DMA interface was not configured")
    endfunction

    task run_phase(uvm_phase phase);
        vif.control_host = '0;
        vif.control_host.d_ready = 1'b1;
        forever begin
            seq_item_port.get_next_item(req);
            drive_item(req);
            seq_item_port.item_done();
        end
    endtask

    task automatic drive_item(dma_ctrl_item item);
        while (vif.arst_ni !== 1'b1)
            @(negedge vif.clk_i);
        repeat (item.idle_cycles) @(negedge vif.clk_i);

        @(negedge vif.clk_i);
        vif.control_host.a_valid = 1'b1;
        vif.control_host.a.opcode = tl_opcode(item.op);
        vif.control_host.a.param = '0;
        vif.control_host.a.size = item.size;
        vif.control_host.a.source = item.source;
        vif.control_host.a.address = {24'b0, item.offset};
        vif.control_host.a.mask = item.mask;
        vif.control_host.a.data = item.data;
        vif.control_host.a.corrupt = item.corrupt;
        vif.control_host.d_ready = (item.d_ready_delay == 0);

        do @(posedge vif.clk_i); while (!vif.control_device.a_ready);
        @(negedge vif.clk_i);
        vif.control_host.a_valid = 1'b0;

        do @(posedge vif.clk_i); while (!vif.control_device.d_valid);
        if (item.d_ready_delay != 0) begin
            repeat (item.d_ready_delay) @(negedge vif.clk_i);
            vif.control_host.d_ready = 1'b1;
            @(posedge vif.clk_i);
        end
        item.rsp_denied = vif.control_device.d.denied;
        item.rsp_corrupt = vif.control_device.d.corrupt;
        item.rsp_opcode = vif.control_device.d.opcode;
        item.rsp_size = vif.control_device.d.size;
        item.rsp_source = vif.control_device.d.source;
        item.rsp_data = vif.control_device.d.data;

        if (item.d_ready_delay != 0) begin
            @(negedge vif.clk_i);
            vif.control_host.d_ready = 1'b1;
        end
    endtask
endclass
