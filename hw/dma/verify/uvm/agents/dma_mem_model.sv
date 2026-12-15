// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Sparse word memory with one mapped window. Words that were never written
// read as a fixed address-derived pattern, so tests do not have to preload
// every source word.
class dma_mem_model extends uvm_object;
    bit [31:0] words[bit [31:0]];
    bit [31:0] base = DMA_MEM_BASE;
    bit [31:0] size = DMA_MEM_SIZE;   // bytes

    `uvm_object_utils(dma_mem_model)

    function new(string name = "dma_mem_model");
        super.new(name);
    endfunction

    function bit is_mapped(bit [31:0] address);
        return (address >= base) && ((address - base) < size);
    endfunction

    static function bit [31:0] default_word(bit [31:0] address);
        return (address * 32'h9E37_79B1) ^ 32'h5A5A_A5A5;
    endfunction

    function bit [31:0] read32(bit [31:0] address);
        bit [31:0] aligned = {address[31:2], 2'b00};
        return words.exists(aligned) ? words[aligned] : default_word(aligned);
    endfunction

    function void write32(bit [31:0] address, bit [31:0] data, bit [3:0] mask = 4'hf);
        bit [31:0] aligned = {address[31:2], 2'b00};
        bit [31:0] merged = read32(aligned);
        for (int lane = 0; lane < 4; lane++)
            if (mask[lane])
                merged[lane*8 +: 8] = data[lane*8 +: 8];
        words[aligned] = merged;
    endfunction

    function void copy_from(dma_mem_model other);
        words = other.words;
        base = other.base;
        size = other.size;
    endfunction

    // Compares the effective contents of both memories over every word either wrote.
    function bit same_contents(dma_mem_model other, output string why);
        why = "";
        foreach (words[address])
            if (other.read32(address) !== words[address]) begin
                why = $sformatf("word %08h: %08h vs %08h", address, words[address],
                                other.read32(address));
                return 1'b0;
            end
        foreach (other.words[address])
            if (read32(address) !== other.words[address]) begin
                why = $sformatf("word %08h: %08h vs %08h", address, read32(address),
                                other.words[address]);
                return 1'b0;
            end
        return 1'b1;
    endfunction
endclass
