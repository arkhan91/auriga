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
class core_driver extends uvm_driver #(core_program_item);
    virtual core_uvm_if vif;

    `uvm_component_utils(core_driver)

    function new(string name, uvm_component parent);
        super.new(name, parent);
    endfunction

    function void build_phase(uvm_phase phase);
        super.build_phase(phase);
        if (!uvm_config_db#(virtual core_uvm_if)::get(this, "", "vif", vif))
            `uvm_fatal("CORE_DRV", "Virtual core interface was not configured")
    endfunction

    task run_phase(uvm_phase phase);
        core_program_item program_item;
        forever begin
            seq_item_port.get_next_item(program_item);
            execute_program(program_item);
            seq_item_port.item_done();
        end
    endtask

    task automatic wait_for_debug_halt(int unsigned max_cycles);
        int unsigned cycles;
        cycles = 0;
        while (vif.debug_halted_o !== 1'b1 && cycles < max_cycles) begin
            @(negedge vif.clk);
            cycles++;
        end
        if (vif.debug_halted_o !== 1'b1)
            `uvm_fatal("CORE_DRV", $sformatf(
                "Halt timeout cycles=%0d/%0d halt_req=%b pc=%08x",
                cycles, max_cycles, vif.debug_halt_req_i, vif.debug_pc_o))
    endtask

    task automatic execute_program(core_program_item program_item);
        if (program_item.act_mode) begin
            run_act_program(program_item.max_cycles);
            return;
        end

        if (program_item.instruction_count > 1024)
            `uvm_fatal("CORE_DRV", "Program exceeds the instruction memory")

        for (int unsigned i = 0; i < 1024; i++)
            vif.instruction_memory[i] = 32'h00000013;
        for (int unsigned i = 0; i < 256; i++)
            vif.data_memory[i] = program_item.initial_data[i];
        for (int unsigned i = 0; i < program_item.instruction_count; i++)
            vif.instruction_memory[i] = program_item.instructions[i];

        vif.act_mode = 1'b0;
        vif.instruction_stall_enable = program_item.stall_instruction_bus;
        vif.data_stall_enable = program_item.stall_data_bus;
        vif.debug_halt_req_i = 1'b0;
        vif.debug_resume_i = 1'b0;
        vif.debug_gpr_we_i = 1'b0;
        vif.arst_ni = 1'b0;
        repeat (3) @(negedge vif.clk);
        vif.arst_ni = 1'b1;
        repeat (program_item.run_cycles) @(posedge vif.clk);

        @(negedge vif.clk);
        vif.debug_halt_req_i = 1'b1;
        wait_for_debug_halt(program_item.max_cycles);
        @(negedge vif.clk);
        vif.debug_halt_req_i = 1'b0;

        if (program_item.write_debug_register) begin
            vif.debug_gpr_addr_i = program_item.debug_register;
            vif.debug_gpr_wdata_i = program_item.debug_register_value;
            vif.debug_gpr_we_i = 1'b1;
            @(posedge vif.clk);
            @(negedge vif.clk);
            vif.debug_gpr_we_i = 1'b0;
        end

        if (program_item.check_resume_pc) begin
            vif.debug_resume_pc_i = program_item.resume_pc;
            vif.debug_resume_i = 1'b1;
            @(posedge vif.clk);
            // The resume PC is loaded by a non-blocking update on this edge.
            #1ns;
            if (vif.debug_pc_o !== program_item.resume_pc)
                `uvm_fatal("CORE_DRV", $sformatf(
                    "Resume PC mismatch: expected %08x, got %08x",
                    program_item.resume_pc, vif.debug_pc_o))
            @(negedge vif.clk);
            vif.debug_resume_i = 1'b0;
            repeat (4) @(posedge vif.clk);
            @(negedge vif.clk);
            vif.debug_halt_req_i = 1'b1;
            wait_for_debug_halt(program_item.max_cycles);
            @(negedge vif.clk);
            vif.debug_halt_req_i = 1'b0;
        end

        vif.instruction_stall_enable = 1'b0;
        vif.data_stall_enable = 1'b0;
    endtask

    task automatic run_act_program(int unsigned max_cycles);
        int unsigned cycles;
        if (!vif.act_mode)
            `uvm_fatal("CORE_ACT", "ACT image was not loaded; use +ACT_IMAGE and +TOHOST_ADDR")

        vif.instruction_stall_enable = 1'b0;
        vif.data_stall_enable = 1'b0;
        vif.debug_halt_req_i = 1'b0;
        vif.debug_resume_i = 1'b0;
        vif.arst_ni = 1'b0;
        repeat (3) @(negedge vif.clk);
        vif.arst_ni = 1'b1;

        cycles = 0;
        while (vif.act_done !== 1'b1 && cycles < max_cycles) begin
            @(posedge vif.clk);
            cycles++;
        end
        if (vif.act_done !== 1'b1)
            `uvm_fatal("CORE_ACT", $sformatf(
                "ACT test timed out after %0d cycles (tohost=%08x)",
                max_cycles, vif.tohost_address))
        if (vif.act_pass !== 1'b1)
            `uvm_fatal("CORE_ACT", "ACT test reported failure through tohost")
    endtask
endclass
