// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91

/***************************************************************************************
File name     : forwarding_unit.sv
Project       : Auriga
Language      : SystemVerilog
Description   : Operand forwarding for the Auriga core.

  The instruction in R1 (decode out) is about to execute. Its register operands were
  read from the register file when it was decoded, so any older instruction that has not
  yet updated the register file must supply the value instead. Producers are examined
  from the newest to the oldest:

      R2 (execute out)    ALU / jump-link / CSR / multiply result
      R3 (memory out)     ALU result, or the load data for a load
      R4 (writeback)      final result selected for the register file

  A load in R2 is never a forwarding source: its data is only returned during the
  following cycle. The hazard unit prevents a consumer from reaching R1 behind a load.
***************************************************************************************/

import core_pkg::*;

module forwarding_unit (
    input  core_ctrl_t    decode_ctrl_i,        // R1: the instruction about to execute
    input  core_ctrl_t    execute_ctrl_i,       // R2
    input  core_ctrl_t    memory_ctrl_i,        // R3
    input  core_ctrl_t    writeback_ctrl_i,     // R4
    input  operands_t     operands_i,           // Operands read at decode
    input  logic [31:0]   result_execute_i,     // R2 result
    input  logic [31:0]   result_memory_i,      // R3 result (load data for loads)
    input  logic [31:0]   result_writeback_i,   // R4 result
    output operands_t     operands_o
);

    logic        forward_a_valid;
    logic        forward_b_valid;
    logic [31:0] operand_a_fwd;
    logic [31:0] operand_b_fwd;

    function automatic logic provides(input core_ctrl_t producer,
                                      input logic [4:0] source);
        return producer.reg_write_en &&
               (producer.operand_ctrl.rd_addr != 5'd0) &&
               (producer.operand_ctrl.rd_addr == source);
    endfunction

    // A load in R2 cannot forward; see the module description.
    function automatic logic execute_can_forward(input core_ctrl_t producer,
                                                 input logic [4:0] source);
        return provides(producer, source) && !producer.mem_ctrl.load_sel;
    endfunction

    always_comb begin
        forward_a_valid = 1'b1;
        if (execute_can_forward(execute_ctrl_i, decode_ctrl_i.addr.rs1_addr))
            operand_a_fwd = result_execute_i;
        else if (provides(memory_ctrl_i, decode_ctrl_i.addr.rs1_addr))
            operand_a_fwd = result_memory_i;
        else if (provides(writeback_ctrl_i, decode_ctrl_i.addr.rs1_addr))
            operand_a_fwd = result_writeback_i;
        else begin
            forward_a_valid = 1'b0;
            operand_a_fwd = 32'b0;
        end
    end

    always_comb begin
        forward_b_valid = 1'b1;
        if (execute_can_forward(execute_ctrl_i, decode_ctrl_i.addr.rs2_addr))
            operand_b_fwd = result_execute_i;
        else if (provides(memory_ctrl_i, decode_ctrl_i.addr.rs2_addr))
            operand_b_fwd = result_memory_i;
        else if (provides(writeback_ctrl_i, decode_ctrl_i.addr.rs2_addr))
            operand_b_fwd = result_writeback_i;
        else begin
            forward_b_valid = 1'b0;
            operand_b_fwd = 32'b0;
        end
    end

    always_comb begin
        operands_o = operands_i;
        if (forward_a_valid &&
            decode_ctrl_i.operand_ctrl.op_mux_sel_0 == REG_OPERAND)
            operands_o.op_a = operand_a_fwd;
        if (forward_b_valid &&
            decode_ctrl_i.operand_ctrl.op_mux_sel_1 == REG_OPERAND)
            operands_o.op_b = operand_b_fwd;
        // Store data (and the multiply/divide operands) are rs1/rs2 values.
        if (forward_b_valid)
            operands_o.store_data = operand_b_fwd;
    end

endmodule : forwarding_unit
