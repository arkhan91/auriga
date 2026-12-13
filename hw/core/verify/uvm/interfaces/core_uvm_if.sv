// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2020 arkhan91
interface core_uvm_if;
    timeunit 1ns;
    timeprecision 1ps;

    localparam int unsigned MEMWords = 65536;
    localparam logic [31:0] NOP = 32'h00000013;

    logic clk = 1'b0;
    logic arst_ni = 1'b0;
    logic debug_halt_req_i = 1'b0;
    logic debug_resume_i = 1'b0;
    logic [31:0] debug_resume_pc_i = '0;
    logic debug_fetch_busy_i = 1'b0;
    logic debug_halted_o;
    logic [31:0] debug_pc_o;
    logic debug_gpr_we_i = 1'b0;
    logic [4:0] debug_gpr_addr_i = '0;
    logic [31:0] debug_gpr_wdata_i = '0;
    logic [31:0] debug_gpr_rdata_o;

    logic inst_req_o;
    logic inst_grnt_i;
    logic [31:0] inst_addr_o;
    logic [31:0] inst_data_i;
    logic inst_valid_i;

    logic data_mem_req_o;
    logic data_mem_grnt_i;
    logic [31:0] data_mem_addr_o;
    logic [31:0] data_mem_rdata_i;
    logic [31:0] data_mem_wdata_o;
    logic [3:0] data_mem_wstrb_o;
    logic data_mem_valid_o;
    logic data_mem_ren_o;
    logic data_mem_wen_o;

    logic instruction_stall_enable = 1'b0;
    logic data_stall_enable = 1'b0;
    // Deterministic data backpressure: when enabled, every access waits two cycles
    // before it is granted, independent of where it falls in the pipeline.
    logic [1:0] data_wait_q = 2'd0;
    logic [31:0] instruction_memory [MEMWords];
    logic [31:0] data_memory [MEMWords];
    int unsigned cycle_count = 0;

    logic act_mode = 1'b0;
    logic [31:0] tohost_address = '0;
    logic act_done = 1'b0;
    logic act_pass = 1'b0;

    always_comb begin
        inst_grnt_i = !instruction_stall_enable || ((cycle_count % 5) != 0);
        inst_valid_i = inst_req_o && inst_grnt_i;
        if (inst_addr_o[31:18] == 14'b0)
            inst_data_i = instruction_memory[inst_addr_o[17:2]];
        else
            inst_data_i = NOP;

        data_mem_grnt_i = !data_stall_enable || (data_wait_q == 2'd2);
        if (data_mem_addr_o[31:18] == 14'b0)
            data_mem_rdata_i = data_memory[data_mem_addr_o[17:2]];
        else
            data_mem_rdata_i = '0;
    end

    initial begin
        for (int unsigned i = 0; i < MEMWords; i++) begin
            instruction_memory[i] = NOP;
            data_memory[i] = '0;
        end
    end

    always_ff @(posedge clk) begin
        if (!arst_ni || !data_stall_enable || !data_mem_req_o || data_mem_grnt_i)
            data_wait_q <= 2'd0;
        else
            data_wait_q <= data_wait_q + 2'd1;
    end

    always_ff @(posedge clk) begin
        if (!arst_ni) begin
            cycle_count <= 0;
            act_done <= 1'b0;
            act_pass <= 1'b0;
        end else begin
            cycle_count <= cycle_count + 1;
            if (data_mem_req_o && data_mem_grnt_i && data_mem_valid_o &&
                data_mem_wen_o && data_mem_addr_o[31:18] == 14'b0) begin
                for (int unsigned lane = 0; lane < 4; lane++) begin
                    if (data_mem_wstrb_o[lane]) begin
                        data_memory[data_mem_addr_o[17:2]][lane * 8 +: 8]
                            <= data_mem_wdata_o[lane * 8 +: 8];
                    end
                end

                if (act_mode && data_mem_addr_o == tohost_address &&
                    data_mem_wstrb_o[0] &&
                    (data_mem_wdata_o[7:0] == 8'd1 ||
                     data_mem_wdata_o[7:0] == 8'd3)) begin
                    act_done <= 1'b1;
                    act_pass <= data_mem_wdata_o[7:0] == 8'd1;
                end
            end
        end
    end
endinterface
