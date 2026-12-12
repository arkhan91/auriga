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
