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
File name     : core_mem.sv
Project       : Auriga
Language      : SystemVerilog
Description   : Core memory interface for handling load/store instructions in RISC-V.
                - Implements support for LB, SB, LBU, LH, SH, LHU, LW, SW instructions.
                - Manages memory read/write requests via the data memory interface.
                - Performs byte/half-word/word alignment and sign/zero extension for loads.
                - Handles memory writes with correct byte enables for stores.

Key Features:
    - Calculates effective memory address from ALU result.
    - Performs memory read/write operations with correct alignment.
    - Supports byte/half-word/word operations with sign/zero extension for loads.
    - Interacts with the pipeline and data memory interface seamlessly.

Load Instructions:
    - LB  : Load Byte (sign-extended)
    - LBU : Load Byte Unsigned (zero-extended)
    - LH  : Load Half-Word (sign-extended)
    - LHU : Load Half-Word Unsigned (zero-extended)
    - LW  : Load Word (32-bit word)

Store Instructions:
    - SB  : Store Byte
    - SH  : Store Half-Word
    - SW  : Store Word (32-bit word)

***************************************************************************************/
import core_pkg::*; // Import package containing core-specific types and constants.

module core_mem(
    input  logic           clk_i,           // Clock
    input  logic           arst_ni,         // Asynchronous reset
    input  core_ctrl_t     core_ctrl_i,     // Core control input
    input  logic [31:0]    alu_result_i,    // ALU result (address)
    input  logic [31:0]    operands_b_i,    // Operand B for store data
    input  logic                  stall_i,           // stalling

    output core_ctrl_t     core_ctrl_o,     // Core control output
    output logic [31:0]    alu_result_o,    // ALU result output
    output logic [31:0]    mem_rdata_o,     // Memory read data

    // Data Memory Interface
    output logic           data_mem_req_o,  // Data memory request
    input  logic           data_mem_grnt_i, // Data memory grant
    output logic [31:0]    data_mem_addr_o, // Data memory address
    input  logic [31:0]    data_mem_rdata_i,// Data memory read data
    output logic [31:0]    data_mem_wdata_o,// Data memory write data
    output logic [3:0]     data_mem_wstrb_o,// Byte lane write enables
    output logic           data_mem_valid_o,// Data memory valid
    output logic           data_mem_ren_o,  // Data memory read enable
    output logic           data_mem_wen_o,  // Data memory write enable
    output logic           memory_stall_o // Request is waiting for a grant
);

    // Internal signals
    logic [31:0] mem_rdata;
    logic [31:0] mem_rdata_q;
    logic [31:0] load_data;

    // Pass-through control and ALU results
    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            core_ctrl_o  <= '0;
            alu_result_o <= '0;
            mem_rdata_q  <= '0;
        end else begin
            if (!stall_i) begin
                core_ctrl_o  <= core_ctrl_i;
                alu_result_o <= alu_result_i;
                mem_rdata_q  <= mem_rdata;
            end
        end
    end

    // Memory Request Logic
    always_comb begin
        // Default assignments
        data_mem_req_o    = 1'b0;
        data_mem_valid_o  = 1'b0;
        data_mem_ren_o    = 1'b0;
        data_mem_wen_o    = 1'b0;
        data_mem_wstrb_o  = 4'b0000;
        data_mem_addr_o   = alu_result_i;
        data_mem_wdata_o  = operands_b_i;

        if (core_ctrl_i.valid && core_ctrl_i.mem_ctrl.mem_sel) begin
            data_mem_req_o = 1'b1;
            data_mem_valid_o = 1'b1;
            data_mem_wen_o = core_ctrl_i.mem_ctrl.store_sel;
            data_mem_ren_o = core_ctrl_i.mem_ctrl.load_sel;
            if (core_ctrl_i.mem_ctrl.store_sel) begin
                case (core_ctrl_i.mem_ctrl.mem_op)
                    LB_SB: begin
                        data_mem_wstrb_o = 4'b0001 << alu_result_i[1:0];
                        data_mem_wdata_o = operands_b_i << (8 * alu_result_i[1:0]);
                    end
                    LH_SH: begin
                        data_mem_wstrb_o = 4'b0011 << {alu_result_i[1], 1'b0};
                        data_mem_wdata_o = operands_b_i << (16 * alu_result_i[1]);
                    end
                    LW_SW: data_mem_wstrb_o = 4'b1111;
                    default: begin
                        data_mem_wen_o = 1'b0;
                        data_mem_req_o = 1'b0;
                        data_mem_valid_o = 1'b0;
                    end
                endcase
            end
        end
    end

    // Select the addressed byte or halfword from the aligned bus word.
    always_comb begin
        load_data = data_mem_rdata_i >> (8 * alu_result_i[1:0]);
        case (core_ctrl_i.mem_ctrl.mem_op)
            LB_SB: mem_rdata = {{24{load_data[7]}}, load_data[7:0]};
            LBU:   mem_rdata = {24'b0, load_data[7:0]};
            LH_SH: begin
                load_data = data_mem_rdata_i >> (16 * alu_result_i[1]);
                mem_rdata = {{16{load_data[15]}}, load_data[15:0]};
            end
            LHU: begin
                load_data = data_mem_rdata_i >> (16 * alu_result_i[1]);
                mem_rdata = {16'b0, load_data[15:0]};
            end
            LW_SW: mem_rdata = data_mem_rdata_i;
            default: mem_rdata = 32'b0;
        endcase
    end

    // Assign Read Data to Output
    assign mem_rdata_o = mem_rdata_q;
    assign memory_stall_o = data_mem_req_o && !data_mem_grnt_i;

    // Assertions for Formal Verification
    // Assertion 1: Ensure memory read data is correctly sign-extended for LB
    property mem_read_lb_sign_extend;
        @(posedge clk_i) disable iff (!arst_ni || !core_ctrl_i.mem_ctrl.load_sel ||
                          core_ctrl_i.mem_ctrl.mem_op != LB_SB)
        (core_ctrl_i.mem_ctrl.mem_sel && core_ctrl_i.mem_ctrl.load_sel) |->
            (mem_rdata == {{24{load_data[7]}}, load_data[7:0]});
    endproperty
    assert property (mem_read_lb_sign_extend)
        else $error("Memory read data not correctly sign-extended for LB.");

    // Assertion 2: Ensure memory read data is correctly zero-extended for LBU
    property mem_read_lbu_zero_extend;
        @(posedge clk_i) disable iff (!arst_ni || !core_ctrl_i.mem_ctrl.load_sel ||
                                      core_ctrl_i.mem_ctrl.mem_op != LBU)
        (core_ctrl_i.mem_ctrl.mem_sel && core_ctrl_i.mem_ctrl.load_sel) |->
            (mem_rdata == {24'b0, load_data[7:0]});
    endproperty
    assert property (mem_read_lbu_zero_extend)
        else $error("Memory read data not correctly zero-extended for LBU.");

    // Assertion 3: Ensure memory read data is correctly sign-extended for LH
    property mem_read_lh_sign_extend;
        @(posedge clk_i) disable iff (!arst_ni || !core_ctrl_i.mem_ctrl.load_sel ||
                                      core_ctrl_i.mem_ctrl.mem_op != LH_SH)
        (core_ctrl_i.mem_ctrl.mem_sel && core_ctrl_i.mem_ctrl.load_sel) |->
            (mem_rdata == {{16{load_data[15]}}, load_data[15:0]});
    endproperty
    assert property (mem_read_lh_sign_extend)
        else $error("Memory read data not correctly sign-extended for LH.");

    // Assertion 4: Ensure memory read data is correctly zero-extended for LHU
    property mem_read_lhu_zero_extend;
        @(posedge clk_i) disable iff (!arst_ni || !core_ctrl_i.mem_ctrl.load_sel ||
                                      core_ctrl_i.mem_ctrl.mem_op != LHU)
        (core_ctrl_i.mem_ctrl.mem_sel && core_ctrl_i.mem_ctrl.load_sel) |->
            (mem_rdata == {16'b0, load_data[15:0]});
    endproperty
    assert property (mem_read_lhu_zero_extend)
        else $error("Memory read data not correctly zero-extended for LHU.");

    // Assertion 5: Ensure memory read data is correctly loaded for LW
    property mem_read_lw;
        @(posedge clk_i) disable iff (!arst_ni || !core_ctrl_i.mem_ctrl.load_sel ||
                                      core_ctrl_i.mem_ctrl.mem_op != LW_SW)
        (core_ctrl_i.mem_ctrl.mem_sel && core_ctrl_i.mem_ctrl.load_sel) |->
            (mem_rdata == data_mem_rdata_i);
    endproperty
    assert property (mem_read_lw)
        else $error("Memory read data not correctly loaded for LW.");

endmodule
