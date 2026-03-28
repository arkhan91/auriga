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

/***************************************************************************************
File name     : core.sv
Project       : Auriga
Language      : SystemVerilog
Description   : RISC-V Core Module
                - Implements a 5-stage pipeline (Fetch, Decode, Execute, Memory, Writeback).
                - Supports forwarding and hazard detection.
                - Interfaces with instruction and data memory.
***************************************************************************************/

import core_pkg::*; // Import package containing core-specific types and constants.

module core #(
    parameter bit DEBUG_REGFILE = 1'b0
)(
    input  logic         clk_i,
    input  logic         arst_ni,
    
    // Instruction Memory Interface
    output logic         inst_req_o,
    input  logic         inst_grnt_i,
    output logic [31:0]  inst_addr_o,
    input  logic [31:0]  inst_data_i,
    input  logic         inst_valid_i,

    // Data Memory Interface
    output logic         data_mem_req_o,
    input  logic         data_mem_grnt_i,
    output logic [31:0]  data_mem_addr_o,
    input  logic [31:0]  data_mem_rdata_i,
    output logic [31:0]  data_mem_wdata_o,
    output logic         data_mem_valid_o,
    output logic         data_mem_ren_o,
    output logic         data_mem_wen_o
);

    // Pipeline Registers and Control Signals
    logic [31:0] pc_fetch, pc_dec, pc_exe, pc_mem, pc_wb;
    logic [31:0] instruction;
    logic        instruction_valid;

    // Stall signals
    logic        stall_comb;
    logic        stall_r;

    operands_t operands_dec,
               operands_fwd,
               operands_mem,
               operands_wb;

    // Forwarding Control Signals
    logic [1:0] forward_a, forward_b;

    // M-extension busy indicator
    logic mul_busy;

    // Pipeline Registers
    logic [4:0]  rd_exe, rd_mem, rd_wb;
    logic [31:0] alu_result_exe, alu_result_mem, alu_result_wb;
    logic [31:0] forward_data_a, forward_data_b;
    logic [31:0] rd_mem_data;

    // Writeback inference
    logic reg_write_exe;
    logic reg_write_mem;
    logic reg_write_wb;

    // simple control signals for forwarding/hazard detection
    assign reg_write_exe = (core_ctrl_exe.operand_ctrl.rd_addr != 5'd0);
    assign reg_write_mem = (core_ctrl_mem.operand_ctrl.rd_addr != 5'd0);
    assign reg_write_wb  = (core_ctrl_wb.operand_ctrl.rd_addr != 5'd0);

    // CSR signals
    logic        csr_en;
    csr_op_t     csr_op;
    logic [11:0] csr_addr;
    logic [31:0] csr_wdata;
    logic [31:0] csr_rdata;
    logic        csr_valid;
    logic        exception;
    exc_cause_t  exc_cause;
    logic [31:0] exc_pc;
    logic [31:0] exc_tval;
    logic        mret;
    logic        sret;
    priv_level_t priv_level;
    logic [31:0] trap_vector;

    core_ctrl_t core_ctrl_dec,
                core_ctrl_exe,
                core_ctrl_mem,
                core_ctrl_wb;

    // Register File
    logic [31:0] rs1_data, rs2_data;

    core_regfile #(
        .DEBUG_REGFILE(DEBUG_REGFILE)
    ) u_core_regfile (
        .clk_i       (clk_i),
        .arst_ni     (arst_ni),
        .stall_i     (stall),
        .rsrc0_addr_i(core_ctrl_dec.addr.rs1_addr),
        .rsrc0_data_o(rs1_data),
        .rsrc1_addr_i(core_ctrl_dec.addr.rs2_addr),
        .rsrc1_data_o(rs2_data),
        .rdes_we_i   (core_ctrl_wb.reg_write_en),
        .rdes_addr_i (core_ctrl_wb.operand_ctrl.rd_addr),
        .rdes_data_i (alu_result_wb)
    );

    // Fetch Unit
    core_fetch u_core_fetch (
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .stall_i(stall_r),
        .inst_req_o(inst_req_o),
        .inst_grnt_i(inst_grnt_i),
        .inst_addr_o(inst_addr_o),
        .inst_data_i(inst_data_i),
        .inst_valid_i(inst_valid_i),
        .flush_i(1'b0),                     // Branch flush (placeholder)
        .exception_i(1'b0),                 // Exception handling (placeholder)
        .branch_i(1'b0),                    // Branch signal (placeholder)
        .pc_next_i(pc_fetch),
        .branch_pc_i('d0),
        .instruction_o(instruction),
        .instruction_valid_o(instruction_valid),
        .program_cnt_o(pc_fetch)
    );

    // Decode Unit - RV32IMC Enhanced Decoder
    core_decoder_rv32m u_core_decoder (
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .stall_i(stall_r),
        .instruction_i(instruction),
        .program_cnt_i(pc_fetch),
        .operands_o(operands_dec),
        .program_cnt_o(pc_dec),
        .rd_addr_i(rd_wb),
        .rd_data_i(alu_result_wb),
        .core_ctrl_i(core_ctrl_mem),
        .core_ctrl_o(core_ctrl_dec),
        .mul_div_req_o(),
        .mul_div_op_o(),
        .mul_div_valid_o()
    );

    // Forwarding Unit
    forwarding_unit u_forwarding (
        .rs1_decode(core_ctrl_dec.addr.rs1_addr),
        .rs2_decode(core_ctrl_dec.addr.rs2_addr),
        .rd_execute(core_ctrl_exe.addr.rd_addr),
        .rd_memory(core_ctrl_mem.addr.rd_addr),
        .rd_writeback(core_ctrl_wb.addr.rd_addr),
        .reg_write_exe(reg_write_exe),
        .reg_write_mem(reg_write_mem),
        .reg_write_wb(reg_write_wb),
        .result_execute(alu_result_exe),
        .result_memory(alu_result_mem),
        .result_writeback(alu_result_wb),
        .mem_read_mem(core_ctrl_mem.mem_ctrl.mem_sel),
        .mul_div_pending(mul_busy),
        .forward_a(forward_a),
        .forward_b(forward_b),
        .operand_a_fwd(forward_data_a),
        .operand_b_fwd(forward_data_b)
    );

    // Stall Logic
    hazard_detection_unit u_hazard_detection (
        .rs1_dec(core_ctrl_dec.addr.rs1_addr),
        .rs2_dec(core_ctrl_dec.addr.rs2_addr),
        .rd_exe(core_ctrl_exe.addr.rd_addr),
        .rd_mem(core_ctrl_mem.addr.rd_addr),
        .mem_read_exe(core_ctrl_exe.mem_ctrl.mem_sel),
        .mem_read_mem(core_ctrl_mem.mem_ctrl.mem_sel),
        .mul_div_busy(mul_busy),
        .stall(stall_comb)
    );

    // Register stall signal to prevent combinational loops in the top-level pipeline
    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            stall_r <= 1'b0;
        end else begin
            stall_r <= stall_comb;
        end
    end

    // Execute Unit with Forwarding
    core_execution u_core_execution (
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .stall_i(stall_r),
        .operands_i(operands_fwd),
        .core_ctrl_i(core_ctrl_dec),
        .program_cnt_i(pc_dec),
        .core_ctrl_o(core_ctrl_exe),
        .alu_result_o(alu_result_exe),
        .csr_en_o(csr_en),
        .csr_op_o(csr_op),
        .csr_addr_o(csr_addr),
        .csr_wdata_o(csr_wdata),
        .csr_rdata_i(csr_rdata),
        .csr_valid_i(csr_valid),
        .mul_busy_o(mul_busy),
        .exception_o(exception),
        .exc_cause_o(exc_cause),
        .exc_pc_o(exc_pc),
        .exc_tval_o(exc_tval),
        .mret_o(mret),
        .sret_o(sret)
    );

    // Memory Unit
    core_mem u_core_mem (
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .stall_i(stall_r),
        .core_ctrl_i(core_ctrl_exe),
        .alu_result_i(alu_result_exe),
        .operands_b_i(operands_fwd.op_b),
        .core_ctrl_o(core_ctrl_mem),
        .alu_result_o(alu_result_mem),
        .mem_rdata_o(rd_mem_data),
        .data_mem_req_o(data_mem_req_o),
        .data_mem_grnt_i(data_mem_grnt_i),
        .data_mem_addr_o(data_mem_addr_o),
        .data_mem_rdata_i(data_mem_rdata_i),
        .data_mem_wdata_o(data_mem_wdata_o),
        .data_mem_valid_o(data_mem_valid_o),
        .data_mem_ren_o(data_mem_ren_o),
        .data_mem_wen_o(data_mem_wen_o)
    );

    // Writeback Unit
    core_writeback u_core_writeback (
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .stall_i(stall_r),
        .mem_read_data_i(rd_mem_data),
        .alu_result_i(alu_result_mem),
        .core_ctrl_i(core_ctrl_mem),
        .core_ctrl_o(core_ctrl_wb),
        .wb_result_o(alu_result_wb)
    );

    // CSR Unit
    csr_unit u_csr_unit (
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .csr_en_i(csr_en),
        .csr_op_i(csr_op),
        .csr_addr_i(csr_addr),
        .csr_wdata_i(csr_wdata),
        .csr_rdata_o(csr_rdata),
        .csr_valid_o(csr_valid),
        .exception_i(exception),
        .exc_cause_i(exc_cause),
        .exc_pc_i(exc_pc),
        .exc_tval_i(exc_tval),
        .mret_i(mret),
        .sret_i(sret),
        .priv_level_o(priv_level),
        .trap_vector_o(trap_vector),
        .ext_interrupt_i(1'b0),    // TODO: connect external interrupt
        .timer_interrupt_i(1'b0),  // TODO: connect timer interrupt
        .sw_interrupt_i(1'b0)      // TODO: connect software interrupt
    );

endmodule : core