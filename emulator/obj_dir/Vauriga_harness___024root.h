// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vauriga_harness.h for the primary calling header

#ifndef VERILATED_VAURIGA_HARNESS___024ROOT_H_
#define VERILATED_VAURIGA_HARNESS___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"
class Vauriga_harness___024unit;


class Vauriga_harness__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vauriga_harness___024root final : public VerilatedModule {
  public:
    // CELLS
    Vauriga_harness___024unit* __PVT____024unit;

    // DESIGN SPECIFIC STATE
    // Anonymous structures to workaround compiler member-count bugs
    struct {
        VL_IN8(clk_i,0,0);
        VL_IN8(arst_ni,0,0);
        VL_OUT8(inst_req_o,0,0);
        VL_IN8(inst_grnt_i,0,0);
        VL_IN8(inst_valid_i,0,0);
        VL_OUT8(data_mem_req_o,0,0);
        VL_IN8(data_mem_grnt_i,0,0);
        VL_OUT8(data_mem_valid_o,0,0);
        VL_OUT8(data_mem_ren_o,0,0);
        VL_OUT8(data_mem_wen_o,0,0);
        CData/*0:0*/ auriga_harness__DOT__mock_inst_grnt;
        CData/*0:0*/ auriga_harness__DOT__mock_inst_valid;
        CData/*0:0*/ auriga_harness__DOT__mock_data_mem_grnt;
        CData/*0:0*/ auriga_harness__DOT__u_core__DOT__stall_comb;
        CData/*0:0*/ auriga_harness__DOT__u_core__DOT__stall_r;
        CData/*1:0*/ auriga_harness__DOT__u_core__DOT__forward_a;
        CData/*1:0*/ auriga_harness__DOT__u_core__DOT__forward_b;
        CData/*4:0*/ auriga_harness__DOT__u_core__DOT__rd_exe;
        CData/*4:0*/ auriga_harness__DOT__u_core__DOT__rd_mem;
        CData/*4:0*/ auriga_harness__DOT__u_core__DOT__rd_wb;
        CData/*0:0*/ auriga_harness__DOT__u_core__DOT__csr_en;
        CData/*0:0*/ auriga_harness__DOT__u_core__DOT__csr_valid;
        CData/*0:0*/ auriga_harness__DOT__u_core__DOT__exception;
        CData/*4:0*/ auriga_harness__DOT__u_core__DOT__exc_cause;
        CData/*0:0*/ auriga_harness__DOT__u_core__DOT__mret;
        CData/*0:0*/ auriga_harness__DOT__u_core__DOT__sret;
        CData/*0:0*/ auriga_harness__DOT__u_core__DOT__stall;
        CData/*0:0*/ auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instr_req_d;
        CData/*0:0*/ auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instr_req_q;
        CData/*0:0*/ auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instr_valid_d;
        CData/*0:0*/ auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instr_valid_q;
        CData/*1:0*/ auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__u_BranchPredictionUnit__DOT__state;
        CData/*0:0*/ auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mul_div_req_o;
        CData/*2:0*/ auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mul_div_op_o;
        CData/*0:0*/ auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mul_div_valid_o;
        CData/*2:0*/ auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mul_op;
        CData/*4:0*/ auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__alu_ctrl;
        CData/*5:0*/ auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mem_ctrl;
        CData/*3:0*/ auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__branch_ctrl;
        CData/*0:0*/ auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__is_mul_div;
        CData/*0:0*/ auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__is_mul;
        CData/*0:0*/ auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__is_div;
        CData/*0:0*/ auriga_harness__DOT__u_core__DOT__u_hazard_detection__DOT__hazard_exe;
        CData/*0:0*/ auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__is_ecall;
        CData/*0:0*/ auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__is_ebreak;
        CData/*0:0*/ auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__is_mret;
        CData/*0:0*/ auriga_harness__DOT__u_core__DOT__u_core_execution__DOT____Vcellinp__u_mul_div_unit__valid_i;
        CData/*0:0*/ auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_alu__DOT__branch_taken;
        CData/*2:0*/ auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_op_q;
        CData/*0:0*/ auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__valid_q;
        CData/*1:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__priv_level_q;
        CData/*1:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__priv_level_d;
        CData/*4:0*/ __Vdlyvdim0__auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile__v0;
        CData/*0:0*/ __Vdlyvset__auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile__v0;
        CData/*0:0*/ __Vdlyvset__auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile__v1;
        CData/*4:0*/ __Vdlyvdim0__auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile__v0;
        CData/*0:0*/ __Vdlyvset__auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile__v0;
        CData/*0:0*/ __Vdlyvset__auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile__v1;
        CData/*0:0*/ __VstlFirstIteration;
        CData/*0:0*/ __VicoFirstIteration;
        CData/*0:0*/ __Vtrigprevexpr___TOP__arst_ni__0;
        CData/*0:0*/ __Vtrigprevexpr___TOP__clk_i__0;
        CData/*0:0*/ __VactContinue;
        SData/*9:0*/ auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl;
    };
    struct {
        VL_OUT(inst_addr_o,31,0);
        VL_IN(inst_data_i,31,0);
        VL_OUT(data_mem_addr_o,31,0);
        VL_IN(data_mem_rdata_i,31,0);
        VL_OUT(data_mem_wdata_o,31,0);
        IData/*31:0*/ auriga_harness__DOT__mock_inst_data;
        IData/*31:0*/ auriga_harness__DOT__mock_data_mem_rdata;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__pc_exe;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__pc_mem;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__pc_wb;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__alu_result_mem;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__alu_result_wb;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__forward_data_a;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__forward_data_b;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__csr_rdata;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__rs1_data;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__rs2_data;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__unnamedblk1__DOT__i;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__program_counter_q;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__program_counter_d;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_d;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__u_BranchPredictionUnit__DOT__unnamedblk1__DOT__i;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__rs1_data;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__rs2_data;
        IData/*17:0*/ auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__regfile_addr;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__imm_full;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__program_cnt_q;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__Vstatic__imm;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__unnamedblk1__DOT__i;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_alu__DOT__alu_out;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_alu__DOT__div_result;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_alu__DOT__rem_result;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__extended_a;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__extended_b;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_core_writeback__DOT__alu_result_q;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_core_writeback__DOT__mem_read_data_q;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_q;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__misa_q;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__misa_d;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mie_q;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mie_d;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mtvec_q;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mtvec_d;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mscratch_q;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mscratch_d;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mepc_q;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mepc_d;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mcause_q;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mcause_d;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mtval_q;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mtval_d;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mip_q;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mip_d;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mhartid_q;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sstatus_q;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sstatus_d;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sie_q;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sie_d;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__stvec_q;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__stvec_d;
    };
    struct {
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sscratch_q;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sscratch_d;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sepc_q;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sepc_d;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__scause_q;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__scause_d;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__stval_q;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__stval_d;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sip_q;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sip_d;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__satp_q;
        IData/*31:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__satp_d;
        IData/*31:0*/ __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__update_pc__2__Vfuncout;
        IData/*31:0*/ __Vdlyvval__auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile__v0;
        IData/*31:0*/ __Vdlyvval__auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile__v0;
        IData/*31:0*/ __VactIterCount;
        VlWide<3>/*95:0*/ auriga_harness__DOT__u_core__DOT__operands_dec;
        VlWide<3>/*95:0*/ auriga_harness__DOT__u_core__DOT__operands_fwd;
        VlWide<3>/*95:0*/ auriga_harness__DOT__u_core__DOT__operands_mem;
        VlWide<3>/*95:0*/ auriga_harness__DOT__u_core__DOT__operands_wb;
        VlWide<3>/*95:0*/ auriga_harness__DOT__u_core__DOT__core_ctrl_exe;
        VlWide<3>/*95:0*/ auriga_harness__DOT__u_core__DOT__core_ctrl_mem;
        VlWide<4>/*99:0*/ auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o;
        VlWide<3>/*95:0*/ auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d;
        VlWide<3>/*95:0*/ auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q;
        VlWide<4>/*99:0*/ auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__alu_result_d;
        QData/*32:0*/ auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_alu__DOT__adder_result;
        QData/*63:0*/ auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_result_unsigned;
        QData/*63:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mcycle_q;
        QData/*63:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mcycle_d;
        QData/*63:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__minstret_q;
        QData/*63:0*/ auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__minstret_d;
        VlUnpacked<IData/*31:0*/, 4096> auriga_harness__DOT__instruction_memory;
        VlUnpacked<IData/*31:0*/, 4096> auriga_harness__DOT__data_memory;
        VlUnpacked<IData/*31:0*/, 32> auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile;
        VlUnpacked<CData/*1:0*/, 256> auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__u_BranchPredictionUnit__DOT__BHT;
        VlUnpacked<IData/*31:0*/, 32> auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile;
        VlUnpacked<CData/*0:0*/, 6> __Vm_traceActivity;
    };
    VlTriggerScheduler __VtrigSched_hd956e499__0;
    VlTriggerScheduler __VtrigSched_h5784ef6c__0;
    VlTriggerVec<1> __VstlTriggered;
    VlTriggerVec<1> __VicoTriggered;
    VlTriggerVec<4> __VactTriggered;
    VlTriggerVec<4> __VnbaTriggered;

    // INTERNAL VARIABLES
    Vauriga_harness__Syms* const vlSymsp;

    // CONSTRUCTORS
    Vauriga_harness___024root(Vauriga_harness__Syms* symsp, const char* v__name);
    ~Vauriga_harness___024root();
    VL_UNCOPYABLE(Vauriga_harness___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
