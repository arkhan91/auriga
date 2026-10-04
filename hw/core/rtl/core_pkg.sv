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
File name     : core_pkg.sv
Project       : Auriga
Language      : SystemVerilog
Description   : Core package for RISC-V processor.
                - Supports pipeline stages, control signals, and RISC-V ISA extensions.
                - Provides reusable types for ALU, memory, branch, CSR, and exceptions.
                - Modular and scalable for advanced RISC-V features (e.g., privileged mode).
***************************************************************************************/

package core_pkg;

    // ── ISA Parameters ────────────────────────────────────────
    parameter int XLEN        = 32;
    parameter int REG_ADDR_W  = 5;
    parameter int NUM_REGS    = 32;
    // ── Pipeline Configuration ────────────────────────────────
    typedef enum logic [1:0] {
      PIPE_2STAGE = 2'b00,
      PIPE_3STAGE = 2'b01,
      PIPE_4STAGE = 2'b10,
      PIPE_5STAGE = 2'b11
    } pipe_cfg_t;

      typedef enum logic [1:0] {
    FWD_NONE    = 2'b00,
    FWD_PARTIAL = 2'b01,
    FWD_FULL    = 2'b10
  } fwd_cfg_t;
    // ---------------------------------
    // Configurable Parameter Definitions
    // ---------------------------------
    localparam int unsigned REG_ADDR_WIDTH  = 5;    // Width of register addresses (32 registers)
    localparam int unsigned ALU_OP_WIDTH    = 3;    // Width of ALU operation codes
    localparam int unsigned OPCODE_WIDTH    = 7;    // Width of instruction opcodes
    localparam int unsigned FUNCT3_WIDTH    = 3;    // Width of funct3 field
    localparam int unsigned FUNCT7_WIDTH    = 7;    // Width of funct7 field
    localparam int unsigned DATA_WIDTH      = 32;   // Width of data (word size)
    localparam int unsigned CSR_ADDR_WIDTH  = 12;   // Width of CSR addresses
    localparam int unsigned EXCEPTION_WIDTH = 6;    // Width of exception codes



    typedef logic [DATA_WIDTH-1:0] data_t;
    // XLEN is same as DATA_WIDTH in this design, alias is already defined.

    // ---------------------------------
    // Opcode Definitions
    // ---------------------------------
    typedef enum logic [OPCODE_WIDTH-1:0] {
        LOAD_TYPE         = 7'b000_0011,  // Load instructions
        STORE_TYPE        = 7'b010_0011,  // Store instructions
        BRANCH_TYPE       = 7'b110_0011,  // Branch instructions
        JALR_TYPE         = 7'b110_0111,  // Jump-and-link register
        JAL_TYPE          = 7'b110_1111,  // Jump-and-link
        SYSTEM_TYPE       = 7'b111_0011,  // System instructions
        OP_IMM_TYPE       = 7'b001_0011,  // Register-immediate operations
        OP_TYPE           = 7'b011_0011,  // Register-register operations
        AUIPC_TYPE        = 7'b001_0111,  // Add upper immediate to PC
        LUI_TYPE          = 7'b011_0111,  // Load upper immediate
        FENCE             = 7'b001_1111   // Fence Instruction
    } opcode_t;


    // ---------------------------------
    // ALU Operations
    // ---------------------------------
    typedef enum logic [ALU_OP_WIDTH-1:0] {
        ADD_SUB     = 3'b000,   // Addition/Subtraction
        SLL         = 3'b001,   // Logical shift left
        SLT         = 3'b010,   // Set less than (signed)
        SLTU        = 3'b011,   // Set less than (unsigned)
        XOR         = 3'b100,   // Bitwise XOR
        SRL_SRA     = 3'b101,   // Logical/Arithmetic shift right
        OR          = 3'b110,   // Bitwise OR
        AND         = 3'b111    // Bitwise AND
    } alu_op_t;



    // ---------------------------------
    // MUL Operations
    // ---------------------------------
    typedef enum logic [ALU_OP_WIDTH-1:0] {
        MUL         = 3'b000,   // MULTIPLY
        MULH        = 3'b001,   // MULTIPLY
        MULHSU      = 3'b010,   // MULTIPLY
        MULHU       = 3'b011,   // MULTIPLY
        DIV         = 3'b100,   // DIV
        DIVU        = 3'b101,   // DIV
        REM         = 3'b110,   // DIV
        REMU        = 3'b111    // DIV
    } mul_op_t;

    // ---------------------------------
    // Load and Store Operations
    // ---------------------------------
    typedef enum logic [FUNCT3_WIDTH-1:0] {
        LB_SB       = 3'b000,   // Load byte/Store byte
        LH_SH       = 3'b001,   // Load half-word/Store half-word
        LW_SW       = 3'b010,   // Load word/Store word
        LD_SD       = 3'b011,   // Load double-word/Store double-word (RV64)
        LBU         = 3'b100,   // Load byte unsigned
        LHU         = 3'b101,   // Load half-word unsigned
        LWU         = 3'b110    // Load word unsigned (RV64)
    } mem_op_t;

    // ---------------------------------
    // Branch Operations
    // ---------------------------------
    typedef enum logic [FUNCT3_WIDTH-1:0] {
        BEQ         = 3'b000,   // Branch if equal
        BNE         = 3'b001,   // Branch if not equal
        BLT         = 3'b100,   // Branch if less than (signed)
        BGE         = 3'b101,   // Branch if greater or equal (signed)
        BLTU        = 3'b110,   // Branch if less than (unsigned)
        BGEU        = 3'b111    // Branch if greater or equal (unsigned)
    } branch_op_t;
    
    // ---------------------------------
    // CSR Operations
    // ---------------------------------
    typedef enum logic [FUNCT3_WIDTH-1:0] {
        CSR_NOP     = 3'b000,   // No operation
        CSRRW       = 3'b001,   // Atomic Read/Write
        CSRRS       = 3'b010,   // Atomic Read/Set
        CSRRC       = 3'b011,   // Atomic Read/Clear
        CSRRWI      = 3'b101,   // Atomic Read/Write Immediate
        CSRRSI      = 3'b110,   // Atomic Read/Set Immediate
        CSRRCI      = 3'b111    // Atomic Read/Clear Immediate
    } csr_op_t;
  // ── Decode-to-Execute pipeline register ──────────────────
  typedef struct packed {
    logic [XLEN-1:0]   pc;
    logic [XLEN-1:0]   rs1_val;
    logic [XLEN-1:0]   rs2_val;
    logic [XLEN-1:0]   imm;
    logic [REG_ADDR_W-1:0] rd;
    alu_op_t           alu_op;
    logic              reg_wr;
    logic              mem_rd;
    logic              mem_wr;
    logic              is_branch;
    logic              is_csr;
    logic [11:0]       csr_addr;
    logic              valid;
  } id_ex_t;

    // ── Exception Cause Codes (mcause) ────────────────────────
  typedef enum logic [4:0] {
    EXC_INSTR_ALIGN  = 5'd0,
    EXC_INSTR_FAULT  = 5'd1,
    EXC_ILL_INSTR    = 5'd2,
    EXC_BREAKPOINT   = 5'd3,
    EXC_LOAD_ALIGN   = 5'd4,
    EXC_LOAD_FAULT   = 5'd5,
    EXC_STORE_ALIGN  = 5'd6,
    EXC_STORE_FAULT  = 5'd7,
    EXC_ECALL_U      = 5'd8,
    EXC_ECALL_S      = 5'd9,
    EXC_ECALL_M      = 5'd11,
    EXC_INSTR_PAGE   = 5'd12,
    EXC_LOAD_PAGE    = 5'd13,
    EXC_STORE_PAGE   = 5'd15
  } exc_cause_t;

   // ── CSR Addresses (M-mode mandatory) ─────────────────────
  typedef enum logic [11:0] {
    // Machine-mode CSRs
    CSR_MSTATUS  = 12'h300,
    CSR_MISA     = 12'h301,
    CSR_MIE      = 12'h304,
    CSR_MTVEC    = 12'h305,
    CSR_MSCRATCH = 12'h340,
    CSR_MEPC     = 12'h341,
    CSR_MCAUSE   = 12'h342,
    CSR_MTVAL    = 12'h343,
    CSR_MIP      = 12'h344,
    CSR_MCYCLE   = 12'hB00,
    CSR_MINSTRET = 12'hB02,
    CSR_MHARTID  = 12'hF14,
    // Supervisor-mode CSRs
    CSR_SSTATUS  = 12'h100,
    CSR_SIE      = 12'h104,
    CSR_STVEC    = 12'h105,
    CSR_SSCRATCH = 12'h140,
    CSR_SEPC     = 12'h141,
    CSR_SCAUSE   = 12'h142,
    CSR_STVAL    = 12'h143,
    CSR_SIP      = 12'h144,
    CSR_SATP     = 12'h180
  } csr_addr_t;

  // ── Privilege Levels ─────────────────────
  typedef enum logic [1:0] {
    PRIV_U = 2'b00,  // User mode
    PRIV_S = 2'b01,  // Supervisor mode
    PRIV_M = 2'b11   // Machine mode
  } priv_level_t;
    localparam logic [CSR_ADDR_WIDTH-1:0] CSR_MSTATUS_ADDR = 12'h300;
    localparam logic [CSR_ADDR_WIDTH-1:0] CSR_MEPC_ADDR    = 12'h341;
    localparam logic [CSR_ADDR_WIDTH-1:0] CSR_MTVEC_ADDR   = 12'h305;

    // ---------------------------------
    // Exception Codes
    // ---------------------------------
    typedef enum logic [EXCEPTION_WIDTH-1:0] {
        INST_ADDR_MISALIGN = 6'b000000,  // Instruction address misaligned
        INST_ACCESS_FAULT  = 6'b000001,  // Instruction access fault
        ILLEGAL_INST       = 6'b000010,  // Illegal instruction
        BREAKPOINT         = 6'b000011,  // Breakpoint
        LOAD_ADDR_MISALIGN = 6'b000100,  // Load address misaligned
        LOAD_ACCESS_FAULT  = 6'b000101,  // Load access fault
        STORE_ADDR_MISALIGN= 6'b000110,  // Store address misaligned
        STORE_ACCESS_FAULT = 6'b000111,  // Store access fault
        ECALL_FROM_U       = 6'b001000,  // ECALL from User mode
        ECALL_FROM_S       = 6'b001001,  // ECALL from Supervisor mode
        ECALL_FROM_M       = 6'b001011,  // ECALL from Machine mode
        INST_PAGE_FAULT    = 6'b001100,  // Instruction page fault
        LOAD_PAGE_FAULT    = 6'b001101,  // Load page fault
        STORE_PAGE_FAULT   = 6'b001110   // Store page fault
    } exception_t;


    // ---------------------------------
    // Atomic Operations
    // ---------------------------------
    typedef enum logic [4:0] {
        AMO_LR, AMO_SC, AMO_SWAP, AMO_ADD, AMO_XOR, AMO_AND, AMO_OR, AMO_MIN, AMO_MAX, AMO_MINU, AMO_MAXU
    } amo_op_t;

    typedef enum logic [1:0] {
        C0, C1, C2
    } compressed_opcode_t;

    // -------------------------------------------------------
    // Operand Selection Types
    // -------------------------------------------------------
    typedef enum logic [1:0] {
        IMEDATE,              // Immediate value
        REG_OPERAND,          // Register operand
        BYPASS,               // Zero-valued operand
        PC_OPERAND            // Current instruction address
    } operand_sel_t;

    // ---------------------------------
    // Register Address Structure
    // ---------------------------------
    typedef struct packed {
        logic [REG_ADDR_WIDTH-1:0] rs1_addr;    // Source register 1 address
        logic                      rs1_addr_sel;// Source register 1 select
        logic [REG_ADDR_WIDTH-1:0] rs2_addr;    // Source register 2 address
        logic                      rs2_addr_sel;// Source register 2 select
        logic [REG_ADDR_WIDTH-1:0] rd_addr;     // Destination register address
        logic                      rd_addr_sel; // Destination register select
    } reg_addr_t;

    // ---------------------------------
    // ALU Control Structure
    // ---------------------------------
    typedef struct packed {
        alu_op_t              alu_op;   // ALU operation
        logic                 alu_sel;  // ALU select
        logic                 invert;   // Operand inversion
    } alu_ctrl_t;

    // ---------------------------------
    // Memory Control Structure
    // ---------------------------------
    typedef struct packed {
        mem_op_t              mem_op;   // Memory operation
        logic                 mem_sel;  // Memory access enable
        logic                 load_sel; // Load enable
        logic                 store_sel;// Store enable
    } mem_ctrl_t;

    // ---------------------------------
    // Branch Control Structure
    // ---------------------------------
    typedef struct packed {
        branch_op_t           branch_op; // Branch operation
        logic                 branch_sel;// Branch enable
    } branch_ctrl_t;

    // ---------------------------------
    // CSR Control Structure
    // ---------------------------------
    typedef struct packed {
        csr_op_t                   csr_op;   // CSR operation
        logic [CSR_ADDR_WIDTH-1:0] csr_addr; // CSR address
        logic [DATA_WIDTH-1:0]     csr_data; // CSR data
    } csr_ctrl_t;

    // ---------------------------------
    // MUL Control Structure
    // ---------------------------------
    typedef struct packed {
        mul_op_t                   mul_op;   // Multiply/divide operation
        logic                      mul_en;   // Enable M extension operation
    } mul_ctrl_t;

    typedef enum logic [2:0] {
        SYS_NONE,
        SYS_ECALL,
        SYS_EBREAK,
        SYS_MRET,
        SYS_SRET
    } sys_op_t;

    // -------------------------------------------------------
    // Operand Control Structure
    // -------------------------------------------------------
    typedef struct packed {
        operand_sel_t                   op_mux_sel_0; // Operand A select
        operand_sel_t                   op_mux_sel_1; // Operand B select
        logic                           sign_ext_sel; // Sign extension select
        logic [REG_ADDR_WIDTH-1:0]      rd_addr;      // Destination register address
    } operand_ctrl_t;

    // -------------------------------------------------------
    // Core Control Signals Structure
    // -------------------------------------------------------
    typedef struct packed {
        reg_addr_t     addr;         // Register addresses
        alu_ctrl_t     alu_ctrl;     // ALU control signals
        mem_ctrl_t     mem_ctrl;     // Memory control signals
        branch_ctrl_t  branch_ctrl;  // Branch control signals
        operand_ctrl_t operand_ctrl; // Operand control signals
        csr_ctrl_t     csr_ctrl;     // CSR control
        mul_ctrl_t     mul_ctrl;     // MUL control
        sys_op_t       sys_op;       // System instruction operation
        logic          reg_write_en; // Writeback enable
        logic          illegal_inst; // Illegal instruction signal
        logic          valid;        // Valid pipeline instruction
    } core_ctrl_t;

    // -------------------------------------------------------
    // ALU Result Structure
    // -------------------------------------------------------
    typedef struct packed {
        logic [DATA_WIDTH-1:0]    alu_out;      // ALU output
        logic [DATA_WIDTH:0]      adder;        // Adder output (carry included)
        logic                     compare;      // Comparison result
        logic                     zero;         // Zero flag
        logic                     branch_taken; // Branch taken flag
        logic [DATA_WIDTH-1:0]    branch_target;// Branch target address
    } alu_result_t;

    // ---------------------------------
    // Operand Structure
    // ---------------------------------
    typedef struct packed {
        logic [DATA_WIDTH-1:0] op_a;            // Operand A
        logic [DATA_WIDTH-1:0] op_b;            // Operand B
        logic [DATA_WIDTH-1:0] store_data;      // Unmodified rs2 value for stores
        logic [DATA_WIDTH-1:0] sign_extended;   // Immediate/sign-extended value
    } operands_t;

    // -------------------------------------------------------
    // Memory Result Structure
    // -------------------------------------------------------
    typedef struct packed {
        logic [DATA_WIDTH-1:0]    mem_data_out; // Memory data output
        logic [(DATA_WIDTH/8)-1:0] byte_enable; // Byte enable signals
    } memory_result_t;

// --------------------------------------------------
// util: sign/zero extension functions
// --------------------------------------------------
function automatic logic [31:0] signext(input logic [31:0] val, input int from_bits);
    logic [31:0] extended;
    extended = 32'b0;
    if (from_bits >= 32) begin
        extended = val;
    end else if (from_bits > 0) begin
        // Copy low bits
        for (int i = 0; i < from_bits; i++) begin
            extended[i] = val[i];
        end
        // Sign extend high bits
        for (int i = from_bits; i < 32; i++) begin
            extended[i] = val[from_bits-1];
        end
    end
    return extended;
endfunction

endpackage : core_pkg
