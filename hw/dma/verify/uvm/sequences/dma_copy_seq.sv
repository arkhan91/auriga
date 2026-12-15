// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Word copies: sizes, interrupt on and off, back-to-back transfers,
// overlapping ranges, and every memory timing profile.
class dma_copy_seq extends dma_base_seq;
    `uvm_object_utils(dma_copy_seq)

    function new(string name = "dma_copy_seq");
        super.new(name);
    endfunction

    task body();
        bit [31:0] status;
        bit [31:0] src = DMA_MEM_BASE + 32'h0000;
        bit [31:0] dst = DMA_MEM_BASE + 32'h4000;
        int unsigned words[] = '{1, 2, 3, 8, 16, 64, 256};

        // Sizes, with the interrupt alternately on and off
        foreach (words[index]) begin
            run_transfer(src + 4 * index, dst + 4 * index, words[index] * 4,
                         (index % 2) ? DMA_CTRL_IRQ : 0, status);
            expect_equal("STATUS after a copy", status, DMA_STATUS_DONE);
            expect_copied(src + 4 * index, dst + 4 * index, words[index]);
            clear_status();
        end

        // A new transfer clears DONE without a software clear
        run_transfer(src, dst, 32'd32, DMA_CTRL_IRQ, status);
        expect_equal("first back-to-back STATUS", status, DMA_STATUS_DONE);
        set_regs(src + 32'h100, dst + 32'h100, 32'd16);
        go(DMA_CTRL_IRQ);
        wait_idle(status);
        expect_equal("second back-to-back STATUS", status, DMA_STATUS_DONE);
        expect_copied(src + 32'h100, dst + 32'h100, 4);
        clear_status();

        // Overlapping ranges copy word by word in ascending order
        env.preload_range(src + 32'h800, 8, 32'hABC0_0000);
        run_transfer(src + 32'h800, src + 32'h804, 32'd28, 0, status);
        expect_equal("forward overlap STATUS", status, DMA_STATUS_DONE);
        for (int unsigned index = 0; index < 8; index++)
            expect_equal($sformatf("forward overlap word %0d", index),
                         env.memory.read32(src + 32'h800 + 4 * index), 32'hABC0_0000);
        clear_status();
        env.preload_range(src + 32'h900, 8, 32'hABC0_0000);
        run_transfer(src + 32'h904, src + 32'h900, 32'd28, 0, status);
        expect_equal("backward overlap STATUS", status, DMA_STATUS_DONE);
        for (int unsigned index = 0; index < 7; index++)
            expect_equal($sformatf("backward overlap word %0d", index),
                         env.memory.read32(src + 32'h900 + 4 * index),
                         32'hABC0_0001 + index);
        clear_status();

        // The same copy under every memory timing profile
        for (int profile = 0; profile < 5; profile++) begin
            case (profile)
                0: env.mem_cfg.set_timing(0, 0, 0, 0, 1'b1);
                1: env.mem_cfg.set_timing(0, 0, 0, 0, 1'b0);
                2: env.mem_cfg.set_timing(1, 3, 1, 3, 1'b0);
                3: env.mem_cfg.set_timing(4, 8, 5, 9, 1'b0);
                default: env.mem_cfg.set_timing(0, 6, 0, 12, 1'b1);
            endcase
            env.fill_range(dst + 32'h1000, 8, 32'h0BAD_0BAD);
            run_transfer(src + 32'h400, dst + 32'h1000, 32'd32, DMA_CTRL_IRQ, status);
            expect_equal("STATUS under memory timing", status, DMA_STATUS_DONE);
            expect_copied(src + 32'h400, dst + 32'h1000, 8);
            clear_status();
        end
        env.mem_cfg.set_timing(0, 0, 0, 0, 1'b1);

        // Slow polling and a held-off response do not disturb a running transfer
        set_regs(src, dst + 32'h2000, 32'd64);
        go(0);
        wait_idle(status, 4000, 7);
        expect_equal("STATUS after sparse polling", status, DMA_STATUS_DONE);
        clear_status();
    endtask
endclass
