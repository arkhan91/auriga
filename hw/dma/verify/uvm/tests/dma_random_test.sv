// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// +DMA_ITERATIONS=<n> sets the number of random transfers (default 60) and
// +verilator+seed+<n> the random seed.
class dma_random_test extends dma_base_test;
    `uvm_component_utils(dma_random_test)

    function new(string name, uvm_component parent);
        super.new(name, parent);
    endfunction

    task body();
        dma_random_seq seq = dma_random_seq::type_id::create("seq");
        int iterations;
        if ($value$plusargs("DMA_ITERATIONS=%d", iterations))
            seq.iterations = iterations;
        `uvm_info("DMA_TEST", $sformatf("%0d random iterations", seq.iterations), UVM_LOW)
        run_sequence(seq);
    endtask

    function void check_scenario();
        expect_outcome(DMA_OUT_DONE, 1);
    endfunction
endclass
