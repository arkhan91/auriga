// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Proves the checker detects errors: it injects a wrong read prediction, a
// wrong write-data prediction and a stray memory write, and passes only if the
// scoreboard flags each of them.
class dma_checker_selfcheck_test extends dma_base_test;
    `uvm_component_utils(dma_checker_selfcheck_test)

    function new(string name, uvm_component parent);
        super.new(name, parent);
    endfunction

    task body();
        dma_register_seq registers = dma_register_seq::type_id::create("registers");
        dma_copy_seq copies = dma_copy_seq::type_id::create("copies");

        env.scoreboard.negative_mode = 1'b1;
        env.scoreboard.ref_model.inject_read_xor = 32'h1;
        run_sequence(registers);
        env.scoreboard.ref_model.inject_read_xor = 32'h0;

        env.scoreboard.ref_model.inject_put_xor = 32'h8000_0000;
        run_sequence(copies);
        env.scoreboard.ref_model.inject_put_xor = 32'h0;

        env.memory.write32(DMA_MEM_BASE + 32'h7000, 32'hDEAD_BEEF);
        env.scoreboard.compare_memory();
    endtask

    function void check_scenario();
        string expected_ids[] = '{"CTRL_RDATA", "MEM_DATA", "MEM_CONTENT"};
        foreach (expected_ids[index])
            if (env.scoreboard.detected_count(expected_ids[index]) == 0)
                `uvm_error("DMA_TEST", {"The scoreboard did not detect ", expected_ids[index]})
        // Every other check stays quiet: the injected faults must be the only findings.
        foreach (env.scoreboard.detected[id])
            if (id != "CTRL_RDATA" && id != "MEM_DATA" && id != "MEM_CONTENT")
                `uvm_error("DMA_TEST", {"Unexpected finding ", id})
    endfunction
endclass
