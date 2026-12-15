// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Summary of one transfer as the scoreboard saw it, published when the
// transfer ends so coverage can sample whole-transfer behavior.
class dma_transfer_item extends uvm_object;
    bit [31:0]      src;
    bit [31:0]      dst;
    bit [31:0]      length;
    bit             src_fixed;
    bit             dst_fixed;
    bit             irq_enable;
    dma_outcome_e   outcome;
    int unsigned    words_done;
    bit             abort_requested;
    int unsigned    abort_remaining;   // words left when the abort was accepted

    `uvm_object_utils(dma_transfer_item)

    function new(string name = "dma_transfer_item");
        super.new(name);
    endfunction

    function void do_copy(uvm_object rhs);
        dma_transfer_item other;
        super.do_copy(rhs);
        if (!$cast(other, rhs))
            `uvm_fatal("DMA_ITEM", "do_copy called with a different type")
        src = other.src;
        dst = other.dst;
        length = other.length;
        src_fixed = other.src_fixed;
        dst_fixed = other.dst_fixed;
        irq_enable = other.irq_enable;
        outcome = other.outcome;
        words_done = other.words_done;
        abort_requested = other.abort_requested;
        abort_remaining = other.abort_remaining;
    endfunction

    function string convert2string();
        return $sformatf("%s src=%08h dst=%08h len=%0d fixed=%0b%0b words=%0d",
                         outcome.name(), src, dst, length, src_fixed, dst_fixed,
                         words_done);
    endfunction
endclass
