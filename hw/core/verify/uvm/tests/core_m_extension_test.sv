// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2020 arkhan91
class core_m_extension_test extends core_base_test;
    `uvm_component_utils(core_m_extension_test)

    function new(string name, uvm_component parent);
        super.new(name, parent);
    endfunction

    task run_phase(uvm_phase phase);
        core_program_item program_item;
        phase.raise_objection(this);
        program_item = core_program_item::type_id::create("program_item");
        program_item.scenario = CORE_SCENARIO_M_EXTENSION;
        program_item.instruction_count = 5;
        program_item.instructions[0] = 32'h00700093;
        program_item.instructions[1] = 32'h00600113;
        program_item.instructions[2] = 32'h022081b3;
        program_item.instructions[3] = 32'h0220c233;
        program_item.instructions[4] = 32'h00000013;
        program_item.run_cycles = 120;
        program_item.expected_register_valid[3] = 1'b1;
        program_item.expected_registers[3] = 32'd42;
        program_item.expected_register_valid[4] = 1'b1;
        program_item.expected_registers[4] = 32'd1;   // DIV x4, x1, x2 = 7 / 6
        run_program(program_item);
        phase.drop_objection(this);
    endtask
endclass
