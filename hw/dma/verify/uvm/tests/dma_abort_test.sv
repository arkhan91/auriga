// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
class dma_abort_test extends dma_base_test;
    `uvm_component_utils(dma_abort_test)

    function new(string name, uvm_component parent);
        super.new(name, parent);
    endfunction

    task body();
        dma_abort_seq seq = dma_abort_seq::type_id::create("seq");
        run_sequence(seq);
    endtask

    function void check_scenario();
        expect_outcome(DMA_OUT_ABORTED, 10);
        expect_outcome(DMA_OUT_READ_ERR, 1);
        expect_outcome(DMA_OUT_DONE, 1);
    endfunction
endclass
