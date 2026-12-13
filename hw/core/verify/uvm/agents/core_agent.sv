// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2020 arkhan91
class core_agent extends uvm_component;
    uvm_sequencer #(core_program_item) sequencer;
    core_driver driver;
    core_monitor monitor;

    `uvm_component_utils(core_agent)

    function new(string name, uvm_component parent);
        super.new(name, parent);
    endfunction

    function void build_phase(uvm_phase phase);
        super.build_phase(phase);
        sequencer = uvm_sequencer#(core_program_item)::type_id::create("sequencer", this);
        driver = core_driver::type_id::create("driver", this);
        monitor = core_monitor::type_id::create("monitor", this);
    endfunction

    function void connect_phase(uvm_phase phase);
        super.connect_phase(phase);
        driver.seq_item_port.connect(sequencer.seq_item_export);
    endfunction
endclass
