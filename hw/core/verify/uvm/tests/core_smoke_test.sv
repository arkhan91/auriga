// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2020 arkhan91
class core_smoke_test extends core_base_test;
    `uvm_component_utils(core_smoke_test)

    function new(string name, uvm_component parent);
        super.new(name, parent);
    endfunction

    task run_phase(uvm_phase phase);
        core_program_item program_item;
        phase.raise_objection(this);
        program_item = core_program_item::type_id::create("program_item");
        program_item.scenario = CORE_SCENARIO_SMOKE;
        program_item.instruction_count = 9;
        program_item.instructions[0] = 32'h00500093;
        program_item.instructions[1] = 32'h00700113;
        program_item.instructions[2] = 32'h002081b3;
        program_item.instructions[3] = 32'h00302023;
        program_item.instructions[4] = 32'h00002203;
        program_item.instructions[5] = 32'h00320463;
        program_item.instructions[6] = 32'h06300293;
        program_item.instructions[7] = 32'h02a00313;
        program_item.instructions[8] = 32'h00000013;
        program_item.expected_register_valid[3] = 1'b1;
        program_item.expected_registers[3] = 32'd12;
        program_item.expected_register_valid[4] = 1'b1;
        program_item.expected_registers[4] = 32'd12;
        program_item.expected_register_valid[5] = 1'b1;
        program_item.expected_registers[5] = '0;
        program_item.expected_register_valid[6] = 1'b1;
        program_item.expected_registers[6] = 32'd42;
        program_item.expected_memory_valid[0] = 1'b1;
        program_item.expected_memory[0] = 32'd12;
        program_item.expected_stores = 1;
        program_item.expected_loads = 1;
        run_program(program_item);
        phase.drop_objection(this);
    endtask
endclass
