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
File name     : core_decoder.sv
Project       : Auriga
Language      : SystemVerilog
Description   : Core decoder module for RISC-V processor. 
                - Decodes instructions into control signals.
                - Generates ALU, memory, branch, and operand control signals.
                - Supports immediate decoding and instruction field extraction.
***************************************************************************************/

import core_pkg::*; // Import package containing core-specific types and constants.

module core_decoder (
    input  logic                  clk_i,             // Clock signal
    input  logic                  arst_ni,           // Asynchronous reset (active low)
    input  logic                  stall_i,           // stalling
    input  logic [31:0]           instruction_i,     // Instruction input
    input  logic [31:0]           program_cnt_i,     // Program counter input
    input  logic [31:0]           rs1_data_i,        // RS1 register data
    input  logic [31:0]           rs2_data_i,        // RS2 register data
    output operands_t             operands_o,        // ALU operands output
    output logic [31:0]           program_cnt_o,     // Program counter output
    input  core_ctrl_t            core_ctrl_i,       // Input control signals
    output core_ctrl_t            core_ctrl_o        // Output control signals
);

    // Internal Signals  
    opcode_t     opcode;                             // Opcode of the instruction
    alu_op_t     alu_op;                             // ALU operation type
    mul_op_t     mul_op;                             // Multiply/divide operation type
    mem_op_t     mem_op;                             // Memory operation type
    branch_op_t  branch_op;                         // Branch operation type

    core_ctrl_t     core_ctrl_d, core_ctrl_q;        // Core control signals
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

    csr_ctrl_t      csr_ctrl;                        // CSR control signals
    logic [2:0]     funct3;                          // funct3 field
    logic           reg_write_en;                    // Register write enable

    // ========================
    // Instruction Field Extraction
    // ========================
    assign opcode    = opcode_t'(instruction_i[6:0]);
    assign alu_op    = alu_op_t'(instruction_i[14:12]);
    assign mem_op    = mem_op_t'(instruction_i[14:12]);
    assign branch_op = branch_op_t'(instruction_i[14:12]);
    assign funct3    = instruction_i[14:12];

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
    function logic [31:0] decode_immediate(input logic [31:0] instruction);
        logic [31:0] imm;

        case (opcode_t'(instruction[6:0]))
            // I-type immediate
            OP_IMM_TYPE, LOAD_TYPE, JALR_TYPE: 
                imm = {{20{instruction[31]}}, instruction[31:20]};
            
            // S-type immediate
            STORE_TYPE: 
                imm = {{20{instruction[31]}}, instruction[31:25], instruction[11:7]};
            
            // B-type immediate
            BRANCH_TYPE: 
                imm = {{20{instruction[31]}}, instruction[7], instruction[30:25], instruction[11:8], 1'b0};
            
            // U-type immediate
            LUI_TYPE, AUIPC_TYPE: 
                imm = {instruction[31:12], 12'b0};
            
            // J-type immediate
            JAL_TYPE: 
                imm = {{12{instruction[31]}}, instruction[19:12], instruction[20], instruction[30:21], 1'b0};
            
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
        .debug_we_i  (1'b0),
        .debug_addr_i(5'b0),
        .debug_data_i(32'b0),
        .debug_rdata_o()
    );
    // ========================
    // ALU Operand Selection
    // ========================
    assign operands_o.op_a = (operand_ctrl.op_mux_sel_0 == REG_OPERAND) ? rs1_data : 
                             (operand_ctrl.op_mux_sel_0 == IMEDATE) ? imm_full : 32'b0;
    assign operands_o.op_b = (operand_ctrl.op_mux_sel_1 == REG_OPERAND) ? rs2_data : 
                             (operand_ctrl.op_mux_sel_1 == IMEDATE) ? imm_full : 32'b0;
    // Special handling for M-extension operands
    always_comb begin
        if (is_mul_div) begin
            // M-extension uses standard register operands
            operands_o.op_a = rs1_data;
            operands_o.op_b = rs2_data;
        end
    end


    // ========================
    // Control Signal Assignments
    // ========================
    assign core_ctrl_d.alu_ctrl     = alu_ctrl;
    assign core_ctrl_d.addr         = regfile_addr;
    assign core_ctrl_d.branch_ctrl  = branch_ctrl;
    assign core_ctrl_d.operand_ctrl = operand_ctrl;
    assign core_ctrl_d.mem_ctrl     = mem_ctrl;
    assign core_ctrl_d.csr_ctrl     = csr_ctrl;
    assign core_ctrl_d.mul_ctrl.mul_op = mul_op;
    assign core_ctrl_d.mul_ctrl.mul_en = is_mul_div;
    assign core_ctrl_d.reg_write_en = reg_write_en;

    // ========================
    // Decode Register Addresses
    // ========================
    always_comb begin
        regfile_addr.rs1_addr = instruction_i[19:15];
        regfile_addr.rs2_addr = instruction_i[24:20];
        regfile_addr.rd_addr  = instruction_i[11:7];
    end


    // ========================
    // Main Instruction Decoder
    // ========================
    always_comb begin
        // Default assignments
        alu_ctrl           = '0;
        operand_ctrl       = '0;
        mem_ctrl           = '0;
        branch_ctrl        = '0;
        core_ctrl_d.reg_write_en = 1'b0;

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
                core_ctrl_d.reg_write_en  = 1'b1;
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
                core_ctrl_d.reg_write_en  = 1'b1;
            end

            // ========================
            // Register-Register Operations (includes M extension)
            // ========================
            OP_TYPE: begin
                // R-type and M-extension both use register operands
                operand_ctrl.op_mux_sel_0 = REG_OPERAND;
                operand_ctrl.op_mux_sel_1 = REG_OPERAND;
                alu_ctrl.alu_sel          = 1'b1;
                if (is_mul_div) begin
                    alu_ctrl.alu_op = alu_op_t'(mul_op);
                end else begin
                    alu_ctrl.alu_op = alu_op;
                end
                alu_ctrl.invert          = instruction_i[30];
                core_ctrl_d.reg_write_en = 1'b1;
            end

            // ========================
            // Branch Instructions
            // ========================
            BRANCH_TYPE: begin
                operand_ctrl.op_mux_sel_0 = REG_OPERAND;
                operand_ctrl.op_mux_sel_1 = REG_OPERAND;
                branch_ctrl.branch_sel    = 1'b1;
                branch_ctrl.branch_op     = branch_op;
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
                // Set link address (PC+4)
            end

            JALR_TYPE: begin
                operand_ctrl.op_mux_sel_0 = REG_OPERAND;
                operand_ctrl.op_mux_sel_1 = IMEDATE;
                alu_ctrl.alu_sel          = 1'b1;
                alu_ctrl.alu_op           = ADD_SUB;
                core_ctrl_d.reg_write_en  = 1'b1;
            end

            // ========================
            // Upper Immediate Instructions
            // ========================
            LUI_TYPE, AUIPC_TYPE: begin
                operand_ctrl.op_mux_sel_0 = IMEDATE;
                alu_ctrl.alu_sel          = 1'b1;
                alu_ctrl.alu_op           = ADD_SUB;
                core_ctrl_d.reg_write_en  = 1'b1;
            end

            // ========================
            // System/CSR Instructions
            // ========================
            SYSTEM_TYPE: begin
                alu_ctrl.alu_sel = 1'b0;
                // Extract CSR fields
                csr_ctrl.csr_op   = csr_op_t'(funct3);
                csr_ctrl.csr_addr = instruction_i[31:20];
                // For immediate operations, rs1 is treated as immediate
                if (csr_ctrl.csr_op == CSRRWI || csr_ctrl.csr_op == CSRRSI || csr_ctrl.csr_op == CSRRCI) begin
                    operand_ctrl.op_mux_sel_0 = IMEDATE; // rs1 field as immediate
                    operands_o.sign_extended = {27'h0, instruction_i[19:15]};
                end else begin
                    operand_ctrl.op_mux_sel_0 = REG_OPERAND; // rs1 register
                end
                operand_ctrl.op_mux_sel_1 = REG_OPERAND; // Not used for CSR
                reg_write_en = (csr_ctrl.csr_op != 3'b000) || (csr_ctrl.csr_addr != 12'h000 && csr_ctrl.csr_addr != 12'h001 &&
                                                              csr_ctrl.csr_addr != 12'h302 && csr_ctrl.csr_addr != 12'h102);
            end

            // ========================
            // Fence Instructions
            // ========================
            FENCE: begin
                alu_ctrl.alu_sel = 1'b0;
                // Fence operations handled separately
            end

            default: begin
                // Default: NOP-like behavior
                alu_ctrl.alu_sel          = 1'b1;
                alu_ctrl.alu_op           = ADD_SUB;
                operand_ctrl.op_mux_sel_0 = REG_OPERAND;
                operand_ctrl.op_mux_sel_1 = REG_OPERAND;
            end
        endcase
    end

    // ========================
    // Pipeline Registers
    // ========================
    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            core_ctrl_q   <= '0;
            program_cnt_q <= '0;
        end else begin
            if (!stall_i) begin
                core_ctrl_q   <= core_ctrl_d;
                program_cnt_q <= program_cnt_i;
            end
        end
    end

    assign core_ctrl_o = core_ctrl_q;
    assign program_cnt_o = program_cnt_q;

endmodule : core_decoder