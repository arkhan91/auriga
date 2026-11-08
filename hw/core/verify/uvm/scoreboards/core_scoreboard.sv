/*
MIT License

Copyright (c) 2020 arkhan91

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/
class core_scoreboard extends uvm_component;
    virtual core_uvm_if vif;
    uvm_analysis_imp #(core_bus_item, core_scoreboard) bus_export;
    int unsigned loads;
    int unsigned stores;

    `uvm_component_utils(core_scoreboard)

    function new(string name, uvm_component parent);
        super.new(name, parent);
        bus_export = new("bus_export", this);
    endfunction

    function void build_phase(uvm_phase phase);
        super.build_phase(phase);
        if (!uvm_config_db#(virtual core_uvm_if)::get(this, "", "vif", vif))
            `uvm_fatal("CORE_SCB", "Virtual core interface was not configured")
    endfunction

    function void write(core_bus_item transaction);
        if (transaction.is_write)
            stores++;
        else
            loads++;
    endfunction

    task automatic check_program(core_program_item program_item,
                                core_monitor monitor);
        if (program_item.act_mode) begin
            if (vif.act_done !== 1'b1 || vif.act_pass !== 1'b1)
                `uvm_fatal("CORE_SCB", "ACT completion signature was not successful")
            `uvm_info("CORE_SCB", $sformatf(
                "ACT test passed through tohost at %08x", vif.tohost_address), UVM_LOW)
            return;
        end

        if (vif.debug_halted_o !== 1'b1)
            `uvm_fatal("CORE_SCB", "Core is not halted for architectural state checks")
        if (loads != program_item.expected_loads)
            `uvm_fatal("CORE_SCB", $sformatf("Expected %0d loads, observed %0d",
                program_item.expected_loads, loads))
        if (stores != program_item.expected_stores)
            `uvm_fatal("CORE_SCB", $sformatf("Expected %0d stores, observed %0d",
                program_item.expected_stores, stores))
        if (program_item.require_instruction_stall &&
            monitor.instruction_stall_cycles == 0)
            `uvm_fatal("CORE_SCB", "Instruction backpressure was not observed")
        if (program_item.require_data_stall && monitor.data_stall_cycles == 0)
            `uvm_fatal("CORE_SCB", "Data backpressure was not observed")

        for (int unsigned register_index = 0; register_index < 32; register_index++) begin
            if (program_item.expected_register_valid[register_index]) begin
                vif.debug_gpr_addr_i = register_index[4:0];
                #1ns;
                if (vif.debug_gpr_rdata_o !== program_item.expected_registers[register_index])
                    `uvm_fatal("CORE_SCB", $sformatf(
                        "x%0d expected %08x, got %08x",
                        register_index,
                        program_item.expected_registers[register_index],
                        vif.debug_gpr_rdata_o))
            end
        end

        for (int unsigned word_index = 0; word_index < 256; word_index++) begin
            if (program_item.expected_memory_valid[word_index] &&
                vif.data_memory[word_index] !== program_item.expected_memory[word_index])
                `uvm_fatal("CORE_SCB", $sformatf(
                    "data memory word %0d expected %08x, got %08x",
                    word_index, program_item.expected_memory[word_index],
                    vif.data_memory[word_index]))
        end

        `uvm_info("CORE_SCB", $sformatf(
            "Passed: loads=%0d stores=%0d instruction-stall-cycles=%0d data-stall-cycles=%0d",
            loads, stores, monitor.instruction_stall_cycles, monitor.data_stall_cycles),
            UVM_LOW)
    endtask
endclass
