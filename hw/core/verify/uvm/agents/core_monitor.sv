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
class core_monitor extends uvm_component;
    virtual core_uvm_if vif;
    uvm_analysis_port #(core_bus_item) analysis_port;
    int unsigned instruction_stall_cycles;
    int unsigned data_stall_cycles;

    `uvm_component_utils(core_monitor)

    function new(string name, uvm_component parent);
        super.new(name, parent);
        analysis_port = new("analysis_port", this);
    endfunction

    function void build_phase(uvm_phase phase);
        super.build_phase(phase);
        if (!uvm_config_db#(virtual core_uvm_if)::get(this, "", "vif", vif))
            `uvm_fatal("CORE_MON", "Virtual core interface was not configured")
    endfunction

    task run_phase(uvm_phase phase);
        core_bus_item transaction;
        instruction_stall_cycles = 0;
        data_stall_cycles = 0;
        forever begin
            @(posedge vif.clk);
            if (vif.arst_ni) begin
                if (vif.inst_req_o && !vif.inst_grnt_i)
                    instruction_stall_cycles++;
                if (vif.data_mem_req_o && !vif.data_mem_grnt_i) begin
                    data_stall_cycles++;
                end else if (vif.data_mem_req_o && vif.data_mem_grnt_i &&
                             vif.data_mem_valid_o) begin
                    transaction = core_bus_item::type_id::create("transaction");
                    transaction.is_write = vif.data_mem_wen_o;
                    transaction.address = vif.data_mem_addr_o;
                    transaction.data = vif.data_mem_wdata_o;
                    transaction.byte_enable = vif.data_mem_wstrb_o;
                    analysis_port.write(transaction);
                end
            end
        end
    endtask
endclass
