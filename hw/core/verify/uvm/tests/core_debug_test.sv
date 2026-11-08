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
class core_debug_test extends core_base_test;
    `uvm_component_utils(core_debug_test)

    function new(string name, uvm_component parent);
        super.new(name, parent);
    endfunction

    task run_phase(uvm_phase phase);
        core_program_item program_item;
        phase.raise_objection(this);
        program_item = core_program_item::type_id::create("program_item");
        program_item.scenario = CORE_SCENARIO_DEBUG;
        program_item.instruction_count = 1;
        program_item.instructions[0] = 32'h00100093;
        program_item.expected_register_valid[1] = 1'b1;
        program_item.expected_registers[1] = 32'd1;
        program_item.write_debug_register = 1'b1;
        program_item.debug_register = 31;
        program_item.debug_register_value = 32'hc0de1234;
        program_item.expected_register_valid[31] = 1'b1;
        program_item.expected_registers[31] = 32'hc0de1234;
        program_item.check_resume_pc = 1'b1;
        program_item.resume_pc = 32'h00000100;
        run_program(program_item);
        phase.drop_objection(this);
    endtask
endclass
