// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Fixed-address modes (for a peripheral data register on either side) and the
// address-space limits that apply only to the side that advances.
class dma_fixed_seq extends dma_base_seq;
    `uvm_object_utils(dma_fixed_seq)

    function new(string name = "dma_fixed_seq");
        super.new(name);
    endfunction

    task body();
        bit [31:0] status;
        bit [31:0] src = DMA_MEM_BASE + 32'h0100;
        bit [31:0] dst = DMA_MEM_BASE + 32'h2000;
        bit [31:0] top_dst = 32'hFFFF_1000;

        // Fixed source: one word is written to consecutive destination words
        env.preload_range(dst, 8, 32'hAAAA_0000);
        run_transfer(src, dst, 32'd16, DMA_CTRL_SRC_FIXED | DMA_CTRL_IRQ, status);
        expect_equal("fixed-source STATUS", status, DMA_STATUS_DONE);
        for (int unsigned index = 0; index < 4; index++)
            expect_equal($sformatf("fixed-source word %0d", index),
                         env.memory.read32(dst + 4 * index), env.mirror.read32(src));
        expect_equal("word past a fixed-source copy", env.memory.read32(dst + 16), 32'hAAAA_0004);
        clear_status();

        // Fixed destination: the last source word remains
        env.preload_range(dst, 8, 32'hBBBB_0000);
        run_transfer(src, dst, 32'd16, DMA_CTRL_DST_FIXED, status);
        expect_equal("fixed-destination STATUS", status, DMA_STATUS_DONE);
        expect_equal("fixed-destination word", env.memory.read32(dst),
                     env.mirror.read32(src + 12));
        expect_equal("word past a fixed-destination copy", env.memory.read32(dst + 4), 32'hBBBB_0001);
        clear_status();

        // Both fixed: one word is copied repeatedly
        env.preload_range(dst, 4, 32'hCCCC_0000);
        run_transfer(src, dst, 32'd24, DMA_CTRL_SRC_FIXED | DMA_CTRL_DST_FIXED | DMA_CTRL_IRQ, status);
        expect_equal("both-fixed STATUS", status, DMA_STATUS_DONE);
        expect_equal("both-fixed word", env.memory.read32(dst), env.mirror.read32(src));
        expect_equal("word next to a both-fixed copy", env.memory.read32(dst + 4), 32'hCCCC_0001);
        read_reg(DMA_REG_REMAINING, status);
        expect_equal("REMAINING after a copy", status, 32'h0);
        clear_status();

        // A fixed side is checked for alignment but not for the end of the address space
        env.memory.base = 32'hFFFF_0000;
        env.memory.size = 32'h0001_0000;
        env.mirror.base = 32'hFFFF_0000;
        env.mirror.size = 32'h0001_0000;
        run_transfer(32'hFFFF_FFFC, top_dst, 32'd16, DMA_CTRL_SRC_FIXED, status);
        expect_equal("fixed source at the top of memory", status, DMA_STATUS_DONE);
        clear_status();
        run_transfer(32'hFFFF_FFF0, 32'hFFFF_FFFC, 32'd16, DMA_CTRL_DST_FIXED, status);
        expect_equal("fixed destination at the top of memory", status, DMA_STATUS_DONE);
        clear_status();

        // A range ending exactly at the top of the address space is valid
        run_transfer(32'hFFFF_FFFC, top_dst, 32'd4, 0, status);
        expect_equal("copy ending at 2^32", status, DMA_STATUS_DONE);
        clear_status();
        run_transfer(32'hFFFF_F000, 32'hFFFF_FFFC, 32'd4, 0, status);
        expect_equal("copy to the last word", status, DMA_STATUS_DONE);
        clear_status();

        // One word past it is a configuration error, unless that side is fixed
        run_transfer(32'hFFFF_FFFC, top_dst, 32'd8, 0, status);
        expect_equal("source wraps", status, 32'h104);
        clear_status();
        run_transfer(32'hFFFF_2000, 32'hFFFF_FFF8, 32'd12, 0, status);
        expect_equal("destination wraps", status, 32'h104);
        clear_status();
        run_transfer(32'hFFFF_2000, 32'hFFFF_FFF8, 32'd12, DMA_CTRL_DST_FIXED, status);
        expect_equal("fixed destination does not wrap", status, DMA_STATUS_DONE);
        clear_status();

        env.memory.base = DMA_MEM_BASE;
        env.memory.size = DMA_MEM_SIZE;
        env.mirror.base = DMA_MEM_BASE;
        env.mirror.size = DMA_MEM_SIZE;
    endtask
endclass
