// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
class dma_env extends uvm_env;
    dma_ctrl_agent  ctrl_agent;
    dma_mem_agent   mem_agent;
    dma_reset_ctrl  reset_ctrl;
    dma_scoreboard  scoreboard;
    dma_coverage    coverage;
    dma_mem_model   memory;     // contents served by the responder
    dma_mem_model   mirror;     // contents the scoreboard expects
    dma_mem_cfg     mem_cfg;

    `uvm_component_utils(dma_env)

    function new(string name, uvm_component parent);
        super.new(name, parent);
    endfunction

    function void build_phase(uvm_phase phase);
        super.build_phase(phase);
        memory = dma_mem_model::type_id::create("memory");
        mirror = dma_mem_model::type_id::create("mirror");
        mem_cfg = dma_mem_cfg::type_id::create("mem_cfg");

        ctrl_agent = dma_ctrl_agent::type_id::create("ctrl_agent", this);
        mem_agent = dma_mem_agent::type_id::create("mem_agent", this);
        mem_agent.model = memory;
        mem_agent.cfg = mem_cfg;
        reset_ctrl = dma_reset_ctrl::type_id::create("reset_ctrl", this);
        scoreboard = dma_scoreboard::type_id::create("scoreboard", this);
        scoreboard.mirror = mirror;
        scoreboard.memory = memory;
        coverage = dma_coverage::type_id::create("coverage", this);
    endfunction

    function void connect_phase(uvm_phase phase);
        super.connect_phase(phase);
        ctrl_agent.monitor.ap.connect(scoreboard.ctrl_export);
        ctrl_agent.monitor.ap.connect(coverage.ctrl_export);
        ctrl_agent.monitor.reset_ap.connect(scoreboard.reset_export);
        mem_agent.monitor.ap.connect(scoreboard.mem_export);
        mem_agent.monitor.ap.connect(coverage.mem_export);
        scoreboard.transfer_ap.connect(coverage.xfer_export);
    endfunction

    // Backdoor word write that keeps the responder's memory and the
    // scoreboard's expectation equal. Call it only while the DMA is idle.
    function void preload(bit [31:0] address, bit [31:0] data);
        scoreboard.flush();
        memory.write32(address, data);
        mirror.write32(address, data);
    endfunction

    function void preload_range(bit [31:0] address, int unsigned words,
                                bit [31:0] seed);
        for (int unsigned index = 0; index < words; index++)
            preload(address + 4 * index, seed + index);
    endfunction

    // Overwrites a range in both memories with a marker value.
    function void fill_range(bit [31:0] address, int unsigned words, bit [31:0] value);
        for (int unsigned index = 0; index < words; index++)
            preload(address + 4 * index, value);
    endfunction
endclass
