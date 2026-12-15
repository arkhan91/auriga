// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Constrained-random mix of transfers, memory timing, injected response
// faults, aborts, and register traffic while the DMA is busy. Everything is
// checked by the scoreboard; the seed is the simulator's +verilator+seed.
class dma_random_seq extends dma_base_seq;
    int unsigned iterations = 60;

    `uvm_object_utils(dma_random_seq)

    function new(string name = "dma_random_seq");
        super.new(name);
    endfunction

    function bit [31:0] random_window_address(int unsigned span_words);
        return DMA_MEM_BASE + 4 * $urandom_range(0, 32'h3000 / 4 - span_words);
    endfunction

    task random_timing();
        int unsigned a_low = $urandom_range(0, 3);
        int unsigned l_low = $urandom_range(0, 3);
        case ($urandom_range(0, 3))
            0: env.mem_cfg.set_timing(0, 0, 0, 0, 1'b1);
            1: env.mem_cfg.set_timing(a_low, a_low + 3, l_low, l_low + 4, $urandom_range(0, 1));
            2: env.mem_cfg.set_timing(0, 0, l_low, l_low + 6, 1'b0);
            default: env.mem_cfg.set_timing(a_low, a_low + 6, 0, 0, 1'b1);
        endcase
    endtask

    // Register traffic that must be rejected or ignored while busy.
    task busy_noise();
        bit [31:0] value;
        case ($urandom_range(0, 7))
            0: read_reg(DMA_REG_REMAINING, value);
            1: read_status(value);
            2: begin
                write_reg(DMA_REG_SRC + 4 * $urandom_range(0, 2), $urandom());
            end
            3: write_lanes(DMA_REG_CTRL, $urandom() & ~(DMA_CTRL_ABORT | DMA_CTRL_START),
                           4'h1 << $urandom_range(0, 3));
            4: write_reg(DMA_REG_STATUS, 32'h0000_0F00 | ($urandom() & DMA_STATUS_CLEAR) & ~32'h2);
            5: access(DMA_OP_GET, 8'h18 + 4 * $urandom_range(0, 8));
            6: access(DMA_OP_PUT_FULL, DMA_REG_REMAINING, $urandom());
            default: read_reg(8'h00 + 4 * $urandom_range(0, 5), value);
        endcase
    endtask

    task body();
        bit [31:0] status;
        bit [31:0] src;
        bit [31:0] dst;
        bit [31:0] length;
        bit [31:0] flags;
        int unsigned words;
        int unsigned fault_word;
        int unsigned noise;

        for (int unsigned iteration = 0; iteration < iterations; iteration++) begin
            random_timing();
            env.mem_cfg.clear_faults();

            words = $urandom_range(1, 24);
            length = 4 * words;
            src = random_window_address(words);
            dst = random_window_address(words);
            flags = 0;
            if ($urandom_range(0, 2) == 0) flags |= DMA_CTRL_IRQ;
            if ($urandom_range(0, 4) == 0) flags |= DMA_CTRL_SRC_FIXED;
            if ($urandom_range(0, 4) == 0) flags |= DMA_CTRL_DST_FIXED;

            // Occasionally an illegal configuration or an unmapped address
            case ($urandom_range(0, 19))
                0: length = 0;
                1: length = 4 * words + $urandom_range(1, 3);
                2: src = src + $urandom_range(1, 3);
                3: dst = dst + $urandom_range(1, 3);
                4: src = DMA_UNMAPPED;
                5: dst = DMA_UNMAPPED;
                default: ;
            endcase

            // Occasionally a faulty response on a random word
            if ($urandom_range(0, 3) == 0) begin
                fault_word = $urandom_range(0, words - 1);
                env.mem_cfg.add_fault(
                    ($urandom_range(0, 1) ? dst : src) + ((flags & DMA_CTRL_SRC_FIXED) ? 0 : 4 * fault_word),
                    $urandom_range(0, 1), dma_fault_e'($urandom_range(1, 5)));
            end

            set_regs(src, dst, length);
            go(flags);

            case ($urandom_range(0, 3))
                0: begin
                    wait_remaining($urandom_range(0, words));
                    write_reg(DMA_REG_CTRL, DMA_CTRL_ABORT);
                end
                1: begin
                    noise = $urandom_range(1, 12);
                    repeat (noise) busy_noise();
                end
                default: ;
            endcase
            wait_idle(status, 4000, $urandom_range(0, 2));

            if ($urandom_range(0, 2) != 0)
                read_reg(DMA_REG_REMAINING, status);
            if ($urandom_range(0, 1)) begin
                clear_status();
                if ($urandom_range(0, 1))
                    write_reg(DMA_REG_CTRL, $urandom() & 32'hE);
            end
            if ($urandom_range(0, 7) == 0)
                idle($urandom_range(1, 20));
        end
        env.mem_cfg.clear_faults();
        env.mem_cfg.set_timing(0, 0, 0, 0, 1'b1);
    endtask
endclass
