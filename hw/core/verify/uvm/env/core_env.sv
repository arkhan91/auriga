// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2020 arkhan91
class core_env extends uvm_env;
    core_agent agent;
    core_scoreboard scoreboard;
    core_coverage coverage;

    `uvm_component_utils(core_env)

    function new(string name, uvm_component parent);
        super.new(name, parent);
    endfunction

    function void build_phase(uvm_phase phase);
        super.build_phase(phase);
        agent = core_agent::type_id::create("agent", this);
        scoreboard = core_scoreboard::type_id::create("scoreboard", this);
        coverage = core_coverage::type_id::create("coverage", this);
    endfunction

    function void connect_phase(uvm_phase phase);
        super.connect_phase(phase);
        agent.monitor.analysis_port.connect(scoreboard.bus_export);
        agent.monitor.analysis_port.connect(coverage.analysis_export);
    endfunction
endclass
