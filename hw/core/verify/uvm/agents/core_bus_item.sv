// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2020 arkhan91
class core_bus_item extends uvm_sequence_item;
    bit is_write;
    bit [31:0] address;
    bit [31:0] data;
    bit [3:0] byte_enable;

    `uvm_object_utils(core_bus_item)

    function new(string name = "core_bus_item");
        super.new(name);
    endfunction
endclass
