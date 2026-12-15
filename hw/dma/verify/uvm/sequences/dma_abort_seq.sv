// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Abort at different points, register access rules while a transfer runs, and
// the interaction of abort with completion and errors.
class dma_abort_seq extends dma_base_seq;
    `uvm_object_utils(dma_abort_seq)

    function new(string name = "dma_abort_seq");
        super.new(name);
    endfunction

    localparam bit [31:0] SRC = DMA_MEM_BASE + 32'h0400;
    localparam bit [31:0] DST = DMA_MEM_BASE + 32'h8000;
    localparam int unsigned WORDS = 64;

    task start_long(bit [31:0] flags = 0);
        env.fill_range(DST, WORDS, 32'h0BAD_0BAD);
        set_regs(SRC, DST, WORDS * 4);
        go(flags);
    endtask

    task body();
        bit [31:0] status;
        bit [31:0] value;
        int unsigned targets[] = '{WORDS - 1, 40, 17, 6};

        // Abort once a chosen number of words is left, under two memory speeds
        for (int speed = 0; speed < 2; speed++) begin
            if (speed == 0)
                env.mem_cfg.set_timing(0, 0, 0, 0, 1'b1);
            else
                env.mem_cfg.set_timing(0, 3, 0, 4, 1'b0);
            foreach (targets[index]) begin
                start_long(DMA_CTRL_IRQ);
                wait_remaining(targets[index]);
                write_reg(DMA_REG_CTRL, DMA_CTRL_ABORT);
                wait_idle(status);
                expect_equal("STATUS after an abort", status, DMA_STATUS_ABORTED);
                read_reg(DMA_REG_REMAINING, value);
                if (value == 0 || value >= WORDS)
                    `uvm_error("DMA_SEQ", $sformatf("REMAINING %0d after an abort is not partial", value))
                clear_status();
            end
        end
        env.mem_cfg.set_timing(0, 0, 0, 0, 1'b1);

        // Abort straight after the start, and an abort with the last word in flight
        start_long();
        write_reg(DMA_REG_CTRL, DMA_CTRL_ABORT);
        wait_idle(status);
        expect_equal("STATUS after an immediate abort", status, DMA_STATUS_ABORTED);
        clear_status();
        start_long();
        wait_remaining(1);
        write_reg(DMA_REG_CTRL, DMA_CTRL_ABORT);
        wait_idle(status);
        if (status != DMA_STATUS_DONE && status != DMA_STATUS_ABORTED)
            `uvm_error("DMA_SEQ", $sformatf("STATUS %08h after a late abort", status))
        clear_status();

        // Writes while busy: only the abort bit of CTRL and STATUS are accepted
        env.mem_cfg.set_timing(2, 2, 6, 6, 1'b0);
        start_long(DMA_CTRL_IRQ | DMA_CTRL_SRC_FIXED);
        write_reg(DMA_REG_SRC, 32'h1234_5678);
        expect_denied("SRC write while busy", 1'b1);
        write_reg(DMA_REG_DST, 32'h1234_5678);
        expect_denied("DST write while busy", 1'b1);
        write_reg(DMA_REG_LENGTH, 32'h8);
        expect_denied("LENGTH write while busy", 1'b1);
        write_lanes(DMA_REG_LENGTH, 32'h8, 4'h1);
        expect_denied("partial LENGTH write while busy", 1'b1);
        write_reg(DMA_REG_CTRL, 32'h0);
        expect_denied("CTRL write while busy", 1'b1);
        go(0);
        expect_denied("START while busy", 1'b1);
        write_lanes(DMA_REG_CTRL, DMA_CTRL_ABORT, 4'h2);
        expect_denied("ABORT through another byte lane", 1'b1);
        write_reg(DMA_REG_REMAINING, 32'h0);
        expect_denied("REMAINING write while busy", 1'b1);
        read_reg(DMA_REG_SRC, value);
        expect_equal("SRC after denied writes", value, SRC);
        read_reg(DMA_REG_CTRL, value);
        expect_equal("CTRL while busy", value, DMA_CTRL_IRQ | DMA_CTRL_SRC_FIXED);
        write_reg(DMA_REG_STATUS, DMA_STATUS_CLEAR);
        expect_denied("STATUS clear while busy", 1'b0);
        read_status(value);
        expect_equal("STATUS still busy", value, DMA_STATUS_BUSY);
        write_reg(DMA_REG_CTRL, DMA_CTRL_ABORT | DMA_CTRL_START | DMA_CTRL_IRQ);
        expect_denied("ABORT with other bits", 1'b0);
        write_reg(DMA_REG_CTRL, DMA_CTRL_ABORT);
        wait_idle(status);
        expect_equal("STATUS after abort", status, DMA_STATUS_ABORTED);
        write_reg(DMA_REG_STATUS, DMA_STATUS_ABORTED);
        read_status(value);
        expect_equal("ABORTED cleared", value, 32'h0);
        env.mem_cfg.set_timing(0, 0, 0, 0, 1'b1);

        // Abort while idle is ignored, and an aborted transfer can be restarted
        write_reg(DMA_REG_CTRL, DMA_CTRL_ABORT);
        read_status(value);
        expect_equal("STATUS after an abort while idle", value, 32'h0);
        run_transfer(SRC, DST, 32'd32, 0, status);
        expect_equal("restart after an abort", status, DMA_STATUS_DONE);
        clear_status();

        // Aborts held across a long memory latency finish the word in flight
        env.mem_cfg.set_timing(0, 0, 20, 20, 1'b1);
        start_long(DMA_CTRL_IRQ);
        wait_remaining(WORDS - 2);
        write_reg(DMA_REG_CTRL, DMA_CTRL_ABORT);
        write_reg(DMA_REG_CTRL, DMA_CTRL_ABORT);
        wait_idle(status);
        expect_equal("STATUS after a slow abort", status, DMA_STATUS_ABORTED);
        clear_status();
        env.mem_cfg.set_timing(0, 0, 0, 0, 1'b1);

        // A failure that arrives with an abort pending reports the error
        env.mem_cfg.set_timing(0, 0, 16, 16, 1'b1);
        env.mem_cfg.add_fault(SRC + 4 * 3, 1'b0, DMA_FAULT_DENIED);
        start_long();
        wait_remaining(WORDS - 3);
        write_reg(DMA_REG_CTRL, DMA_CTRL_ABORT);
        wait_idle(status);
        expect_equal("STATUS after abort and error", status, DMA_STATUS_ERROR | (32'(DMA_ERR_READ) << 8));
        write_reg(DMA_REG_STATUS, DMA_STATUS_CLEAR);
        env.mem_cfg.clear_faults();
        env.mem_cfg.set_timing(0, 0, 0, 0, 1'b1);
        read_status(value);
        expect_equal("STATUS cleared after abort and error", value, 32'h0);
    endtask
endclass
