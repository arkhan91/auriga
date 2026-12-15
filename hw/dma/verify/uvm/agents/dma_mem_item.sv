// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// One memory request issued by the DMA together with the response it received.
// Published by the memory monitor when the response is accepted.
class dma_mem_item extends uvm_object;
    bit [2:0]        opcode;
    bit [1:0]        param;
    bit [1:0]        size;
    bit [3:0]        source;
    bit [31:0]       address;
    bit [3:0]        mask;
    bit [31:0]       data;
    bit              corrupt;

    bit [2:0]        rsp_opcode;
    bit [1:0]        rsp_size;
    bit [3:0]        rsp_source;
    bit              rsp_denied;
    bit              rsp_corrupt;
    bit [31:0]       rsp_data;

    longint unsigned accept_cycle;     // rising edge that accepted the request
    longint unsigned response_cycle;   // rising edge that accepted the response
    int unsigned     a_wait_cycles;    // cycles a_valid waited for a_ready
    int unsigned     latency_cycles;   // cycles between accept and response

    `uvm_object_utils(dma_mem_item)

    function new(string name = "dma_mem_item");
        super.new(name);
    endfunction

    function bit is_write();
        return opcode != tlul_pkg::TL_A_GET;
    endfunction

    function void do_copy(uvm_object rhs);
        dma_mem_item other;
        super.do_copy(rhs);
        if (!$cast(other, rhs))
            `uvm_fatal("DMA_ITEM", "do_copy called with a different type")
        opcode = other.opcode;
        param = other.param;
        size = other.size;
        source = other.source;
        address = other.address;
        mask = other.mask;
        data = other.data;
        corrupt = other.corrupt;
        rsp_opcode = other.rsp_opcode;
        rsp_size = other.rsp_size;
        rsp_source = other.rsp_source;
        rsp_denied = other.rsp_denied;
        rsp_corrupt = other.rsp_corrupt;
        rsp_data = other.rsp_data;
        accept_cycle = other.accept_cycle;
        response_cycle = other.response_cycle;
        a_wait_cycles = other.a_wait_cycles;
        latency_cycles = other.latency_cycles;
    endfunction

    function string convert2string();
        return $sformatf("%s addr=%08h data=%08h denied=%0b corrupt=%0b rsp_data=%08h @%0d..%0d",
                         is_write() ? "PUT" : "GET", address, data, rsp_denied,
                         rsp_corrupt, rsp_data, accept_cycle, response_cycle);
    endfunction
endclass
