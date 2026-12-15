// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Register-level helpers shared by the DMA sequences. Pass/fail decisions on
// DMA behavior belong to the scoreboard; the checks here only confirm that a
// scenario produced the situation it was written to create.
class dma_base_seq extends uvm_sequence #(dma_ctrl_item);
    dma_env      env;
    bit          last_denied;
    bit [31:0]   last_data;

    `uvm_object_utils(dma_base_seq)

    function new(string name = "dma_base_seq");
        super.new(name);
    endfunction

    task access(dma_op_e op, bit [7:0] offset, bit [31:0] data = 0,
                bit [3:0] mask = 4'hf, bit [1:0] size = 2'd2, bit corrupt = 1'b0,
                int unsigned idle_cycles = 0, int unsigned d_ready_delay = 0);
        dma_ctrl_item item = dma_ctrl_item::type_id::create("item");
        start_item(item);
        item.op = op;
        item.offset = offset;
        item.data = data;
        item.mask = mask;
        item.size = size;
        item.corrupt = corrupt;
        item.source = 4'd0;
        item.idle_cycles = idle_cycles;
        item.d_ready_delay = d_ready_delay;
        finish_item(item);
        last_denied = item.rsp_denied;
        last_data = item.rsp_data;
    endtask

    task write_reg(bit [7:0] offset, bit [31:0] data);
        access(DMA_OP_PUT_FULL, offset, data);
    endtask

    task write_lanes(bit [7:0] offset, bit [31:0] data, bit [3:0] mask);
        access(DMA_OP_PUT_PARTIAL, offset, data, mask);
    endtask

    task read_reg(bit [7:0] offset, output bit [31:0] data);
        access(DMA_OP_GET, offset);
        data = last_data;
    endtask

    task read_status(output bit [31:0] status);
        read_reg(DMA_REG_STATUS, status);
    endtask

    task set_regs(bit [31:0] src, bit [31:0] dst, bit [31:0] length);
        write_reg(DMA_REG_SRC, src);
        write_reg(DMA_REG_DST, dst);
        write_reg(DMA_REG_LENGTH, length);
    endtask

    task go(bit [31:0] flags = 0);
        write_reg(DMA_REG_CTRL, flags | DMA_CTRL_START);
    endtask

    task clear_status();
        write_reg(DMA_REG_STATUS, DMA_STATUS_CLEAR);
    endtask

    // Polls STATUS until the transfer is no longer busy.
    task wait_idle(output bit [31:0] status, input int unsigned max_polls = 4000,
                   input int unsigned gap = 0);
        status = DMA_STATUS_BUSY;
        for (int unsigned poll = 0; poll < max_polls && (status & DMA_STATUS_BUSY); poll++) begin
            access(DMA_OP_GET, DMA_REG_STATUS, 0, 4'hf, 2'd2, 1'b0, gap);
            status = last_data;
        end
        if (status & DMA_STATUS_BUSY)
            `uvm_error("DMA_SEQ", "Transfer did not finish within the polling limit")
    endtask

    // Polls REMAINING until at most the given number of words are left.
    task wait_remaining(int unsigned words, int unsigned max_polls = 4000);
        bit [31:0] remaining = 32'hFFFF_FFFF;
        for (int unsigned poll = 0; poll < max_polls && remaining > words; poll++)
            read_reg(DMA_REG_REMAINING, remaining);
    endtask

    // Programs and runs one transfer to completion; returns the final STATUS.
    task run_transfer(bit [31:0] src, bit [31:0] dst, bit [31:0] length,
                      bit [31:0] flags, output bit [31:0] status);
        set_regs(src, dst, length);
        go(flags);
        wait_idle(status);
    endtask

    function void expect_equal(string what, bit [31:0] actual, bit [31:0] expected);
        if (actual !== expected)
            `uvm_error("DMA_SEQ", $sformatf("%s is %08h, expected %08h", what, actual, expected))
    endfunction

    function void expect_denied(string what, bit denied);
        if (last_denied !== denied)
            `uvm_error("DMA_SEQ", $sformatf("%s: denied=%0b, expected %0b", what, last_denied, denied))
    endfunction

    // The destination words equal the source words; valid for regions that do not overlap.
    function void expect_copied(bit [31:0] src, bit [31:0] dst, int unsigned words);
        env.scoreboard.flush();
        for (int unsigned index = 0; index < words; index++)
            if (env.memory.read32(dst + 4 * index) !== env.mirror.read32(src + 4 * index))
                `uvm_error("DMA_SEQ", $sformatf("word %0d at %08h is %08h, expected %08h",
                    index, dst + 4 * index, env.memory.read32(dst + 4 * index),
                    env.mirror.read32(src + 4 * index)))
    endfunction

    task idle(int unsigned cycles);
        access(DMA_OP_GET, DMA_REG_SRC, 0, 4'hf, 2'd2, 1'b0, cycles);
    endtask
endclass
