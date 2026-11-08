/*
MIT License

Copyright (c) 2020 arkhan91

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/
class core_memory_stall_test extends core_base_test;
    `uvm_component_utils(core_memory_stall_test)

    function new(string name, uvm_component parent);
        super.new(name, parent);
    endfunction

    task run_phase(uvm_phase phase);
        core_program_item program_item;
        phase.raise_objection(this);
        program_item = core_program_item::type_id::create("program_item");
        program_item.scenario = CORE_SCENARIO_MEMORY_STALL;
        program_item.instruction_count = 3;
        program_item.instructions[0] = 32'h05500093;
        program_item.instructions[1] = 32'h00102023;
        program_item.instructions[2] = 32'h00900113;
        program_item.stall_instruction_bus = 1'b1;
        program_item.stall_data_bus = 1'b1;
        program_item.require_instruction_stall = 1'b1;
        program_item.require_data_stall = 1'b1;
        program_item.expected_register_valid[1] = 1'b1;
        program_item.expected_registers[1] = 32'h55;
        program_item.expected_register_valid[2] = 1'b1;
        program_item.expected_registers[2] = 32'd9;
        program_item.expected_memory_valid[0] = 1'b1;
        program_item.expected_memory[0] = 32'h55;
        program_item.expected_stores = 1;
        run_program(program_item);
        phase.drop_objection(this);
    endtask
endclass
