// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2020 arkhan91
class core_base_test extends uvm_test;
    core_env env;

    `uvm_component_utils(core_base_test)

    function new(string name, uvm_component parent);
        super.new(name, parent);
    endfunction

    function void build_phase(uvm_phase phase);
        super.build_phase(phase);
        env = core_env::type_id::create("env", this);
    endfunction

    task automatic run_program(core_program_item program_item);
        core_program_sequence program_sequence;
        program_sequence = core_program_sequence::type_id::create("program_sequence");
        program_sequence.program_item = program_item;
        program_sequence.start(env.agent.sequencer);
        env.scoreboard.check_program(program_item, env.agent.monitor);
        env.coverage.sample_program(program_item, env.agent.monitor,
                                    env.scoreboard.loads, env.scoreboard.stores);
    endtask
endclass
