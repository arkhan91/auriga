// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2020 arkhan91
class core_program_sequence extends uvm_sequence #(core_program_item);
    core_program_item program_item;

    `uvm_object_utils(core_program_sequence)

    function new(string name = "core_program_sequence");
        super.new(name);
    endfunction

    task body();
        if (program_item == null)
            `uvm_fatal("CORE_SEQ", "No core program was provided")
        start_item(program_item);
        finish_item(program_item);
    endtask
endclass
