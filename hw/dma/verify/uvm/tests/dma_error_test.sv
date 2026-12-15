// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
class dma_error_test extends dma_base_test;
    `uvm_component_utils(dma_error_test)

    function new(string name, uvm_component parent);
        super.new(name, parent);
    endfunction

    task body();
        dma_error_seq seq = dma_error_seq::type_id::create("seq");
        run_sequence(seq);
    endtask

    function void check_scenario();
        expect_outcome(DMA_OUT_CONFIG_ERR, 11);
        expect_outcome(DMA_OUT_READ_ERR, 11);
        expect_outcome(DMA_OUT_WRITE_ERR, 7);
        expect_outcome(DMA_OUT_PROTO_ERR, 18);
        expect_outcome(DMA_OUT_DONE, 20);
    endfunction
endclass
