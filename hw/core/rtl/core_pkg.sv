// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91

/***************************************************************************************
File name     : core_pkg.sv
Project       : Auriga
Language      : SystemVerilog
Description   : Types and constants shared by the Auriga RISC-V core (RV32IM, machine
                mode). Instruction encodings, pipeline control structures, CSR
                addresses, performance-monitor event numbers and the trace record.
***************************************************************************************/

package core_pkg;

    // ---------------------------------
    // Architecture constants
    // ---------------------------------
    parameter int XLEN        = 32;
    parameter int REG_ADDR_W  = 5;
    parameter int NUM_REGS    = 32;

    localparam int unsigned RegAddrWidth    = 5;    // Width of register addresses (32 registers)
    localparam int unsigned AluOpWidth      = 3;    // Width of ALU operation codes
    localparam int unsigned OpcodeWidth     = 7;    // Width of instruction opcodes
    localparam int unsigned Funct3Width     = 3;    // Width of funct3 field
    localparam int unsigned DataWidth       = 32;   // Width of data (word size)
    localparam int unsigned CsrAddrWidth    = 12;   // Width of CSR addresses

    typedef logic [DataWidth-1:0] data_t;

    // ---------------------------------
    // Configuration profiles and knob resolution
    //
    // Each configuration knob of the core is an integer. A value >= 0 selects that
    // setting explicitly; CFG_AUTO (-1) takes the value from the PROFILE preset.
    //
    //                  smallest small  medium performance full
    //   Zicsr (traps)      0       1      1       1         1
    //   Zicntr             0       0      1       1         1
    //   machine IRQs       0       1      1       1         1
    //   M level            0       0      2       2         2    (0 none, 1 Zmmul, 2 M)
    //   M datapath         -       -    serial  1-cycle   1-cycle
    //   Xauriga            0       0      0       1         1
    //   HPM counters       0       0      2       8        29
    //   register reset     0       0      0       1         1
    //   BTB entries        0       0     16      16        16    (0 no branch prediction)
    //
    // RV32E_EN (16 registers) is a knob, not part of a preset: it applies to any profile.
    // scripts/core_profiles.py holds the same table for software and verification flows.
    // ---------------------------------
    localparam int PROFILE_SMALLEST    = 0;
    localparam int PROFILE_SMALL       = 1;
    localparam int PROFILE_MEDIUM      = 2;
    localparam int PROFILE_PERFORMANCE = 3;
    localparam int PROFILE_FULL        = 4;

    localparam int CFG_AUTO = -1;

    function automatic int cfg_pick(input int override_value, input int profile,
                                    input int v_smallest, input int v_small,
                                    input int v_medium, input int v_perf, input int v_full);
        if (override_value >= 0)
            return override_value;
        case (profile)
            PROFILE_SMALLEST:    return v_smallest;
            PROFILE_SMALL:       return v_small;
            PROFILE_MEDIUM:      return v_medium;
            PROFILE_PERFORMANCE: return v_perf;
            default:             return v_full;
        endcase
    endfunction

    // The preset table, one function per knob (smallest, small, medium, performance, full).
    function automatic int cfg_zicsr(input int o, input int p);        return cfg_pick(o, p, 0, 1, 1, 1, 1);   endfunction
    function automatic int cfg_zicntr(input int o, input int p);       return cfg_pick(o, p, 0, 0, 1, 1, 1);   endfunction
    function automatic int cfg_irq(input int o, input int p);          return cfg_pick(o, p, 0, 1, 1, 1, 1);   endfunction
    function automatic int cfg_m_level(input int o, input int p);      return cfg_pick(o, p, 0, 0, 2, 2, 2);   endfunction
    function automatic int cfg_muldiv_style(input int o, input int p); return cfg_pick(o, p, 0, 0, 0, 1, 1);   endfunction
    function automatic int cfg_xauriga(input int o, input int p);      return cfg_pick(o, p, 0, 0, 0, 1, 1);   endfunction
    function automatic int cfg_hpm(input int o, input int p);          return cfg_pick(o, p, 0, 0, 2, 8, 29);  endfunction
    function automatic int cfg_regfile_reset(input int o, input int p); return cfg_pick(o, p, 0, 0, 0, 1, 1);  endfunction
    function automatic int cfg_btb_entries(input int o, input int p);  return cfg_pick(o, p, 0, 0, 16, 16, 16); endfunction
    localparam int unsigned BTB_MAX_ENTRIES = 256;

    // ---------------------------------
    // Opcodes (instruction bits [6:0]; bits [1:0] are always 2'b11)
    // ---------------------------------
    typedef enum logic [OpcodeWidth-1:0] {
        LOAD_TYPE         = 7'b000_0011,  // LB, LH, LW, LBU, LHU
        STORE_TYPE        = 7'b010_0011,  // SB, SH, SW
        BRANCH_TYPE       = 7'b110_0011,  // BEQ ... BGEU
        JALR_TYPE         = 7'b110_0111,
        JAL_TYPE          = 7'b110_1111,
        SYSTEM_TYPE       = 7'b111_0011,  // ECALL, EBREAK, MRET, WFI, CSR*
        OP_IMM_TYPE       = 7'b001_0011,
        OP_TYPE           = 7'b011_0011,  // base integer and M extension
        AUIPC_TYPE        = 7'b001_0111,
        LUI_TYPE          = 7'b011_0111,
        FENCE             = 7'b000_1111,  // MISC-MEM: FENCE, FENCE.I
        CUSTOM0_TYPE      = 7'b000_1011   // custom-0: Xauriga extension
    } opcode_t;

    // ---------------------------------
    // ALU operations (funct3 of OP and OP-IMM)
    // ---------------------------------
    typedef enum logic [AluOpWidth-1:0] {
        ADD_SUB     = 3'b000,
        SLL         = 3'b001,
        SLT         = 3'b010,
        SLTU        = 3'b011,
        XOR         = 3'b100,
        SRL_SRA     = 3'b101,
        OR          = 3'b110,
        AND         = 3'b111
    } alu_op_t;

    // Xauriga operations (funct3 of custom-0)
    typedef enum logic [AluOpWidth-1:0] {
        XAUR_ABS    = 3'b000,
        XAUR_MIN    = 3'b001,
        XAUR_MAX    = 3'b010,
        XAUR_MINU   = 3'b011,
        XAUR_MAXU   = 3'b100,
        XAUR_CLZ    = 3'b101,
        XAUR_CNT    = 3'b110,
        XAUR_REV8   = 3'b111
    } xaur_op_t;

    // ---------------------------------
    // M extension operations (funct3 with funct7 = 0000001)
    // ---------------------------------
    typedef enum logic [AluOpWidth-1:0] {
        MUL         = 3'b000,
        MULH        = 3'b001,
        MULHSU      = 3'b010,
        MULHU       = 3'b011,
        DIV         = 3'b100,
        DIVU        = 3'b101,
        REM         = 3'b110,
        REMU        = 3'b111
    } mul_op_t;

    // ---------------------------------
    // Load and store width (funct3). Encodings 011, 110 and 111 do not exist in RV32.
    // ---------------------------------
    typedef enum logic [Funct3Width-1:0] {
        LB_SB       = 3'b000,
        LH_SH       = 3'b001,
        LW_SW       = 3'b010,
        LD_SD       = 3'b011,   // RV64 only: illegal here
        LBU         = 3'b100,
        LHU         = 3'b101,
        LWU         = 3'b110    // RV64 only: illegal here
    } mem_op_t;

    // ---------------------------------
    // Branch conditions (funct3)
    // ---------------------------------
    typedef enum logic [Funct3Width-1:0] {
        BEQ         = 3'b000,
        BNE         = 3'b001,
        BLT         = 3'b100,
        BGE         = 3'b101,
        BLTU        = 3'b110,
        BGEU        = 3'b111
    } branch_op_t;

    // ---------------------------------
    // CSR operations (funct3 of SYSTEM)
    // ---------------------------------
    typedef enum logic [Funct3Width-1:0] {
        CSR_NOP     = 3'b000,
        CSRRW       = 3'b001,
        CSRRS       = 3'b010,
        CSRRC       = 3'b011,
        CSRRWI      = 3'b101,
        CSRRSI      = 3'b110,
        CSRRCI      = 3'b111
    } csr_op_t;

    // ---------------------------------
    // Trap cause codes (mcause[4:0])
    // ---------------------------------
    typedef enum logic [4:0] {
        EXC_INSTR_ALIGN  = 5'd0,
        EXC_INSTR_FAULT  = 5'd1,
        EXC_ILL_INSTR    = 5'd2,
        EXC_BREAKPOINT   = 5'd3,
        EXC_LOAD_ALIGN   = 5'd4,
        EXC_LOAD_FAULT   = 5'd5,
        EXC_STORE_ALIGN  = 5'd6,
        EXC_STORE_FAULT  = 5'd7,
        EXC_ECALL_M      = 5'd11
    } exc_cause_t;

    // ---------------------------------
    // CSR addresses (machine mode only)
    // ---------------------------------
    typedef enum logic [11:0] {
        CSR_MSTATUS       = 12'h300,
        CSR_MISA          = 12'h301,
        CSR_MIE           = 12'h304,
        CSR_MTVEC         = 12'h305,
        CSR_MCOUNTINHIBIT = 12'h320,
        CSR_MSCRATCH      = 12'h340,
        CSR_MEPC          = 12'h341,
        CSR_MCAUSE        = 12'h342,
        CSR_MTVAL         = 12'h343,
        CSR_MIP           = 12'h344,
        CSR_MCYCLE        = 12'hB00,
        CSR_MINSTRET      = 12'hB02,
        CSR_MCYCLEH       = 12'hB80,
        CSR_MINSTRETH     = 12'hB82,
        CSR_CYCLE         = 12'hC00,
        CSR_INSTRET       = 12'hC02,
        CSR_CYCLEH        = 12'hC80,
        CSR_INSTRETH      = 12'hC82,
        CSR_MVENDORID     = 12'hF11,
        CSR_MARCHID       = 12'hF12,
        CSR_MIMPID        = 12'hF13,
        CSR_MHARTID       = 12'hF14,
        CSR_MCONFIGPTR    = 12'hF15
    } csr_addr_t;

    // Base addresses of the programmable performance monitors. Counter n (3..31) is
    // at base + n; its upper half is at base + 12'h80 + n.
    localparam logic [11:0] CSR_MHPMEVENT_BASE   = 12'h320;
    localparam logic [11:0] CSR_MHPMCOUNTER_BASE = 12'hB00;
    localparam int unsigned HPM_MAX_COUNTERS     = 29;   // mhpmcounter3 .. mhpmcounter31

    // ---------------------------------
    // Performance-monitor events: one mhpmeventN bit selects one event. A counter
    // increments in every cycle in which at least one selected event is active.
    // ---------------------------------
    localparam int unsigned HPM_EVENTS         = 14;
    localparam int unsigned EV_RETIRE          = 0;   // instruction retired
    localparam int unsigned EV_LOAD            = 1;   // load retired
    localparam int unsigned EV_STORE           = 2;   // store retired
    localparam int unsigned EV_BRANCH          = 3;   // conditional branch retired
    localparam int unsigned EV_REDIRECT        = 4;   // taken branch or jump
    localparam int unsigned EV_MULDIV          = 5;   // M-extension instruction retired
    localparam int unsigned EV_LOAD_USE        = 6;   // load-use bubble cycle
    localparam int unsigned EV_DMEM_WAIT       = 7;   // cycle waiting for a data-memory grant
    localparam int unsigned EV_MULDIV_WAIT     = 8;   // cycle in which the M unit freezes the pipeline
    localparam int unsigned EV_IFETCH_WAIT     = 9;   // cycle waiting for an instruction
    localparam int unsigned EV_EXCEPTION       = 10;  // synchronous exception taken
    localparam int unsigned EV_INTERRUPT       = 11;  // interrupt taken
    localparam int unsigned EV_CSR             = 12;  // CSR instruction retired
    localparam int unsigned EV_MISPREDICT      = 13;  // fetch redirected by a wrong branch prediction

    // ---------------------------------
    // Operand selection
    // ---------------------------------
    typedef enum logic [1:0] {
        IMEDATE,              // Immediate value
        REG_OPERAND,          // Register operand
        BYPASS,               // Zero-valued operand
        PC_OPERAND            // Current instruction address
    } operand_sel_t;

    // ---------------------------------
    // Pipeline control structures
    // ---------------------------------
    typedef struct packed {
        logic [REG_ADDR_W-1:0] rs1_addr;      // Source register 1 address
        logic                  rs1_addr_sel;
        logic [REG_ADDR_W-1:0] rs2_addr;      // Source register 2 address
        logic                  rs2_addr_sel;
        logic [REG_ADDR_W-1:0] rd_addr;       // Destination register address
        logic                  rd_addr_sel;
    } reg_addr_t;

    typedef struct packed {
        alu_op_t              alu_op;   // ALU operation (funct3; Xauriga operation when xaur)
        logic                 alu_sel;  // ALU result is the instruction result
        logic                 invert;   // SUB / SRA select (instruction bit 30)
        logic                 xaur;     // Xauriga (custom-0) operation
    } alu_ctrl_t;

    typedef struct packed {
        mem_op_t              mem_op;   // Access width and signedness
        logic                 mem_sel;  // Memory access
        logic                 load_sel;
        logic                 store_sel;
    } mem_ctrl_t;

    typedef struct packed {
        branch_op_t           branch_op;
        logic                 branch_sel;// Control transfer (branch, JAL, JALR)
        logic                 jump;      // Unconditional: JAL/JALR (always redirects, links pc+4)
        logic                 jalr;      // Target is (rs1 + imm) & ~1 instead of pc + imm
    } branch_ctrl_t;

    typedef struct packed {
        csr_op_t                 csr_op;
        logic [CsrAddrWidth-1:0] csr_addr;
        logic                    csr_write; // The instruction attempts to write the CSR
    } csr_ctrl_t;

    typedef struct packed {
        mul_op_t                   mul_op;
        logic                      mul_en;   // M-extension operation
    } mul_ctrl_t;

    typedef enum logic [2:0] {
        SYS_NONE,
        SYS_ECALL,
        SYS_EBREAK,
        SYS_MRET,
        SYS_WFI
    } sys_op_t;

    typedef struct packed {
        operand_sel_t                   op_mux_sel_0; // Operand A select
        operand_sel_t                   op_mux_sel_1; // Operand B select
        logic                           sign_ext_sel;
        logic [REG_ADDR_W-1:0]          rd_addr;      // Destination register address
    } operand_ctrl_t;

    typedef struct packed {
        reg_addr_t     addr;
        alu_ctrl_t     alu_ctrl;
        mem_ctrl_t     mem_ctrl;
        branch_ctrl_t  branch_ctrl;
        operand_ctrl_t operand_ctrl;
        csr_ctrl_t     csr_ctrl;
        mul_ctrl_t     mul_ctrl;
        sys_op_t       sys_op;
        logic          reg_write_en; // Writeback enable
        logic          illegal_inst; // Reserved or unsupported encoding
        logic          valid;        // Valid pipeline instruction
    } core_ctrl_t;

    typedef struct packed {
        logic [DataWidth-1:0]    alu_out;      // ALU output
        logic [DataWidth:0]      adder;        // Adder output (carry included)
        logic                     compare;
        logic                     zero;
        logic                     branch_taken;
        logic [DataWidth-1:0]    branch_target;
    } alu_result_t;

    // ---------------------------------
    // Branch prediction
    // ---------------------------------
    // Made for an address when it is fetched; travels with the instruction to execute.
    typedef struct packed {
        logic                    taken;        // Fetch continued at `target` instead of pc + 4
        logic [DataWidth-1:0]    target;
    } prediction_t;

    // Outcome of a control transfer (or of a wrong prediction), used to train the predictor.
    typedef struct packed {
        logic                    valid;
        logic                    branch;       // The instruction is a branch or jump
        logic                    jump;         // JAL or JALR
        logic                    taken;
        logic [DataWidth-1:0]    pc;
        logic [DataWidth-1:0]    target;
    } branch_resolve_t;

    typedef struct packed {
        logic [DataWidth-1:0] op_a;            // Operand A
        logic [DataWidth-1:0] op_b;            // Operand B
        logic [DataWidth-1:0] store_data;      // Unmodified rs2 value for stores
        logic [DataWidth-1:0] sign_extended;   // Immediate value
    } operands_t;

    // ---------------------------------
    // Retirement trace record (core output `trace_o`, valid when TRACE_EN = 1)
    //   valid      a record is presented this cycle (exactly once per record)
    //   trap       the instruction raised an exception and did not retire
    //   intr       an interrupt was taken in place of this instruction, which runs
    //              again after mret; `cause` holds the interrupt code
    //   rd_addr    destination register that was written (0 when none)
    //   mem_*      the load/store of this instruction, as seen on the data port
    // ---------------------------------
    typedef struct packed {
        logic                    valid;
        logic                    trap;
        logic                    intr;
        logic [4:0]              cause;
        logic [31:0]             pc;
        logic [31:0]             insn;
        logic [4:0]              rd_addr;
        logic [31:0]             rd_wdata;
        logic [31:0]             mem_addr;
        logic [3:0]              mem_rmask;
        logic [3:0]              mem_wmask;
        logic [31:0]             mem_rdata;
        logic [31:0]             mem_wdata;
    } trace_t;

endpackage : core_pkg
