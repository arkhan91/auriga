// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2020 arkhan91
class core_act_test extends core_base_test;
    `uvm_component_utils(core_act_test)

    function new(string name, uvm_component parent);
        super.new(name, parent);
    endfunction

    task run_phase(uvm_phase phase);
        core_program_item program_item;
        phase.raise_objection(this);
        program_item = core_program_item::type_id::create("program_item");
        program_item.scenario = CORE_SCENARIO_ACT;
        program_item.act_mode = 1'b1;
        program_item.max_cycles = 1000000;
        run_program(program_item);
        phase.drop_objection(this);
    endtask
endclass
