// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2020 arkhan91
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
