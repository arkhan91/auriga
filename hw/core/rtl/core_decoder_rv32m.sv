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
File name     : core_decoder_rv32m.sv
Project       : Auriga
Language      : SystemVerilog
Description   : Enhanced Core decoder for RV32IMC instruction set
                - Decodes all standard RV32I instructions
                - Decodes M extension (multiply/divide) instructions
                - Decodes C extension (compressed) through external decompression
                - Decodes S/R system and supervisor instructions
                - Improved control signal generation
                - Better immediate decoding and operand selection
***************************************************************************************/

import core_pkg::*;

module core_decoder_rv32m (
    input  logic                  clk_i,              // Clock signal
    input  logic                  arst_ni,            // Asynchronous reset (active low)
    input  logic                  stall_i,            // Stalling signal
    input  logic                  flush_i,
    input  logic                  instruction_valid_i,
    input  logic [31:0]           instruction_i,      // 32-bit instruction input
    input  logic [31:0]           program_cnt_i,      // Program counter input
    input  logic [4:0]            rd_addr_i,          // Write-back destination register address
    input  logic [31:0]           rd_data_i,          // Write-back data
    input  core_ctrl_t            core_ctrl_i,        // Input control signals
    input  logic                  debug_gpr_we_i,
    input  logic [4:0]            debug_gpr_addr_i,
    input  logic [31:0]           debug_gpr_wdata_i,
    output logic [31:0]           debug_gpr_rdata_o,

    output operands_t             operands_o,         // Registered decode-stage operands
    output logic [31:0]           program_cnt_o,      // Program counter output
    output core_ctrl_t            core_ctrl_o,        // Output control signals
    output logic                  mul_div_req_o,      // Multiply/divide request
    output mul_op_t               mul_div_op_o,       // Multiply/divide operation
    output logic                  mul_div_valid_o     // Multiply/divide input valid
);

    // Internal Signals
    logic [31:0] rs1_data, rs2_data;                 // Register source data
    logic [31:0] rs1_data_fwd, rs2_data_fwd;
    opcode_t     opcode;                             // Opcode of the instruction
    alu_op_t     alu_op;                             // ALU operation type
    mul_op_t     mul_op;                             // Multiply/divide operation type
    mem_op_t     mem_op;                             // Memory operation type
    branch_op_t  branch_op;                          // Branch operation type

    core_ctrl_t     core_ctrl_d, core_ctrl_q;        // Core control signals
    operands_t     operands_d;
    alu_ctrl_t      alu_ctrl;                        // ALU control signals
    mem_ctrl_t      mem_ctrl;                        // Memory control signals
    branch_ctrl_t   branch_ctrl;                     // Branch control signals
    operand_ctrl_t  operand_ctrl;                    // Operand control signals

    reg_addr_t      regfile_addr;                    // Register file addresses
    logic [31:0]    imm_full;                        // Full immediate value
    logic [31:0]    program_cnt_q;                   // Program counter (sequential)

    logic           is_mul_div;                      // M extension instruction detected
    logic           is_mul;                          // Multiplication detected
    logic           is_div;                          // Division detected

    // ========================
    // Instruction Field Extraction
    // ========================
    assign opcode    = opcode_t'(instruction_i[6:0]);
    assign alu_op    = alu_op_t'(instruction_i[14:12]);
    assign mem_op    = mem_op_t'(instruction_i[14:12]);
    assign branch_op = branch_op_t'(instruction_i[14:12]);

    // M extension: check funct7 = 0000001, opcode = 0110011
    assign is_mul_div = (instruction_i[31:25] == 7'b0000001) && (opcode == OP_TYPE);

    // Determine M operation type
    always_comb begin
        mul_op = MUL;  // Default
        is_mul = 1'b0;
        is_div = 1'b0;

        if (is_mul_div) begin
            case (instruction_i[14:12])
                3'b000: begin
                    mul_op = MUL;
                    is_mul = 1'b1;
                end
                3'b001: begin
                    mul_op = MULH;
                    is_mul = 1'b1;
                end
                3'b010: begin
                    mul_op = MULHSU;
                    is_mul = 1'b1;
                end
                3'b011: begin
                    mul_op = MULHU;
                    is_mul = 1'b1;
                end
                3'b100: begin
                    mul_op = DIV;
                    is_div = 1'b1;
                end
                3'b101: begin
                    mul_op = DIVU;
                    is_div = 1'b1;
                end
                3'b110: begin
                    mul_op = REM;
                    is_div = 1'b1;
                end
                3'b111: begin
                    mul_op = REMU;
                    is_div = 1'b1;
                end
                default: begin
                    mul_op = MUL;
                end
            endcase
        end
    end

    // ========================
    // Immediate Decoding Function
    // ========================
    function automatic logic [31:0] decode_immediate(input logic [31:0] instruction);
        logic [31:0] imm;

        case (instruction[6:0])
            // I-type immediate
            OP_IMM_TYPE, LOAD_TYPE, JALR_TYPE:
                imm = {{20{instruction[31]}}, instruction[31:20]};

            // S-type immediate
            STORE_TYPE:
                imm = {{20{instruction[31]}}, instruction[31:25], instruction[11:7]};

            // B-type immediate
            BRANCH_TYPE:
                  imm = {{20{instruction[31]}}, instruction[7],
                      instruction[30:25], instruction[11:8], 1'b0};

            // U-type immediate
            LUI_TYPE, AUIPC_TYPE:
                imm = {instruction[31:12], 12'b0};

            // J-type immediate
            JAL_TYPE:
                  imm = {{12{instruction[31]}}, instruction[19:12], instruction[20],
                      instruction[30:21], 1'b0};

            default: imm = '0;
        endcase
        return imm;
    endfunction

    assign imm_full = decode_immediate(instruction_i);

    // ========================
    // Register File Instantiation
    // ========================
    core_regfile u_core_regfile (
        .clk_i       (clk_i),
        .arst_ni     (arst_ni),
        .stall_i     (stall_i),
        .rsrc0_addr_i(regfile_addr.rs1_addr),
        .rsrc0_data_o(rs1_data),
        .rsrc1_addr_i(regfile_addr.rs2_addr),
        .rsrc1_data_o(rs2_data),
        .rdes_we_i   (core_ctrl_i.reg_write_en),
        .rdes_addr_i (rd_addr_i),
        .rdes_data_i (rd_data_i),
        .debug_we_i  (debug_gpr_we_i),
        .debug_addr_i(debug_gpr_addr_i),
        .debug_data_i(debug_gpr_wdata_i),
        .debug_rdata_o(debug_gpr_rdata_o)
    );

    always_comb begin
        rs1_data_fwd = rs1_data;
        rs2_data_fwd = rs2_data;
        if (core_ctrl_i.reg_write_en && rd_addr_i != 5'b0) begin
            if (rd_addr_i == regfile_addr.rs1_addr && regfile_addr.rs1_addr != 5'b0)
                rs1_data_fwd = rd_data_i;
            if (rd_addr_i == regfile_addr.rs2_addr && regfile_addr.rs2_addr != 5'b0)
                rs2_data_fwd = rd_data_i;
        end
    end

    always_comb begin
        operands_d = '0;
        operands_d.op_a = (operand_ctrl.op_mux_sel_0 == REG_OPERAND) ? rs1_data_fwd :
                          (operand_ctrl.op_mux_sel_0 == IMEDATE) ? imm_full :
                          (operand_ctrl.op_mux_sel_0 == PC_OPERAND) ? program_cnt_i :
                          32'b0;
        operands_d.op_b = (operand_ctrl.op_mux_sel_1 == REG_OPERAND) ? rs2_data_fwd :
                          (operand_ctrl.op_mux_sel_1 == IMEDATE) ? imm_full :
                          (operand_ctrl.op_mux_sel_1 == PC_OPERAND) ? program_cnt_i :
                          32'b0;
        operands_d.store_data = rs2_data_fwd;
        operands_d.sign_extended = imm_full;
        if (is_mul_div) begin
            operands_d.op_a = rs1_data_fwd;
            operands_d.op_b = rs2_data_fwd;
        end
    end

    // ========================
    // Decode Register Addresses
    // ========================
    always_comb begin
        regfile_addr = '0;
        regfile_addr.rs1_addr = instruction_i[19:15];
        regfile_addr.rs2_addr = instruction_i[24:20];
        regfile_addr.rd_addr  = instruction_i[11:7];
    end

    // ========================
    // Main Instruction Decoder
    // ========================
    always_comb begin
        // Default assignments
        core_ctrl_d        = '0;
        alu_ctrl           = '0;
        operand_ctrl       = '0;
        mem_ctrl           = '0;
        branch_ctrl        = '0;
        core_ctrl_d.illegal_inst = 1'b1;
        core_ctrl_d.csr_ctrl = '{csr_op: CSR_NOP, csr_addr: 12'b0, csr_data: 32'b0};
        core_ctrl_d.mul_ctrl = '{mul_op: MUL, mul_en: 1'b0};

        mul_div_valid_o    = 1'b0;
        mul_div_req_o      = 1'b0;
        mul_div_op_o       = MUL;

        unique case (opcode)
            // ========================
            // Load Instructions
            // ========================
            LOAD_TYPE: begin
                operand_ctrl.op_mux_sel_0 = REG_OPERAND;
                operand_ctrl.op_mux_sel_1 = IMEDATE;
                alu_ctrl.alu_sel          = 1'b1;
                alu_ctrl.alu_op           = ADD_SUB;
                mem_ctrl.mem_sel          = 1'b1;
                mem_ctrl.load_sel         = 1'b1;
                mem_ctrl.mem_op           = mem_op;
                core_ctrl_d.reg_write_en = 1'b1;
                core_ctrl_d.illegal_inst  = 1'b0;
            end

            // ========================
            // Store Instructions
            // ========================
            STORE_TYPE: begin
                operand_ctrl.op_mux_sel_0 = REG_OPERAND;
                operand_ctrl.op_mux_sel_1 = IMEDATE;
                alu_ctrl.alu_sel          = 1'b1;
                alu_ctrl.alu_op           = ADD_SUB;
                mem_ctrl.mem_sel          = 1'b1;
                mem_ctrl.store_sel        = 1'b1;
                mem_ctrl.mem_op           = mem_op;
                core_ctrl_d.illegal_inst  = 1'b0;
            end

            // ========================
            // Register-Immediate Operations
            // ========================
            OP_IMM_TYPE: begin
                operand_ctrl.op_mux_sel_0 = REG_OPERAND;
                operand_ctrl.op_mux_sel_1 = IMEDATE;
                alu_ctrl.alu_sel          = 1'b1;
                alu_ctrl.alu_op           = alu_op;
                alu_ctrl.invert           = instruction_i[30];
                core_ctrl_d.reg_write_en = 1'b1;
                core_ctrl_d.illegal_inst  = 1'b0;
            end

            // ========================
            // Register-Register Operations (includes M extension)
            // ========================
            OP_TYPE: begin
                if (is_mul_div) begin
                    mul_div_valid_o = 1'b1;
                    mul_div_req_o   = 1'b1;
                    mul_div_op_o    = mul_op;
                    alu_ctrl.alu_sel = 1'b0;
                    core_ctrl_d.mul_ctrl.mul_en = 1'b1;
                    core_ctrl_d.mul_ctrl.mul_op = mul_op;
                    core_ctrl_d.reg_write_en = 1'b1;
                    core_ctrl_d.illegal_inst = 1'b0;
                end else begin
                    operand_ctrl.op_mux_sel_0 = REG_OPERAND;
                    operand_ctrl.op_mux_sel_1 = REG_OPERAND;
                    alu_ctrl.alu_sel          = 1'b1;
                    alu_ctrl.alu_op           = alu_op;
                    alu_ctrl.invert           = instruction_i[30];
                    core_ctrl_d.reg_write_en = 1'b1;
                    core_ctrl_d.illegal_inst  = 1'b0;
                end
            end

            // ========================
            // Branch Instructions
            // ========================
            BRANCH_TYPE: begin
                operand_ctrl.op_mux_sel_0 = REG_OPERAND;
                operand_ctrl.op_mux_sel_1 = REG_OPERAND;
                branch_ctrl.branch_sel    = 1'b1;
                branch_ctrl.branch_op     = branch_op;
                core_ctrl_d.illegal_inst  = 1'b0;
            end

            // ========================
            // Jump Instructions
            // ========================
            JAL_TYPE: begin
                operand_ctrl.op_mux_sel_0 = REG_OPERAND;
                operand_ctrl.op_mux_sel_1 = IMEDATE;
                alu_ctrl.alu_sel          = 1'b1;
                alu_ctrl.alu_op           = ADD_SUB;
                core_ctrl_d.reg_write_en  = 1'b1;
                core_ctrl_d.illegal_inst  = 1'b0;
            end

            JALR_TYPE: begin
                operand_ctrl.op_mux_sel_0 = REG_OPERAND;
                operand_ctrl.op_mux_sel_1 = IMEDATE;
                alu_ctrl.alu_sel          = 1'b1;
                alu_ctrl.alu_op           = ADD_SUB;
                core_ctrl_d.reg_write_en  = 1'b1;
                core_ctrl_d.illegal_inst  = 1'b0;
            end

            // ========================
            // Upper Immediate Instructions
            // ========================
            LUI_TYPE: begin
                operand_ctrl.op_mux_sel_0 = IMEDATE;
                operand_ctrl.op_mux_sel_1 = BYPASS;
                alu_ctrl.alu_sel          = 1'b1;
                alu_ctrl.alu_op           = ADD_SUB;
                core_ctrl_d.reg_write_en  = 1'b1;
                core_ctrl_d.illegal_inst  = 1'b0;
            end

            AUIPC_TYPE: begin
                operand_ctrl.op_mux_sel_0 = PC_OPERAND;
                operand_ctrl.op_mux_sel_1 = IMEDATE;
                alu_ctrl.alu_sel          = 1'b1;
                alu_ctrl.alu_op           = ADD_SUB;
                core_ctrl_d.reg_write_en  = 1'b1;
                core_ctrl_d.illegal_inst  = 1'b0;
            end

            // ========================
            // System/CSR Instructions
            // ========================
            SYSTEM_TYPE: begin
                alu_ctrl.alu_sel = 1'b0;
                core_ctrl_d.illegal_inst  = 1'b0;

                unique case (instruction_i[14:12])
                    3'b000: begin
                        // ECALL/EBREAK/MRET/SRET
                        if (instruction_i[31:20] == 12'h000) begin
                            // ECALL
                            core_ctrl_d.sys_op = SYS_ECALL;
                        end else if (instruction_i[31:20] == 12'h001) begin
                            // EBREAK
                            core_ctrl_d.sys_op = SYS_EBREAK;
                        end else if (instruction_i[31:20] == 12'h302) begin
                            // MRET
                            core_ctrl_d.sys_op = SYS_MRET;
                        end else if (instruction_i[31:20] == 12'h102) begin
                            // SRET
                            core_ctrl_d.sys_op = SYS_SRET;
                        end else begin
                            core_ctrl_d.illegal_inst = 1'b1;
                        end
                    end

                    3'b001: begin // CSRRW
                        core_ctrl_d.csr_ctrl.csr_op = CSRRW;
                        core_ctrl_d.csr_ctrl.csr_addr = instruction_i[31:20];
                        core_ctrl_d.reg_write_en = 1'b1;
                    end
                    3'b010: begin // CSRRS
                        core_ctrl_d.csr_ctrl.csr_op = CSRRS;
                        core_ctrl_d.csr_ctrl.csr_addr = instruction_i[31:20];
                        core_ctrl_d.reg_write_en = 1'b1;
                    end
                    3'b011: begin // CSRRC
                        core_ctrl_d.csr_ctrl.csr_op = CSRRC;
                        core_ctrl_d.csr_ctrl.csr_addr = instruction_i[31:20];
                        core_ctrl_d.reg_write_en = 1'b1;
                    end
                    3'b101: begin // CSRRWI
                        core_ctrl_d.csr_ctrl.csr_op = CSRRWI;
                        core_ctrl_d.csr_ctrl.csr_addr = instruction_i[31:20];
                        core_ctrl_d.reg_write_en = 1'b1;
                    end
                    3'b110: begin // CSRRSI
                        core_ctrl_d.csr_ctrl.csr_op = CSRRSI;
                        core_ctrl_d.csr_ctrl.csr_addr = instruction_i[31:20];
                        core_ctrl_d.reg_write_en = 1'b1;
                    end
                    3'b111: begin // CSRRCI
                        core_ctrl_d.csr_ctrl.csr_op = CSRRCI;
                        core_ctrl_d.csr_ctrl.csr_addr = instruction_i[31:20];
                        core_ctrl_d.reg_write_en = 1'b1;
                    end
                    default: begin
                        core_ctrl_d.illegal_inst = 1'b1;
                    end
                endcase
            end

            // ========================
            // Fence Instructions
            // ========================
            FENCE: begin
                alu_ctrl.alu_sel = 1'b0;
                core_ctrl_d.illegal_inst = 1'b0;
            end

            default: begin
                // Illegal instruction
                core_ctrl_d.illegal_inst  = 1'b1;
            end
        endcase

        core_ctrl_d.alu_ctrl = alu_ctrl;
        core_ctrl_d.addr = regfile_addr;
        core_ctrl_d.mem_ctrl = mem_ctrl;
        core_ctrl_d.branch_ctrl = branch_ctrl;
        core_ctrl_d.operand_ctrl = operand_ctrl;
        core_ctrl_d.operand_ctrl.rd_addr = regfile_addr.rd_addr;
        core_ctrl_d.valid = instruction_valid_i;
        if (!instruction_valid_i)
            core_ctrl_d = '0;
    end

    // ========================
    // Pipeline Registers
    // ========================
    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            core_ctrl_q   <= '0;
            program_cnt_q <= '0;
            operands_o    <= '0;
        end else if (flush_i) begin
            core_ctrl_q   <= '0;
            program_cnt_q <= '0;
            operands_o    <= '0;
        end else begin
            if (!stall_i) begin
                core_ctrl_q   <= core_ctrl_d;
                program_cnt_q <= program_cnt_i;
                operands_o    <= operands_d;
            end
        end
    end

    assign core_ctrl_o = core_ctrl_q;
    assign program_cnt_o = program_cnt_q;

`ifdef FORMAL
    // =====================================================================================
    // Formal checks for core decoder coverage (Google Formal style):
    // Verify the decoder can produce legal response for RV32IMCSR, including illegal instruction
    // classification and all instruction groups.
    // =====================================================================================

    property p_decoder_generates_control;
        @(posedge clk_i) disable iff (!arst_ni)
        core_ctrl_o.illegal_inst || core_ctrl_o.mul_ctrl.mul_en ||
        core_ctrl_o.csr_ctrl.csr_op != 3'b000 ||
        core_ctrl_o.mem_ctrl.mem_sel || core_ctrl_o.branch_ctrl.branch_sel ||
        core_ctrl_o.operand_ctrl.op_mux_sel_0 != 2'b00 ||
        core_ctrl_o.operand_ctrl.op_mux_sel_1 != 2'b00;
    endproperty
    assert property (p_decoder_generates_control)
        else $error("core_decoder_rv32m: instruction is not categorized into a known class");

    // Covers for instruction classes ensuring all ISA groups are producible.
    cover property (@(posedge clk_i) disable iff (!arst_ni) opcode == LOAD_TYPE);
    cover property (@(posedge clk_i) disable iff (!arst_ni) opcode == STORE_TYPE);
    cover property (@(posedge clk_i) disable iff (!arst_ni) opcode == OP_IMM_TYPE);
    cover property (@(posedge clk_i) disable iff (!arst_ni) opcode == OP_TYPE);
    cover property (@(posedge clk_i) disable iff (!arst_ni) opcode == BRANCH_TYPE);
    cover property (@(posedge clk_i) disable iff (!arst_ni) opcode == JAL_TYPE);
    cover property (@(posedge clk_i) disable iff (!arst_ni) opcode == JALR_TYPE);
    cover property (@(posedge clk_i) disable iff (!arst_ni) opcode == LUI_TYPE);
    cover property (@(posedge clk_i) disable iff (!arst_ni) opcode == AUIPC_TYPE);
    cover property (@(posedge clk_i) disable iff (!arst_ni) opcode == SYSTEM_TYPE);
    cover property (@(posedge clk_i) disable iff (!arst_ni) opcode == FENCE);
    cover property (@(posedge clk_i) disable iff (!arst_ni) core_ctrl_o.illegal_inst);
`endif

endmodule : core_decoder_rv32m
