// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Register map: reset values, read/write registers, byte-lane writes, STATUS
// write-one-to-clear, read-only registers, and every rejected access form.
class dma_register_seq extends dma_base_seq;
    `uvm_object_utils(dma_register_seq)

    function new(string name = "dma_register_seq");
        super.new(name);
    endfunction

    task body();
        bit [31:0] value;
        bit [7:0]  rw_registers[3] = '{DMA_REG_SRC, DMA_REG_DST, DMA_REG_LENGTH};
        bit [31:0] patterns[5] = '{32'hA5A5_5A5A, 32'hFFFF_FFFF, 32'h0000_0000,
                                   32'h1234_5678, 32'h8000_0001};
        bit [3:0]  lane_masks[] = '{4'h1, 4'h2, 4'h4, 4'h8, 4'h3, 4'hC, 4'h5, 4'hA, 4'h7, 4'hE};
        bit [7:0]  unknown_offsets[] = '{8'h18, 8'h1C, 8'h20, 8'h40, 8'h80, 8'hFC};

        // Reset values of every register, and of unmapped offsets
        for (bit [7:0] offset = 0; offset <= 8'h1C; offset += 4)
            read_reg(offset, value);

        // Full-word writes read back, with and without a stalled response
        foreach (rw_registers[reg_index])
            foreach (patterns[pattern_index]) begin
                access(DMA_OP_PUT_FULL, rw_registers[reg_index], patterns[pattern_index],
                       4'hf, 2'd2, 1'b0, pattern_index % 2, pattern_index % 3);
                expect_denied("RW register write", 1'b0);
                read_reg(rw_registers[reg_index], value);
                expect_equal("RW register readback", value, patterns[pattern_index]);
            end

        // Byte-lane writes change only the selected lanes
        foreach (rw_registers[reg_index])
            foreach (lane_masks[mask_index]) begin
                write_reg(rw_registers[reg_index], 32'h0000_0000);
                write_lanes(rw_registers[reg_index], 32'hDDCC_BBAA, lane_masks[mask_index]);
                read_reg(rw_registers[reg_index], value);
                for (int lane = 0; lane < 4; lane++)
                    expect_equal($sformatf("lane %0d of a masked write", lane),
                        value[lane*8 +: 8],
                        lane_masks[mask_index][lane] ? 32'hDDCC_BBAA >> (lane * 8) & 32'hFF : 0);
            end

        // CTRL stores bits 3:1 only; reserved bits and other byte lanes do nothing
        write_reg(DMA_REG_CTRL, 32'hE);
        read_reg(DMA_REG_CTRL, value);
        expect_equal("CTRL readback", value, 32'hE);
        write_reg(DMA_REG_CTRL, 32'hFFFF_FFE0);
        read_reg(DMA_REG_CTRL, value);
        expect_equal("CTRL reserved bits", value, 32'h0);
        write_reg(DMA_REG_CTRL, 32'h6);
        write_lanes(DMA_REG_CTRL, 32'hFFFF_FF00, 4'hE);
        read_reg(DMA_REG_CTRL, value);
        expect_equal("CTRL write without byte lane 0", value, 32'h6);
        write_lanes(DMA_REG_CTRL, 32'h0000_0008, 4'h1);
        read_reg(DMA_REG_CTRL, value);
        expect_equal("CTRL partial write", value, 32'h8);
        write_reg(DMA_REG_CTRL, 32'h0);

        // ABORT while idle is ignored
        write_reg(DMA_REG_CTRL, DMA_CTRL_ABORT | DMA_CTRL_IRQ);
        read_status(value);
        expect_equal("STATUS after an idle ABORT", value, 32'h0);
        write_reg(DMA_REG_CTRL, 32'h0);

        // STATUS write-one-to-clear: a rejected start raises ERROR with code 1
        write_reg(DMA_REG_LENGTH, 32'h0);
        go(DMA_CTRL_IRQ);
        read_status(value);
        expect_equal("STATUS after a rejected start", value, 32'h104);
        write_reg(DMA_REG_STATUS, DMA_STATUS_DONE | DMA_STATUS_ABORTED | DMA_STATUS_BUSY);
        read_status(value);
        expect_equal("STATUS after clearing other bits", value, 32'h104);
        write_lanes(DMA_REG_STATUS, 32'h0000_0004, 4'h2);
        read_status(value);
        expect_equal("STATUS cleared through another byte lane", value, 32'h104);
        write_reg(DMA_REG_STATUS, 32'hFFFF_FF00 | DMA_STATUS_ERROR);
        read_status(value);
        expect_equal("STATUS after clearing ERROR", value, 32'h0);
        write_reg(DMA_REG_CTRL, 32'h0);

        // REMAINING is read-only
        access(DMA_OP_PUT_FULL, DMA_REG_REMAINING, 32'h1234);
        expect_denied("write to REMAINING", 1'b1);
        access(DMA_OP_PUT_PARTIAL, DMA_REG_REMAINING, 32'h1234, 4'h1);
        expect_denied("partial write to REMAINING", 1'b1);
        read_reg(DMA_REG_REMAINING, value);

        // Rejected accesses: unknown offsets, bad size, mask, alignment, corruption
        foreach (rw_registers[reg_index])
            write_reg(rw_registers[reg_index], 32'hC0DE_0000 + reg_index);
        foreach (unknown_offsets[offset_index]) begin
            access(DMA_OP_GET, unknown_offsets[offset_index]);
            expect_denied("read of an unknown offset", 1'b1);
            access(DMA_OP_PUT_FULL, unknown_offsets[offset_index], 32'hFFFF_FFFF);
            expect_denied("write to an unknown offset", 1'b1);
        end
        for (int wrong_size = 0; wrong_size < 4; wrong_size++)
            if (wrong_size != 2) begin
                access(DMA_OP_GET, DMA_REG_SRC, 0, 4'hf, wrong_size[1:0]);
                expect_denied("read with the wrong size", 1'b1);
                access(DMA_OP_PUT_FULL, DMA_REG_SRC, 32'hFFFF_FFFF, 4'hf, wrong_size[1:0]);
                expect_denied("write with the wrong size", 1'b1);
            end
        access(DMA_OP_GET, DMA_REG_SRC, 0, 4'h3);
        expect_denied("read with a partial mask", 1'b1);
        access(DMA_OP_PUT_FULL, DMA_REG_SRC, 32'hFFFF_FFFF, 4'h7);
        expect_denied("full write with a partial mask", 1'b1);
        access(DMA_OP_PUT_PARTIAL, DMA_REG_SRC, 32'hFFFF_FFFF, 4'h0);
        expect_denied("partial write with an empty mask", 1'b1);
        access(DMA_OP_GET, DMA_REG_SRC, 0, 4'hf, 2'd2, 1'b1);
        expect_denied("corrupt read", 1'b1);
        access(DMA_OP_PUT_FULL, DMA_REG_SRC, 32'hFFFF_FFFF, 4'hf, 2'd2, 1'b1);
        expect_denied("corrupt write", 1'b1);
        for (bit [7:0] offset = 1; offset < 4; offset++) begin
            access(DMA_OP_GET, DMA_REG_SRC + offset);
            expect_denied("misaligned read", 1'b1);
            access(DMA_OP_PUT_FULL, DMA_REG_DST + offset, 32'hFFFF_FFFF);
            expect_denied("misaligned write", 1'b1);
        end

        // None of the rejected accesses changed anything
        foreach (rw_registers[reg_index]) begin
            read_reg(rw_registers[reg_index], value);
            expect_equal("register after rejected accesses", value, 32'hC0DE_0000 + reg_index);
        end
        read_status(value);
        expect_equal("STATUS after rejected accesses", value, 32'h0);
    endtask
endclass
