// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91

/***************************************************************************************
File name     : core_decoder_rv32m.sv
Project       : Auriga
Language      : SystemVerilog
Description   : Instruction decoder and register-file read stage for the RV32IM core.
                - Decodes RV32I, the M extension, Zicsr, MRET, WFI, FENCE/FENCE.I and
                  the Xauriga custom-0 operations (each optional by parameter).
                - Builds immediates, selects operands and reads the register file.
                - Flags every reserved or unsupported encoding in `illegal_inst`; the
                  execute stage turns the flag into an illegal-instruction trap.
***************************************************************************************/

import core_pkg::*;

module core_decoder_rv32m #(
    parameter int unsigned M_LEVEL      = 2,        // 0 none, 1 multiply only (Zmmul), 2 full M
    parameter bit          XAURIGA_EN   = 1'b1,     // Decode the Xauriga custom-0 operations
    parameter bit          RV32E_EN     = 1'b0,     // 16 registers: x16..x31 operands are illegal
    parameter bit          ZICSR_EN     = 1'b1,     // CSR instructions, MRET, WFI and FENCE.I
    parameter bit          REGFILE_RESET = 1'b1     // Clear the register file on reset
) (
    input  logic                  clk_i,              // Clock signal
    input  logic                  arst_ni,            // Asynchronous reset (active low)
    input  logic                  stall_i,            // Global stall: hold the decode register
    input  logic                  bubble_i,           // Insert a bubble into the decode register (load-use)
    input  logic                  flush_i,
    input  logic                  instruction_valid_i,
    input  logic [31:0]           instruction_i,      // 32-bit instruction input
    input  logic [31:0]           program_cnt_i,      // Program counter input
    input  prediction_t           prediction_i,       // Branch prediction made for this instruction
    input  logic [4:0]            rd_addr_i,          // Write-back destination register address
    input  logic [31:0]           rd_data_i,          // Write-back data
    input  core_ctrl_t            core_ctrl_i,        // Input control signals
    input  logic                  debug_gpr_we_i,
    input  logic [4:0]            debug_gpr_addr_i,
    input  logic [31:0]           debug_gpr_wdata_i,
    output logic [31:0]           debug_gpr_rdata_o,

    output logic [4:0]            rs1_hazard_addr_o,  // rs1 of the incoming instruction (0 if unused)
    output logic [4:0]            rs2_hazard_addr_o,  // rs2 of the incoming instruction (0 if unused)
    output operands_t             operands_o,         // Registered decode-stage operands
    output logic [31:0]           program_cnt_o,      // Program counter output
    output prediction_t           prediction_o,       // Registered branch prediction
    output logic [31:0]           instruction_o,      // Instruction held in the decode register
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

    // M extension: check funct7 = 0000001, opcode = 0110011. Multiply instructions need
    // M_LEVEL >= 1 (Zmmul); divide and remainder (funct3[2] set) need the full M (2).
    logic m_encoding;
    assign m_encoding = (M_LEVEL > 0) && (instruction_i[31:25] == 7'b0000001) && (opcode == OP_TYPE);
    assign is_mul_div = m_encoding && (M_LEVEL > 1 || !instruction_i[14]);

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

            // CSR immediate forms (CSRRWI/CSRRSI/CSRRCI): zero-extended 5-bit literal
            SYSTEM_TYPE:
                imm = {27'b0, instruction[19:15]};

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
    core_regfile #(
        .NUM_REGISTERS(RV32E_EN ? 16 : 32),
        .RESET(REGFILE_RESET)
    ) u_core_regfile (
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
    // `regfile_addr` carries the raw instruction fields for the register-file read
    // ports. The fields recorded in the pipeline control (`core_ctrl_d.addr`) and
    // used for hazard detection are zeroed when the instruction does not read the
    // register, so immediate bits are never mistaken for register dependences.
    logic uses_rs1;
    logic uses_rs2;
    logic xaur_unary;       // Xauriga operations that read rs1 only

    assign xaur_unary = (xaur_op_t'(instruction_i[14:12]) == XAUR_ABS) ||
                        (xaur_op_t'(instruction_i[14:12]) == XAUR_CLZ) ||
                        (xaur_op_t'(instruction_i[14:12]) == XAUR_CNT) ||
                        (xaur_op_t'(instruction_i[14:12]) == XAUR_REV8);

    always_comb begin
        uses_rs1 = 1'b0;
        uses_rs2 = 1'b0;
        case (opcode)
            LOAD_TYPE, OP_IMM_TYPE, JALR_TYPE: uses_rs1 = 1'b1;
            STORE_TYPE, BRANCH_TYPE, OP_TYPE: begin
                uses_rs1 = 1'b1;
                uses_rs2 = 1'b1;
            end
            CUSTOM0_TYPE: begin
                uses_rs1 = XAURIGA_EN;
                uses_rs2 = XAURIGA_EN && !xaur_unary;
            end
            // Register-form CSR instructions read rs1; the immediate forms carry
            // a 5-bit literal in the rs1 field.
            SYSTEM_TYPE: uses_rs1 = (instruction_i[14:12] == 3'b001) ||
                                    (instruction_i[14:12] == 3'b010) ||
                                    (instruction_i[14:12] == 3'b011);
            default: ;
        endcase
    end

    always_comb begin
        regfile_addr = '0;
        regfile_addr.rs1_addr = instruction_i[19:15];
        regfile_addr.rs2_addr = instruction_i[24:20];
        regfile_addr.rd_addr  = instruction_i[11:7];
    end

    assign rs1_hazard_addr_o = (instruction_valid_i && uses_rs1) ? instruction_i[19:15] : 5'd0;
    assign rs2_hazard_addr_o = (instruction_valid_i && uses_rs2) ? instruction_i[24:20] : 5'd0;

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
        core_ctrl_d.csr_ctrl = '{csr_op: CSR_NOP, csr_addr: 12'b0, csr_write: 1'b0};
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
                // funct3 = 011, 110 and 111 are RV64-only encodings.
                core_ctrl_d.illegal_inst  = !(mem_op inside {LB_SB, LH_SH, LW_SW, LBU, LHU});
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
                core_ctrl_d.illegal_inst  = !(mem_op inside {LB_SB, LH_SH, LW_SW});
            end

            // ========================
            // Register-Immediate Operations
            // ========================
            OP_IMM_TYPE: begin
                operand_ctrl.op_mux_sel_0 = REG_OPERAND;
                operand_ctrl.op_mux_sel_1 = IMEDATE;
                alu_ctrl.alu_sel          = 1'b1;
                alu_ctrl.alu_op           = alu_op;
                // Instruction bit 30 is part of the immediate for every OP-IMM form
                // except the right shifts, where it selects SRAI.
                alu_ctrl.invert           = (alu_op == SRL_SRA) && instruction_i[30];
                core_ctrl_d.reg_write_en = 1'b1;
                core_ctrl_d.illegal_inst  = 1'b0;
                // Shift-immediate encodings fix funct7 to 0000000 (0100000 for SRAI).
                if (alu_op == SLL && instruction_i[31:25] != 7'b0000000)
                    core_ctrl_d.illegal_inst = 1'b1;
                if (alu_op == SRL_SRA && instruction_i[31] |
                    (|instruction_i[29:25]))
                    core_ctrl_d.illegal_inst = 1'b1;
            end

            // ========================
            // Register-Register Operations (includes M extension)
            // ========================
            OP_TYPE: begin
                if (is_mul_div) begin
                    mul_div_valid_o = 1'b1;
                    mul_div_req_o   = 1'b1;
                    mul_div_op_o    = mul_op;
                    // rs1/rs2 must be marked as register operands so they can be forwarded.
                    operand_ctrl.op_mux_sel_0 = REG_OPERAND;
                    operand_ctrl.op_mux_sel_1 = REG_OPERAND;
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
                    // funct7[5] selects SUB (funct3 = 000) and SRA (funct3 = 101).
                    alu_ctrl.invert           = instruction_i[30];
                    core_ctrl_d.reg_write_en = 1'b1;
                    core_ctrl_d.illegal_inst  = 1'b0;
                    if (instruction_i[31] | (|instruction_i[29:25]))
                        core_ctrl_d.illegal_inst = 1'b1;
                    if (instruction_i[30] && alu_op != ADD_SUB && alu_op != SRL_SRA)
                        core_ctrl_d.illegal_inst = 1'b1;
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
                core_ctrl_d.illegal_inst  = !(branch_op inside {BEQ, BNE, BLT, BGE, BLTU, BGEU});
            end

            // ========================
            // Jump Instructions
            // ========================
            // The ALU produces pc + 4 as the link value and the redirect target.
            JAL_TYPE: begin
                operand_ctrl.op_mux_sel_0 = BYPASS;
                operand_ctrl.op_mux_sel_1 = BYPASS;
                branch_ctrl.branch_sel    = 1'b1;
                branch_ctrl.jump          = 1'b1;
                core_ctrl_d.reg_write_en  = 1'b1;
                core_ctrl_d.illegal_inst  = 1'b0;
            end

            JALR_TYPE: begin
                operand_ctrl.op_mux_sel_0 = REG_OPERAND;
                operand_ctrl.op_mux_sel_1 = IMEDATE;
                alu_ctrl.alu_sel          = 1'b1;
                alu_ctrl.alu_op           = ADD_SUB;
                branch_ctrl.branch_sel    = 1'b1;
                branch_ctrl.jump          = 1'b1;
                branch_ctrl.jalr          = 1'b1;
                core_ctrl_d.reg_write_en  = 1'b1;
                core_ctrl_d.illegal_inst  = (alu_op != ADD_SUB);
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
                // Operand A is rs1 for CSRRW/S/C and the zero-extended literal for the
                // immediate forms (selected through imm_full).
                operand_ctrl.op_mux_sel_0 = instruction_i[14] ? IMEDATE : REG_OPERAND;

                unique case (instruction_i[14:12])
                    3'b000: begin
                        // ECALL, EBREAK, MRET and WFI need rd = rs1 = 0
                        core_ctrl_d.illegal_inst = 1'b1;
                        if (instruction_i[19:7] == 13'b0) begin
                            case (instruction_i[31:20])
                                12'h000: begin
                                    core_ctrl_d.sys_op = SYS_ECALL;
                                    core_ctrl_d.illegal_inst = 1'b0;
                                end
                                12'h001: begin
                                    core_ctrl_d.sys_op = SYS_EBREAK;
                                    core_ctrl_d.illegal_inst = 1'b0;
                                end
                                12'h302: begin
                                    core_ctrl_d.sys_op = SYS_MRET;
                                    core_ctrl_d.illegal_inst = 1'b0;
                                end
                                // WFI: the core sleeps once it leaves execute (see core.sv).
                                12'h105: begin
                                    core_ctrl_d.sys_op = ZICSR_EN ? SYS_WFI : SYS_NONE;
                                    core_ctrl_d.illegal_inst = !ZICSR_EN;
                                end
                                default: ;
                            endcase
                        end
                    end

                    3'b001: begin // CSRRW
                        core_ctrl_d.csr_ctrl.csr_op = CSRRW;
                        core_ctrl_d.csr_ctrl.csr_addr = instruction_i[31:20];
                        core_ctrl_d.csr_ctrl.csr_write = 1'b1;
                        core_ctrl_d.reg_write_en = 1'b1;
                    end
                    3'b010: begin // CSRRS
                        core_ctrl_d.csr_ctrl.csr_op = CSRRS;
                        core_ctrl_d.csr_ctrl.csr_addr = instruction_i[31:20];
                        core_ctrl_d.csr_ctrl.csr_write = (instruction_i[19:15] != 5'd0);
                        core_ctrl_d.reg_write_en = 1'b1;
                    end
                    3'b011: begin // CSRRC
                        core_ctrl_d.csr_ctrl.csr_op = CSRRC;
                        core_ctrl_d.csr_ctrl.csr_addr = instruction_i[31:20];
                        core_ctrl_d.csr_ctrl.csr_write = (instruction_i[19:15] != 5'd0);
                        core_ctrl_d.reg_write_en = 1'b1;
                    end
                    3'b101: begin // CSRRWI
                        core_ctrl_d.csr_ctrl.csr_op = CSRRWI;
                        core_ctrl_d.csr_ctrl.csr_addr = instruction_i[31:20];
                        core_ctrl_d.csr_ctrl.csr_write = 1'b1;
                        core_ctrl_d.reg_write_en = 1'b1;
                    end
                    3'b110: begin // CSRRSI
                        core_ctrl_d.csr_ctrl.csr_op = CSRRSI;
                        core_ctrl_d.csr_ctrl.csr_addr = instruction_i[31:20];
                        core_ctrl_d.csr_ctrl.csr_write = (instruction_i[19:15] != 5'd0);
                        core_ctrl_d.reg_write_en = 1'b1;
                    end
                    3'b111: begin // CSRRCI
                        core_ctrl_d.csr_ctrl.csr_op = CSRRCI;
                        core_ctrl_d.csr_ctrl.csr_addr = instruction_i[31:20];
                        core_ctrl_d.csr_ctrl.csr_write = (instruction_i[19:15] != 5'd0);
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
            // FENCE (funct3 = 000) and FENCE.I (001) are no-ops: there is no
            // reordering and no instruction cache. Other funct3 values are reserved.
            FENCE: begin
                alu_ctrl.alu_sel = 1'b0;
                core_ctrl_d.illegal_inst = ZICSR_EN ? (instruction_i[14:12] > 3'b001) :
                                                      (instruction_i[14:12] != 3'b000);
            end

            // ========================
            // Xauriga custom-0 operations (R-type, funct7 = 0)
            // ========================
            CUSTOM0_TYPE: begin
                if (XAURIGA_EN) begin
                    operand_ctrl.op_mux_sel_0 = REG_OPERAND;
                    operand_ctrl.op_mux_sel_1 = REG_OPERAND;
                    alu_ctrl.alu_sel          = 1'b1;
                    alu_ctrl.alu_op           = alu_op;
                    alu_ctrl.xaur             = 1'b1;
                    core_ctrl_d.reg_write_en  = 1'b1;
                    core_ctrl_d.illegal_inst  = (instruction_i[31:25] != 7'b0) ||
                                                (xaur_unary && instruction_i[24:20] != 5'd0);
                end
            end

            default: begin
                // Illegal instruction
                core_ctrl_d.illegal_inst  = 1'b1;
            end
        endcase

        core_ctrl_d.alu_ctrl = alu_ctrl;
        core_ctrl_d.addr = regfile_addr;
        if (!uses_rs1)
            core_ctrl_d.addr.rs1_addr = 5'd0;
        if (!uses_rs2)
            core_ctrl_d.addr.rs2_addr = 5'd0;
        core_ctrl_d.mem_ctrl = mem_ctrl;
        core_ctrl_d.branch_ctrl = branch_ctrl;
        core_ctrl_d.operand_ctrl = operand_ctrl;
        core_ctrl_d.operand_ctrl.rd_addr = regfile_addr.rd_addr;
        core_ctrl_d.valid = instruction_valid_i;

        // RV32E has 16 registers: any instruction that names x16..x31 as a source or as
        // the register it writes is an illegal instruction.
        if (RV32E_EN && ((uses_rs1 && instruction_i[19]) ||
                         (uses_rs2 && instruction_i[24]) ||
                         (core_ctrl_d.reg_write_en && instruction_i[11])))
            core_ctrl_d.illegal_inst = 1'b1;

        // Without Zicsr there are no CSR instructions and no trap return.
        if (!ZICSR_EN && opcode == SYSTEM_TYPE &&
            (instruction_i[14:12] != 3'b000 || instruction_i[31:20] == 12'h302))
            core_ctrl_d.illegal_inst = 1'b1;

        if (!instruction_valid_i)
            core_ctrl_d = '0;
    end

    // ========================
    // Pipeline Registers
    // ========================
    // `flush_i` (fetch redirect or trap) always clears the register. `bubble_i`
    // (load-use) lets older instructions drain while the incoming instruction
    // waits in the fetch register, so a bubble is issued instead of a decode.
    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            core_ctrl_q   <= '0;
            program_cnt_q <= '0;
            operands_o    <= '0;
            instruction_o <= '0;
            prediction_o  <= '0;
        end else if (flush_i) begin
            core_ctrl_q   <= '0;
            program_cnt_q <= '0;
            operands_o    <= '0;
            instruction_o <= '0;
            prediction_o  <= '0;
        end else if (!stall_i) begin
            if (bubble_i) begin
                core_ctrl_q   <= '0;
                program_cnt_q <= '0;
                operands_o    <= '0;
                instruction_o <= '0;
                prediction_o  <= '0;
            end else begin
                core_ctrl_q   <= core_ctrl_d;
                program_cnt_q <= program_cnt_i;
                operands_o    <= operands_d;
                instruction_o <= instruction_valid_i ? instruction_i : 32'b0;
                prediction_o  <= instruction_valid_i ? prediction_i : '0;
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
