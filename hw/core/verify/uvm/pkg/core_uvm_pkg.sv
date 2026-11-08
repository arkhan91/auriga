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
package core_uvm_pkg;
    import uvm_pkg::*;
    `include "uvm_macros.svh"

    `include "sequences/core_program_item.sv"
    `include "agents/core_bus_item.sv"
    `include "sequences/core_program_sequence.sv"
    `include "agents/core_driver.sv"
    `include "agents/core_monitor.sv"
    `include "scoreboards/core_scoreboard.sv"
    `include "coverage/core_coverage.sv"
    `include "agents/core_agent.sv"
    `include "env/core_env.sv"
    `include "tests/core_base_test.sv"
    `include "tests/core_smoke_test.sv"
    `include "tests/core_memory_stall_test.sv"
    `include "tests/core_load_use_test.sv"
    `include "tests/core_m_extension_test.sv"
    `include "tests/core_debug_test.sv"
    `include "tests/core_subword_memory_test.sv"
    `include "tests/core_act_test.sv"
endpackage
