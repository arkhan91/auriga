// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Asynchronous reset while idle, while a request waits for a_ready, while a
// response is outstanding, and in the middle of a transfer. After each reset
// every register must return to its reset value, the DMA must stop issuing
// requests, and a new transfer must run normally.
class dma_reset_seq extends dma_base_seq;
    `uvm_object_utils(dma_reset_seq)

    function new(string name = "dma_reset_seq");
        super.new(name);
    endfunction

    localparam bit [31:0] SRC = DMA_MEM_BASE + 32'h0600;
    localparam bit [31:0] DST = DMA_MEM_BASE + 32'hA000;
    localparam int unsigned WORDS = 64;

    task read_all_registers();
        bit [31:0] value;
        for (bit [7:0] offset = 0; offset <= 8'h14; offset += 4) begin
            read_reg(offset, value);
            expect_equal("register after reset", value, 32'h0);
        end
    endtask

    task reset_and_recover(string what);
        bit [31:0] status;
        env.reset_ctrl.apply(2);
        read_all_registers();
        idle(30);
        run_transfer(SRC, DST, 32'd32, DMA_CTRL_IRQ, status);
        expect_equal({what, ": STATUS after a transfer"}, status, DMA_STATUS_DONE);
        expect_copied(SRC, DST, 8);
        clear_status();
        write_reg(DMA_REG_CTRL, 32'h0);
    endtask

    task start_long(bit [31:0] flags);
        set_regs(SRC, DST, WORDS * 4);
        go(flags);
    endtask

    task body();
        bit [31:0] status;

        // Idle: programmed registers, an error and the interrupt are all cleared
        write_reg(DMA_REG_SRC, 32'hDEAD_BEEF);
        write_reg(DMA_REG_DST, 32'hCAFE_F00D);
        write_reg(DMA_REG_LENGTH, 32'h0);
        go(DMA_CTRL_IRQ | DMA_CTRL_SRC_FIXED);
        read_status(status);
        expect_equal("STATUS before reset", status, 32'h104);
        reset_and_recover("idle");

        // Mid-transfer
        env.mem_cfg.set_timing(0, 0, 0, 0, 1'b1);
        start_long(DMA_CTRL_IRQ);
        wait_remaining(40);
        reset_and_recover("mid-transfer");

        // While a response is outstanding
        env.mem_cfg.set_timing(0, 0, 30, 30, 1'b1);
        start_long(DMA_CTRL_IRQ);
        idle(10);
        reset_and_recover("response outstanding");

        // While a request waits for a_ready
        env.mem_cfg.set_timing(60, 60, 0, 0, 1'b0);
        start_long(0);
        idle(10);
        reset_and_recover("request waiting");

        // Right after an abort request and after completion with the interrupt pending
        env.mem_cfg.set_timing(0, 0, 4, 4, 1'b0);
        start_long(DMA_CTRL_IRQ);
        wait_remaining(50);
        write_reg(DMA_REG_CTRL, DMA_CTRL_ABORT);
        reset_and_recover("abort pending");
        env.mem_cfg.set_timing(0, 0, 0, 0, 1'b1);
        run_transfer(SRC, DST, 32'd16, DMA_CTRL_IRQ, status);
        expect_equal("STATUS before the last reset", status, DMA_STATUS_DONE);
        reset_and_recover("done pending");
    endtask
endclass
