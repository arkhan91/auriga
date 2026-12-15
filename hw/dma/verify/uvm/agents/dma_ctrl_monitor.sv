// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Passively observes the control port. Each completed access is published with
// the cycle that accepted it and the irq level on that cycle. Reset assertion
// is published separately. The D channel must hold its response until accepted.
class dma_ctrl_monitor extends uvm_component;
    virtual dma_uvm_if vif;
    uvm_analysis_port #(dma_ctrl_item)    ap;
    uvm_analysis_port #(longint unsigned) reset_ap;

    `uvm_component_utils(dma_ctrl_monitor)

    function new(string name, uvm_component parent);
        super.new(name, parent);
        ap = new("ap", this);
        reset_ap = new("reset_ap", this);
    endfunction

    function void build_phase(uvm_phase phase);
        super.build_phase(phase);
        if (!uvm_config_db#(virtual dma_uvm_if)::get(this, "", "vif", vif))
            `uvm_fatal("DMA_CTRL_MON", "Virtual DMA interface was not configured")
    endfunction

    task run_phase(uvm_phase phase);
        dma_ctrl_item inflight[$];
        dma_ctrl_item item;
        tl_d_chan_t   held_d;
        bit           d_held = 1'b0;
        bit           in_reset = 1'b0;

        forever begin
            @(posedge vif.clk_i);
            if (!vif.arst_ni) begin
                if (!in_reset)
                    reset_ap.write(vif.cycle);
                in_reset = 1'b1;
                inflight.delete();
                d_held = 1'b0;
                continue;
            end
            in_reset = 1'b0;

            if (d_held && (!vif.control_device.d_valid ||
                           vif.control_device.d != held_d))
                `uvm_error("DMA_CTRL_MON", "D response changed before it was accepted")
            d_held = vif.control_device.d_valid && !vif.control_host.d_ready;
            held_d = vif.control_device.d;

            if (vif.control_device.d_valid && vif.control_host.d_ready) begin
                if (inflight.size() == 0) begin
                    `uvm_error("DMA_CTRL_MON", "Response without a request")
                end else begin
                    item = inflight.pop_front();
                    item.rsp_denied = vif.control_device.d.denied;
                    item.rsp_corrupt = vif.control_device.d.corrupt;
                    item.rsp_opcode = vif.control_device.d.opcode;
                    item.rsp_size = vif.control_device.d.size;
                    item.rsp_source = vif.control_device.d.source;
                    item.rsp_data = vif.control_device.d.data;
                    item.response_cycle = vif.cycle;
                    ap.write(item);
                end
            end

            if (vif.control_host.a_valid && vif.control_device.a_ready) begin
                item = dma_ctrl_item::type_id::create("observed");
                item.op = tl_op_from_opcode(vif.control_host.a.opcode);
                item.offset = vif.control_host.a.address[7:0];
                item.data = vif.control_host.a.data;
                item.mask = vif.control_host.a.mask;
                item.size = vif.control_host.a.size;
                item.source = vif.control_host.a.source;
                item.corrupt = vif.control_host.a.corrupt;
                item.accept_cycle = vif.cycle;
                item.irq_at_accept = vif.irq;
                inflight.push_back(item);
            end
        end
    endtask
endclass
