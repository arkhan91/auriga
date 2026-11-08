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
typedef enum bit [2:0] {
    CORE_SCENARIO_UNSPECIFIED = 3'd0,
    CORE_SCENARIO_SMOKE = 3'd1,
    CORE_SCENARIO_MEMORY_STALL = 3'd2,
    CORE_SCENARIO_LOAD_USE = 3'd3,
    CORE_SCENARIO_SUBWORD_MEMORY = 3'd4,
    CORE_SCENARIO_M_EXTENSION = 3'd5,
    CORE_SCENARIO_DEBUG = 3'd6,
    CORE_SCENARIO_ACT = 3'd7
} core_scenario_e;

class core_program_item extends uvm_sequence_item;
    core_scenario_e scenario;
    bit [31:0] instructions [1024];
    int unsigned instruction_count;
    bit [31:0] initial_data [256];
    bit [31:0] expected_registers [32];
    bit expected_register_valid [32];
    bit [31:0] expected_memory [256];
    bit expected_memory_valid [256];
    int unsigned run_cycles;
    int unsigned max_cycles;
    int unsigned expected_loads;
    int unsigned expected_stores;
    bit stall_instruction_bus;
    bit stall_data_bus;
    bit require_instruction_stall;
    bit require_data_stall;
    bit write_debug_register;
    bit [4:0] debug_register;
    bit [31:0] debug_register_value;
    bit check_resume_pc;
    bit [31:0] resume_pc;
    bit act_mode;

    `uvm_object_utils(core_program_item)

    function new(string name = "core_program_item");
        super.new(name);
        scenario = CORE_SCENARIO_UNSPECIFIED;
        instruction_count = 0;
        run_cycles = 80;
        max_cycles = 20000;
        expected_loads = 0;
        expected_stores = 0;
        stall_instruction_bus = 1'b0;
        stall_data_bus = 1'b0;
        require_instruction_stall = 1'b0;
        require_data_stall = 1'b0;
        write_debug_register = 1'b0;
        debug_register = '0;
        debug_register_value = '0;
        check_resume_pc = 1'b0;
        resume_pc = '0;
        act_mode = 1'b0;

        for (int unsigned i = 0; i < 1024; i++)
            instructions[i] = 32'h00000013;
        for (int unsigned i = 0; i < 256; i++) begin
            initial_data[i] = '0;
            expected_memory[i] = '0;
            expected_memory_valid[i] = 1'b0;
        end
        for (int unsigned i = 0; i < 32; i++) begin
            expected_registers[i] = '0;
            expected_register_valid[i] = 1'b0;
        end
    endfunction
endclass
