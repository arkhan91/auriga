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
class core_coverage extends uvm_subscriber #(core_bus_item);
    covergroup memory_transaction_cg with function sample(
        bit is_write,
        bit [3:0] byte_enable
    );
        access_kind: coverpoint is_write {
            bins load = {1'b0};
            bins store = {1'b1};
        }
        store_mask: coverpoint byte_enable iff (is_write) {
            bins byte_store[] = {4'b0001, 4'b0010, 4'b0100, 4'b1000};
            bins half_store[] = {4'b0011, 4'b1100};
            bins word_store = {4'b1111};
        }
    endgroup

    covergroup program_coverage_cg with function sample(
        core_scenario_e scenario,
        bit act_mode,
        bit instruction_stall,
        bit data_stall,
        bit debug_write,
        bit resume,
        int unsigned load_count,
        int unsigned store_count
    );
        scenario_cp: coverpoint scenario {
            bins smoke = {CORE_SCENARIO_SMOKE};
            bins memory_stall = {CORE_SCENARIO_MEMORY_STALL};
            bins load_use = {CORE_SCENARIO_LOAD_USE};
            bins subword_memory = {CORE_SCENARIO_SUBWORD_MEMORY};
            bins m_extension = {CORE_SCENARIO_M_EXTENSION};
            bins debug = {CORE_SCENARIO_DEBUG};
            bins act = {CORE_SCENARIO_ACT};
            bins unspecified = {CORE_SCENARIO_UNSPECIFIED};
        }
        mode_cp: coverpoint act_mode {
            bins directed = {1'b0};
            bins act = {1'b1};
        }
        instruction_stall_cp: coverpoint instruction_stall {
            bins not_seen = {1'b0};
            bins seen = {1'b1};
        }
        data_stall_cp: coverpoint data_stall {
            bins not_seen = {1'b0};
            bins seen = {1'b1};
        }
        debug_write_cp: coverpoint debug_write {
            bins not_used = {1'b0};
            bins used = {1'b1};
        }
        resume_cp: coverpoint resume {
            bins not_used = {1'b0};
            bins used = {1'b1};
        }
        load_count_cp: coverpoint load_count {
            bins none = {0};
            bins one = {1};
            bins multiple = {[2:$]};
        }
        store_count_cp: coverpoint store_count {
            bins none = {0};
            bins one = {1};
            bins multiple = {[2:$]};
        }
    endgroup

    `uvm_component_utils(core_coverage)

    function new(string name, uvm_component parent);
        super.new(name, parent);
        memory_transaction_cg = new();
        program_coverage_cg = new();
    endfunction

    function void write(core_bus_item transaction);
        memory_transaction_cg.sample(transaction.is_write, transaction.byte_enable);
    endfunction

    function void sample_program(core_program_item program_item,
                                 core_monitor monitor,
                                 int unsigned observed_loads,
                                 int unsigned observed_stores);
        program_coverage_cg.sample(
            program_item.scenario,
            program_item.act_mode,
            monitor.instruction_stall_cycles != 0,
            monitor.data_stall_cycles != 0,
            program_item.write_debug_register,
            program_item.check_resume_pc,
            observed_loads,
            observed_stores);
    endfunction

    function void report_phase(uvm_phase phase);
        super.report_phase(phase);
        `uvm_info("CORE_COV", $sformatf(
            "Program cov=%0.1f%%; memory transaction cov=%0.1f%%",
            program_coverage_cg.get_inst_coverage(),
            memory_transaction_cg.get_inst_coverage()), UVM_LOW)
    endfunction
endclass
