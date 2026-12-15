// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Rejected configurations and failed transfers: every error code, errors on
// the first, a middle and the last word, recovery, and error-code replacement.
class dma_error_seq extends dma_base_seq;
    `uvm_object_utils(dma_error_seq)

    function new(string name = "dma_error_seq");
        super.new(name);
    endfunction

    localparam bit [31:0] SRC = DMA_MEM_BASE + 32'h0200;
    localparam bit [31:0] DST = DMA_MEM_BASE + 32'h6000;
    localparam int unsigned WORDS = 8;

    function bit [31:0] error_status(dma_error_e code);
        return DMA_STATUS_ERROR | (32'(code) << 8);
    endfunction

    task good_transfer();
        bit [31:0] status;
        run_transfer(SRC, DST, WORDS * 4, 0, status);
        expect_equal("recovery STATUS", status, DMA_STATUS_DONE);
        clear_status();
    endtask

    task config_case(string what, bit [31:0] src, bit [31:0] dst, bit [31:0] length,
                     bit [31:0] flags);
        bit [31:0] status;
        bit [31:0] remaining;
        run_transfer(src, dst, length, flags, status);
        expect_equal({what, " STATUS"}, status, error_status(DMA_ERR_CONFIG));
        read_reg(DMA_REG_REMAINING, remaining);
        expect_equal({what, " REMAINING"}, remaining, 32'h0);
        clear_status();
    endtask

    task fault_case(string what, dma_fault_e kind, bit is_write, int unsigned word,
                    bit [31:0] flags = 0);
        bit [31:0] status;
        bit [31:0] remaining;
        dma_error_e code;
        if (kind == DMA_FAULT_DENIED || kind == DMA_FAULT_CORRUPT)
            code = is_write ? DMA_ERR_WRITE : DMA_ERR_READ;
        else
            code = DMA_ERR_PROTOCOL;
        env.mem_cfg.clear_faults();
        env.mem_cfg.add_fault(is_write ? DST + 4 * word : SRC + 4 * word, is_write, kind);
        run_transfer(SRC, DST, WORDS * 4, flags, status);
        expect_equal({what, " STATUS"}, status, error_status(code));
        read_reg(DMA_REG_REMAINING, remaining);
        expect_equal({what, " REMAINING"}, remaining, WORDS - word);
        clear_status();
        env.mem_cfg.clear_faults();
        good_transfer();
    endtask

    task body();
        bit [31:0] status;
        bit [31:0] value;
        dma_fault_e kinds[] = '{DMA_FAULT_DENIED, DMA_FAULT_CORRUPT, DMA_FAULT_BAD_OPCODE,
                                DMA_FAULT_BAD_SIZE, DMA_FAULT_BAD_SOURCE};
        int unsigned words[] = '{0, 3, WORDS - 1};

        // A rejected start clears the count a failed transfer left in REMAINING
        env.mem_cfg.add_fault(SRC + 12, 1'b0, DMA_FAULT_DENIED);
        run_transfer(SRC, DST, WORDS * 4, 0, status);
        read_reg(DMA_REG_REMAINING, value);
        expect_equal("REMAINING after a failure", value, WORDS - 3);
        clear_status();
        config_case("rejected start after a failure", SRC, DST, 32'd0, 0);

        // Rejected configurations: no memory request, ERROR with code 1
        config_case("empty transfer", SRC, DST, 32'd0, 0);
        config_case("length 3", SRC, DST, 32'd3, 0);
        config_case("length 6", SRC, DST, 32'd6, DMA_CTRL_IRQ);
        config_case("misaligned source", SRC + 1, DST, 32'd16, 0);
        config_case("misaligned destination", SRC, DST + 2, 32'd16, 0);
        config_case("misaligned fixed source", SRC + 3, DST, 32'd16, DMA_CTRL_SRC_FIXED);
        config_case("misaligned fixed destination", SRC, DST + 1, 32'd16, DMA_CTRL_DST_FIXED);
        config_case("source past the address space", 32'hFFFF_FFF8, DST, 32'd16, 0);
        config_case("destination past the address space", SRC, 32'hFFFF_FFFC, 32'd8, 0);
        config_case("huge length", SRC, DST, 32'hFFFF_FFFC, 0);
        good_transfer();

        // Every fault kind on the first, a middle and the last word, both directions
        foreach (kinds[kind_index])
            foreach (words[word_index]) begin
                fault_case($sformatf("%s on read word %0d", kinds[kind_index].name(), words[word_index]),
                           kinds[kind_index], 1'b0, words[word_index], DMA_CTRL_IRQ);
                fault_case($sformatf("%s on write word %0d", kinds[kind_index].name(), words[word_index]),
                           kinds[kind_index], 1'b1, words[word_index], 0);
            end

        // Unmapped source and destination are denied by the memory
        run_transfer(DMA_UNMAPPED, DST, 32'd16, 0, status);
        expect_equal("unmapped source STATUS", status, error_status(DMA_ERR_READ));
        clear_status();
        run_transfer(SRC, DMA_UNMAPPED, 32'd16, DMA_CTRL_IRQ, status);
        expect_equal("unmapped destination STATUS", status, error_status(DMA_ERR_WRITE));
        clear_status();
        run_transfer(DMA_MEM_BASE + DMA_MEM_SIZE - 8, DST, 32'd16, 0, status);
        expect_equal("source running off the window", status, error_status(DMA_ERR_READ));
        clear_status();
        good_transfer();

        // A new error replaces the code; a new valid start clears it
        env.mem_cfg.add_fault(SRC, 1'b0, DMA_FAULT_DENIED);
        run_transfer(SRC, DST, WORDS * 4, 0, status);
        expect_equal("first error", status, error_status(DMA_ERR_READ));
        set_regs(SRC, DST, 32'd0);
        go(0);
        read_status(status);
        expect_equal("error replaced by a rejected start", status, error_status(DMA_ERR_CONFIG));
        set_regs(SRC, DST, WORDS * 4);
        go(0);
        wait_idle(status);
        expect_equal("error cleared by a new start", status, DMA_STATUS_DONE);
        clear_status();

        // Starting a transfer clears DONE, so a failed one leaves ERROR alone
        run_transfer(SRC, DST, 32'd16, 0, status);
        env.mem_cfg.add_fault(SRC, 1'b0, DMA_FAULT_DENIED);
        set_regs(SRC, DST, 32'd16);
        go(0);
        wait_idle(status);
        expect_equal("error after a done", status, error_status(DMA_ERR_READ));
        clear_status();
    endtask
endclass
