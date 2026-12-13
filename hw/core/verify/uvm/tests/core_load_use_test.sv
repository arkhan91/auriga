// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2020 arkhan91
class core_load_use_test extends core_base_test;
    `uvm_component_utils(core_load_use_test)

    function new(string name, uvm_component parent);
        super.new(name, parent);
    endfunction

    task run_phase(uvm_phase phase);
        core_program_item program_item;
        phase.raise_objection(this);
        program_item = core_program_item::type_id::create("program_item");
        program_item.scenario = CORE_SCENARIO_LOAD_USE;
        program_item.instruction_count = 4;
        program_item.instructions[0] = 32'h00002083;
        program_item.instructions[1] = 32'h00108113;
        program_item.instructions[2] = 32'h00202223;
        program_item.instructions[3] = 32'h00000013;
        program_item.initial_data[0] = 32'h1234;
        program_item.expected_register_valid[1] = 1'b1;
        program_item.expected_registers[1] = 32'h1234;
        program_item.expected_register_valid[2] = 1'b1;
        program_item.expected_registers[2] = 32'h1235;
        program_item.expected_memory_valid[1] = 1'b1;
        program_item.expected_memory[1] = 32'h1235;
        program_item.expected_loads = 1;
        program_item.expected_stores = 1;
        run_program(program_item);
        phase.drop_objection(this);
    endtask
endclass
