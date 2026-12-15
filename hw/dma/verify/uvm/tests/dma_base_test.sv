// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Common test flow: reset, run the scenario, flush the scoreboard, then check
// that the scenario produced the transfers it was meant to. Each test prints
// DMA_TEST_PASSED only when the run had no UVM error or fatal.
class dma_base_test extends uvm_test;
    dma_env env;

    `uvm_component_utils(dma_base_test)

    function new(string name, uvm_component parent);
        super.new(name, parent);
    endfunction

    function void build_phase(uvm_phase phase);
        super.build_phase(phase);
        env = dma_env::type_id::create("env", this);
    endfunction

    virtual task body();
    endtask

    virtual function void check_scenario();
    endfunction

    task run_phase(uvm_phase phase);
        int seed;
        phase.raise_objection(this);
        if (!$value$plusargs("verilator+seed+%d", seed))
            seed = 0;
        `uvm_info("DMA_TEST", $sformatf("Test %s, seed %0d", get_type_name(), seed), UVM_LOW)
        env.reset_ctrl.apply(3);
        body();
        env.scoreboard.flush();
        check_scenario();
        phase.drop_objection(this);
    endtask

    task run_sequence(dma_base_seq seq);
        seq.env = env;
        seq.start(env.ctrl_agent.sequencer);
    endtask

    function void expect_outcome(dma_outcome_e outcome, int unsigned minimum);
        if (env.scoreboard.outcome_count(outcome) < minimum)
            `uvm_error("DMA_TEST", $sformatf("Expected at least %0d %s transfers, saw %0d",
                minimum, outcome.name(), env.scoreboard.outcome_count(outcome)))
    endfunction

    function void report_phase(uvm_phase phase);
        uvm_report_server server;
        super.report_phase(phase);
        server = uvm_report_server::get_server();
        if (server.get_severity_count(UVM_ERROR) == 0 && server.get_severity_count(UVM_FATAL) == 0)
            `uvm_info("DMA_TEST", $sformatf("DMA_TEST_PASSED: %s", get_type_name()), UVM_NONE)
        else
            `uvm_info("DMA_TEST", $sformatf("DMA_TEST_FAILED: %s", get_type_name()), UVM_NONE)
    endfunction
endclass
