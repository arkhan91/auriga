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
module core_uvm_tb;
    import uvm_pkg::*;
    import core_uvm_pkg::*;

    core_uvm_if core_vif();
    string act_image;

    always #5ns core_vif.clk = ~core_vif.clk;

    core #(.DEBUG_REGFILE(1'b0)) dut (
        .clk_i(core_vif.clk),
        .arst_ni(core_vif.arst_ni),
        .debug_halt_req_i(core_vif.debug_halt_req_i),
        .debug_resume_i(core_vif.debug_resume_i),
        .debug_resume_pc_i(core_vif.debug_resume_pc_i),
        .debug_fetch_busy_i(core_vif.debug_fetch_busy_i),
        .debug_halted_o(core_vif.debug_halted_o),
        .debug_pc_o(core_vif.debug_pc_o),
        .debug_gpr_we_i(core_vif.debug_gpr_we_i),
        .debug_gpr_addr_i(core_vif.debug_gpr_addr_i),
        .debug_gpr_wdata_i(core_vif.debug_gpr_wdata_i),
        .debug_gpr_rdata_o(core_vif.debug_gpr_rdata_o),
        .irq_external_i(1'b0),
        .irq_timer_i(1'b0),
        .irq_software_i(1'b0),
        .inst_req_o(core_vif.inst_req_o),
        .inst_grnt_i(core_vif.inst_grnt_i),
        .inst_addr_o(core_vif.inst_addr_o),
        .inst_data_i(core_vif.inst_data_i),
        .inst_valid_i(core_vif.inst_valid_i),
        .data_mem_req_o(core_vif.data_mem_req_o),
        .data_mem_grnt_i(core_vif.data_mem_grnt_i),
        .data_mem_addr_o(core_vif.data_mem_addr_o),
        .data_mem_rdata_i(core_vif.data_mem_rdata_i),
        .data_mem_wdata_o(core_vif.data_mem_wdata_o),
        .data_mem_wstrb_o(core_vif.data_mem_wstrb_o),
        .data_mem_valid_o(core_vif.data_mem_valid_o),
        .data_mem_ren_o(core_vif.data_mem_ren_o),
        .data_mem_wen_o(core_vif.data_mem_wen_o)
    );

    initial begin
        if ($value$plusargs("ACT_IMAGE=%s", act_image)) begin
            if (!$value$plusargs("TOHOST_ADDR=%h", core_vif.tohost_address))
                $fatal(1, "ACT_IMAGE requires TOHOST_ADDR");
            #1ns;
            $readmemh(act_image, core_vif.instruction_memory);
            $readmemh(act_image, core_vif.data_memory);
            core_vif.act_mode = 1'b1;
        end

        uvm_config_db#(virtual core_uvm_if)::set(null, "*", "vif", core_vif);
        run_test();
    end
endmodule
