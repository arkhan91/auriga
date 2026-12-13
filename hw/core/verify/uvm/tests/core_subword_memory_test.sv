// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2020 arkhan91
class core_subword_memory_test extends core_base_test;
    `uvm_component_utils(core_subword_memory_test)

    function new(string name, uvm_component parent);
        super.new(name, parent);
    endfunction

    task run_phase(uvm_phase phase);
        core_program_item program_item;
        phase.raise_objection(this);
        program_item = core_program_item::type_id::create("program_item");
        program_item.scenario = CORE_SCENARIO_SUBWORD_MEMORY;
        program_item.instruction_count = 8;
        program_item.instructions[0] = 32'hf8000093;
        program_item.instructions[1] = 32'h00100023;
        program_item.instructions[2] = 32'h001000a3;
        program_item.instructions[3] = 32'h00101123;
        program_item.instructions[4] = 32'h00300103;
        program_item.instructions[5] = 32'h00304183;
        program_item.instructions[6] = 32'h00201203;
        program_item.instructions[7] = 32'h00205283;
        program_item.expected_register_valid[1] = 1'b1;
        program_item.expected_registers[1] = 32'hffffff80;
        program_item.expected_register_valid[2] = 1'b1;
        program_item.expected_registers[2] = 32'hffffffff; // LB of byte 3, which holds 0xff
        program_item.expected_register_valid[3] = 1'b1;
        program_item.expected_registers[3] = 32'h000000ff;
        program_item.expected_register_valid[4] = 1'b1;
        program_item.expected_registers[4] = 32'hffffff80;
        program_item.expected_register_valid[5] = 1'b1;
        program_item.expected_registers[5] = 32'h0000ff80;
        program_item.expected_memory_valid[0] = 1'b1;
        program_item.expected_memory[0] = 32'hff808080;
        program_item.expected_loads = 4;
        program_item.expected_stores = 3;
        run_program(program_item);
        phase.drop_objection(this);
    endtask
endclass
