// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Timing and fault knobs of the memory responder. Tests set these; the
// scoreboard never reads them and judges only what the monitor observes.
typedef struct {
    bit [31:0]  address;
    bit         is_write;
    dma_fault_e kind;
    int         count;     // remaining matching accesses to fault
} dma_fault_rule_t;

class dma_mem_cfg extends uvm_object;
    int unsigned a_wait_min = 0;       // cycles a request waits for a_ready
    int unsigned a_wait_max = 0;
    bit          a_ready_idle = 1'b1;  // hold a_ready high while no request is pending
    int unsigned latency_min = 0;      // cycles between accept and response
    int unsigned latency_max = 0;
    dma_fault_rule_t rules[$];

    `uvm_object_utils(dma_mem_cfg)

    function new(string name = "dma_mem_cfg");
        super.new(name);
    endfunction

    function void set_timing(int unsigned a_min, int unsigned a_max,
                             int unsigned l_min, int unsigned l_max,
                             bit ready_idle = 1'b1);
        a_wait_min = a_min;
        a_wait_max = a_max;
        latency_min = l_min;
        latency_max = l_max;
        a_ready_idle = ready_idle;
    endfunction

    function void add_fault(bit [31:0] address, bit is_write, dma_fault_e kind,
                            int count = 1);
        dma_fault_rule_t rule;
        rule.address = address;
        rule.is_write = is_write;
        rule.kind = kind;
        rule.count = count;
        rules.push_back(rule);
    endfunction

    function void clear_faults();
        rules.delete();
    endfunction

    function int unsigned pick(int unsigned low, int unsigned high);
        return (high <= low) ? low : $urandom_range(high, low);
    endfunction

    // Consumes and returns the fault for this access, if a rule matches.
    function dma_fault_e take_fault(bit [31:0] address, bit is_write);
        foreach (rules[i])
            if (rules[i].count != 0 && rules[i].address == address &&
                rules[i].is_write == is_write) begin
                if (rules[i].count > 0)
                    rules[i].count--;
                return rules[i].kind;
            end
        return DMA_FAULT_NONE;
    endfunction
endclass
