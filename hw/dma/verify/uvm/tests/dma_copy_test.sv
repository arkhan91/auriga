// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
class dma_copy_test extends dma_base_test;
    `uvm_component_utils(dma_copy_test)

    function new(string name, uvm_component parent);
        super.new(name, parent);
    endfunction

    task body();
        dma_copy_seq seq = dma_copy_seq::type_id::create("seq");
        run_sequence(seq);
    endtask

    function void check_scenario();
        expect_outcome(DMA_OUT_DONE, 17);
    endfunction
endclass
