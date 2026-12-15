// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
class dma_reset_test extends dma_base_test;
    `uvm_component_utils(dma_reset_test)

    function new(string name, uvm_component parent);
        super.new(name, parent);
    endfunction

    // Reset values first, then the register map after a reset in each state.
    task body();
        dma_register_seq registers = dma_register_seq::type_id::create("registers");
        run_sequence(registers);
        env.reset_ctrl.apply(2);
        registers = dma_register_seq::type_id::create("registers_after_reset");
        run_sequence(registers);
    endtask

    function void check_scenario();
        expect_outcome(DMA_OUT_CONFIG_ERR, 2);
    endfunction
endclass
