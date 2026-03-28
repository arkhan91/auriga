// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Tracing declarations
#include "verilated_fst_c.h"


void Vauriga_harness___024root__traceDeclTypesSub0(VerilatedFst* tracep) {
    {
        const char* __VenumItemNames[]
        = {"CSR_NOP", "CSRRW", "CSRRS", "CSRRC", "CSRRWI", 
                                "CSRRSI", "CSRRCI"};
        const char* __VenumItemValues[]
        = {"0", "1", "10", "11", "101", "110", "111"};
        tracep->declDTypeEnum(1, "core_pkg::csr_op_t", 7, 3, __VenumItemNames, __VenumItemValues);
    }
    {
        const char* __VenumItemNames[]
        = {"EXC_INSTR_ALIGN", "EXC_INSTR_FAULT", "EXC_ILL_INSTR", 
                                "EXC_BREAKPOINT", "EXC_LOAD_ALIGN", 
                                "EXC_LOAD_FAULT", "EXC_STORE_ALIGN", 
                                "EXC_STORE_FAULT", 
                                "EXC_ECALL_U", "EXC_ECALL_S", 
                                "EXC_ECALL_M", "EXC_INSTR_PAGE", 
                                "EXC_LOAD_PAGE", "EXC_STORE_PAGE"};
        const char* __VenumItemValues[]
        = {"0", "1", "10", "11", "100", "101", "110", 
                                "111", "1000", "1001", 
                                "1011", "1100", "1101", 
                                "1111"};
        tracep->declDTypeEnum(2, "core_pkg::exc_cause_t", 14, 5, __VenumItemNames, __VenumItemValues);
    }
    {
        const char* __VenumItemNames[]
        = {"PRIV_U", "PRIV_S", "PRIV_M"};
        const char* __VenumItemValues[]
        = {"0", "1", "11"};
        tracep->declDTypeEnum(3, "core_pkg::priv_level_t", 3, 2, __VenumItemNames, __VenumItemValues);
    }
    {
        const char* __VenumItemNames[]
        = {"ADD_SUB", "SLL", "SLT", "SLTU", "XOR", 
                                "SRL_SRA", "OR", "AND"};
        const char* __VenumItemValues[]
        = {"0", "1", "10", "11", "100", "101", "110", 
                                "111"};
        tracep->declDTypeEnum(4, "core_pkg::alu_op_t", 8, 3, __VenumItemNames, __VenumItemValues);
    }
    {
        const char* __VenumItemNames[]
        = {"LB_SB", "LH_SH", "LW_SW", "LD_SD", "LBU", 
                                "LHU", "LWU"};
        const char* __VenumItemValues[]
        = {"0", "1", "10", "11", "100", "101", "110"};
        tracep->declDTypeEnum(5, "core_pkg::mem_op_t", 7, 3, __VenumItemNames, __VenumItemValues);
    }
    {
        const char* __VenumItemNames[]
        = {"BEQ", "BNE", "BLT", "BGE", "BLTU", "BGEU"};
        const char* __VenumItemValues[]
        = {"0", "1", "100", "101", "110", "111"};
        tracep->declDTypeEnum(6, "core_pkg::branch_op_t", 6, 3, __VenumItemNames, __VenumItemValues);
    }
    {
        const char* __VenumItemNames[]
        = {"IMEDATE", "REG_OPERAND", "BYPASS"};
        const char* __VenumItemValues[]
        = {"0", "1", "10"};
        tracep->declDTypeEnum(7, "core_pkg::operand_sel_t", 3, 2, __VenumItemNames, __VenumItemValues);
    }
    {
        const char* __VenumItemNames[]
        = {"MUL", "MULH", "MULHSU", "MULHU", "DIV", 
                                "DIVU", "REM", "REMU"};
        const char* __VenumItemValues[]
        = {"0", "1", "10", "11", "100", "101", "110", 
                                "111"};
        tracep->declDTypeEnum(8, "core_pkg::mul_op_t", 8, 3, __VenumItemNames, __VenumItemValues);
    }
    {
        const char* __VenumItemNames[]
        = {"LOAD_TYPE", "STORE_TYPE", "BRANCH_TYPE", 
                                "JALR_TYPE", "JAL_TYPE", 
                                "SYSTEM_TYPE", "OP_IMM_TYPE", 
                                "OP_TYPE", "AUIPC_TYPE", 
                                "LUI_TYPE", "FENCE"};
        const char* __VenumItemValues[]
        = {"11", "100011", "1100011", "1100111", "1101111", 
                                "1110011", "10011", 
                                "110011", "10111", 
                                "110111", "11111"};
        tracep->declDTypeEnum(9, "core_pkg::opcode_t", 11, 7, __VenumItemNames, __VenumItemValues);
    }
}

void Vauriga_harness___024root__trace_decl_types(VerilatedFst* tracep) {
    Vauriga_harness___024root__traceDeclTypesSub0(tracep);
}
