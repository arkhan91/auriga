// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
class dma_register_test extends dma_base_test;
    `uvm_component_utils(dma_register_test)

    function new(string name, uvm_component parent);
        super.new(name, parent);
    endfunction

    task body();
        dma_register_seq seq = dma_register_seq::type_id::create("seq");
        run_sequence(seq);
    endtask

    function void check_scenario();
        expect_outcome(DMA_OUT_CONFIG_ERR, 1);
        if (env.scoreboard.ctrl_denied == 0)
            `uvm_error("DMA_TEST", "No access was denied")
    endfunction
endclass
