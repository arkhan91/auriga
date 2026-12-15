// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// One register access on the DMA control port. The first group of fields is
// the request; the knobs shape its timing; the last group is filled in by the
// driver (response) and the monitor (cycle stamps) after the access.
class dma_ctrl_item extends uvm_sequence_item;
    rand dma_op_e        op;
    rand bit [7:0]       offset;
    rand bit [31:0]      data;
    rand bit [3:0]       mask;
    rand bit [1:0]       size;
    rand bit [3:0]       source;
    rand bit             corrupt;

    int unsigned         idle_cycles;     // cycles to wait before the request
    int unsigned         d_ready_delay;   // cycles the response is held off

    bit                  rsp_denied;
    bit                  rsp_corrupt;
    bit [2:0]            rsp_opcode;
    bit [1:0]            rsp_size;
    bit [3:0]            rsp_source;
    bit [31:0]           rsp_data;
    longint unsigned     accept_cycle;    // rising edge that accepted the request
    longint unsigned     response_cycle;  // rising edge that accepted the response
    bit                  irq_at_accept;   // irq_o seen on the accepting edge

    `uvm_object_utils(dma_ctrl_item)

    function new(string name = "dma_ctrl_item");
        super.new(name);
        op = DMA_OP_GET;
        mask = 4'hf;
        size = 2'd2;
    endfunction

    function void do_copy(uvm_object rhs);
        dma_ctrl_item other;
        super.do_copy(rhs);
        if (!$cast(other, rhs))
            `uvm_fatal("DMA_ITEM", "do_copy called with a different type")
        op = other.op;
        offset = other.offset;
        data = other.data;
        mask = other.mask;
        size = other.size;
        source = other.source;
        corrupt = other.corrupt;
        idle_cycles = other.idle_cycles;
        d_ready_delay = other.d_ready_delay;
        rsp_denied = other.rsp_denied;
        rsp_corrupt = other.rsp_corrupt;
        rsp_opcode = other.rsp_opcode;
        rsp_size = other.rsp_size;
        rsp_source = other.rsp_source;
        rsp_data = other.rsp_data;
        accept_cycle = other.accept_cycle;
        response_cycle = other.response_cycle;
        irq_at_accept = other.irq_at_accept;
    endfunction

    function string convert2string();
        return $sformatf("%s off=%02h data=%08h mask=%h size=%0d corrupt=%0b -> denied=%0b data=%08h @%0d",
                         op.name(), offset, data, mask, size, corrupt,
                         rsp_denied, rsp_data, accept_cycle);
    endfunction
endclass
