// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vauriga_harness.h for the primary calling header

#include "Vauriga_harness__pch.h"
#include "Vauriga_harness___024root.h"

VL_ATTR_COLD void Vauriga_harness___024root___eval_initial__TOP(Vauriga_harness___024root* vlSelf);
VlCoroutine Vauriga_harness___024root___eval_initial__TOP__Vtiming__0(Vauriga_harness___024root* vlSelf);

void Vauriga_harness___024root___eval_initial(Vauriga_harness___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root___eval_initial\n"); );
    // Body
    Vauriga_harness___024root___eval_initial__TOP(vlSelf);
    Vauriga_harness___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    vlSelf->__Vtrigprevexpr___TOP__arst_ni__0 = vlSelf->arst_ni;
    vlSelf->__Vtrigprevexpr___TOP__clk_i__0 = vlSelf->clk_i;
}

extern const VlWide<8>/*255:0*/ Vauriga_harness__ConstPool__CONST_hd833c4b9_0;
extern const VlWide<8>/*255:0*/ Vauriga_harness__ConstPool__CONST_he17563c6_0;

VL_INLINE_OPT VlCoroutine Vauriga_harness___024root___eval_initial__TOP__Vtiming__0(Vauriga_harness___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root___eval_initial__TOP__Vtiming__0\n"); );
    // Init
    IData/*31:0*/ auriga_harness__DOT____Vrepeat0;
    auriga_harness__DOT____Vrepeat0 = 0;
    VlWide<5>/*159:0*/ __Vtemp_1;
    // Body
    VL_WRITEF("Starting simulation...\n");
    __Vtemp_1[0U] = 0x656e6368U;
    __Vtemp_1[1U] = 0x6c745f62U;
    __Vtemp_1[2U] = 0x65666175U;
    __Vtemp_1[3U] = 0x73655f64U;
    __Vtemp_1[4U] = 0x75U;
    if (VL_TESTPLUSARGS_I(VL_CVT_PACK_STR_NW(5, __Vtemp_1))) {
        VL_READMEM_N(true, 32, 4096, 0, VL_CVT_PACK_STR_NW(8, Vauriga_harness__ConstPool__CONST_hd833c4b9_0)
                     ,  &(vlSelf->auriga_harness__DOT__instruction_memory)
                     , 0, ~0ULL);
    } else {
        VL_READMEM_N(true, 32, 4096, 0, VL_CVT_PACK_STR_NW(8, Vauriga_harness__ConstPool__CONST_he17563c6_0)
                     ,  &(vlSelf->auriga_harness__DOT__instruction_memory)
                     , 0, ~0ULL);
    }
    vlSelf->auriga_harness__DOT__data_memory[1U] = 0xdeadbeefU;
    vlSelf->auriga_harness__DOT__data_memory[2U] = 0xcafebabeU;
    vlSelf->auriga_harness__DOT__data_memory[3U] = 0x12345678U;
    vlSelf->auriga_harness__DOT__data_memory[4U] = 0xfedcba98U;
    co_await vlSelf->__VtrigSched_hd956e499__0.trigger(0U, 
                                                       nullptr, 
                                                       "@(posedge arst_ni)", 
                                                       "harness.sv", 
                                                       163);
    auriga_harness__DOT____Vrepeat0 = 0x64U;
    while (VL_LTS_III(32, 0U, auriga_harness__DOT____Vrepeat0)) {
        co_await vlSelf->__VtrigSched_h5784ef6c__0.trigger(0U, 
                                                           nullptr, 
                                                           "@(posedge clk_i)", 
                                                           "harness.sv", 
                                                           166);
        auriga_harness__DOT____Vrepeat0 = (auriga_harness__DOT____Vrepeat0 
                                           - (IData)(1U));
    }
    VL_WRITEF("Simulation complete.\n");
    VL_FINISH_MT("harness.sv", 170, "");
}

void Vauriga_harness___024root___ico_sequent__TOP__0(Vauriga_harness___024root* vlSelf);

void Vauriga_harness___024root___eval_ico(Vauriga_harness___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root___eval_ico\n"); );
    // Body
    if ((1ULL & vlSelf->__VicoTriggered.word(0U))) {
        Vauriga_harness___024root___ico_sequent__TOP__0(vlSelf);
    }
}

void Vauriga_harness___024root___eval_triggers__ico(Vauriga_harness___024root* vlSelf);

bool Vauriga_harness___024root___eval_phase__ico(Vauriga_harness___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root___eval_phase__ico\n"); );
    // Init
    CData/*0:0*/ __VicoExecute;
    // Body
    Vauriga_harness___024root___eval_triggers__ico(vlSelf);
    __VicoExecute = vlSelf->__VicoTriggered.any();
    if (__VicoExecute) {
        Vauriga_harness___024root___eval_ico(vlSelf);
    }
    return (__VicoExecute);
}

void Vauriga_harness___024root___eval_act(Vauriga_harness___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root___eval_act\n"); );
}

VL_INLINE_OPT void Vauriga_harness___024root___nba_sequent__TOP__0(Vauriga_harness___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root___nba_sequent__TOP__0\n"); );
    // Init
    IData/*31:0*/ __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__Vfuncout;
    __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction;
    __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction = 0;
    IData/*31:0*/ __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_writeback__DOT__select_writeback_result__4__Vfuncout;
    __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_writeback__DOT__select_writeback_result__4__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_writeback__DOT__select_writeback_result__4__alu_result;
    __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_writeback__DOT__select_writeback_result__4__alu_result = 0;
    IData/*31:0*/ __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_writeback__DOT__select_writeback_result__4__mem_read_data;
    __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_writeback__DOT__select_writeback_result__4__mem_read_data = 0;
    CData/*0:0*/ __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_writeback__DOT__select_writeback_result__4__mem_sel;
    __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_writeback__DOT__select_writeback_result__4__mem_sel = 0;
    SData/*11:0*/ __Vdlyvdim0__auriga_harness__DOT__data_memory__v0;
    __Vdlyvdim0__auriga_harness__DOT__data_memory__v0 = 0;
    IData/*31:0*/ __Vdlyvval__auriga_harness__DOT__data_memory__v0;
    __Vdlyvval__auriga_harness__DOT__data_memory__v0 = 0;
    CData/*0:0*/ __Vdlyvset__auriga_harness__DOT__data_memory__v0;
    __Vdlyvset__auriga_harness__DOT__data_memory__v0 = 0;
    // Body
    __Vdlyvset__auriga_harness__DOT__data_memory__v0 = 0U;
    vlSelf->__Vdlyvset__auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile__v0 = 0U;
    vlSelf->__Vdlyvset__auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile__v1 = 0U;
    vlSelf->__Vdlyvset__auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile__v0 = 0U;
    vlSelf->__Vdlyvset__auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile__v1 = 0U;
    if ((1U & (~ (IData)(vlSelf->arst_ni)))) {
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__unnamedblk1__DOT__i = 0x20U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__unnamedblk1__DOT__i = 0x20U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mhartid_q = 0U;
    }
    if (vlSelf->arst_ni) {
        if ((((vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[0U] 
               >> 1U) & (0U != (0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[1U] 
                                         >> 0x15U)))) 
             & (~ (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__stall)))) {
            vlSelf->__Vdlyvval__auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile__v0 
                = vlSelf->auriga_harness__DOT__u_core__DOT__alu_result_wb;
            vlSelf->__Vdlyvset__auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile__v0 = 1U;
            vlSelf->__Vdlyvdim0__auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile__v0 
                = (0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[1U] 
                            >> 0x15U));
        }
        if ((((vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[0U] 
               >> 1U) & (0U != (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__rd_wb))) 
             & (~ (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__stall_r)))) {
            vlSelf->__Vdlyvval__auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile__v0 
                = vlSelf->auriga_harness__DOT__u_core__DOT__alu_result_wb;
            vlSelf->__Vdlyvset__auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile__v0 = 1U;
            vlSelf->__Vdlyvdim0__auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile__v0 
                = vlSelf->auriga_harness__DOT__u_core__DOT__rd_wb;
        }
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sip_q 
            = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sip_d;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mip_q 
            = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mip_d;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mcycle_q 
            = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mcycle_d;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__minstret_q 
            = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__minstret_d;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__priv_level_q 
            = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__priv_level_d;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__satp_q 
            = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__satp_d;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__stval_q 
            = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__stval_d;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__scause_q 
            = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__scause_d;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sepc_q 
            = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sepc_d;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__stvec_q 
            = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__stvec_d;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sie_q 
            = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sie_d;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sscratch_q 
            = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sscratch_d;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__misa_q 
            = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__misa_d;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mie_q 
            = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mie_d;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mtvec_q 
            = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mtvec_d;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mscratch_q 
            = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mscratch_d;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sstatus_q 
            = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sstatus_d;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mtval_q 
            = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mtval_d;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mepc_q 
            = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mepc_d;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mcause_q 
            = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mcause_d;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_q 
            = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d;
        vlSelf->auriga_harness__DOT__mock_inst_data 
            = ((IData)(vlSelf->inst_req_o) ? vlSelf->auriga_harness__DOT__instruction_memory
               [(0x3fU & (vlSelf->inst_addr_o >> 2U))]
                : 0U);
        if (vlSelf->data_mem_req_o) {
            if (vlSelf->data_mem_wen_o) {
                __Vdlyvval__auriga_harness__DOT__data_memory__v0 
                    = vlSelf->data_mem_wdata_o;
                __Vdlyvset__auriga_harness__DOT__data_memory__v0 = 1U;
                __Vdlyvdim0__auriga_harness__DOT__data_memory__v0 
                    = (0x3fU & (vlSelf->data_mem_addr_o 
                                >> 2U));
            }
        }
        if ((1U & (~ (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__stall_r)))) {
            vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instr_valid_q 
                = vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instr_valid_d;
            vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instr_req_q 
                = vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instr_req_d;
            vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__program_cnt_q 
                = vlSelf->inst_addr_o;
            vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__program_counter_q 
                = vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__program_counter_d;
            vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q 
                = vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_d;
            vlSelf->auriga_harness__DOT__u_core__DOT__u_core_writeback__DOT__mem_read_data_q 
                = ((0x100U & vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U])
                    ? ((0x80U & vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U])
                        ? 0U : ((0x40U & vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U])
                                 ? (0xffffU & vlSelf->auriga_harness__DOT__mock_data_mem_rdata)
                                 : (0xffU & vlSelf->auriga_harness__DOT__mock_data_mem_rdata)))
                    : ((0x80U & vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U])
                        ? ((0x40U & vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U])
                            ? 0U : vlSelf->auriga_harness__DOT__mock_data_mem_rdata)
                        : ((0x40U & vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U])
                            ? (((- (IData)((1U & (vlSelf->auriga_harness__DOT__mock_data_mem_rdata 
                                                  >> 0xfU)))) 
                                << 0x10U) | (0xffffU 
                                             & vlSelf->auriga_harness__DOT__mock_data_mem_rdata))
                            : (((- (IData)((1U & (vlSelf->auriga_harness__DOT__mock_data_mem_rdata 
                                                  >> 7U)))) 
                                << 8U) | (0xffU & vlSelf->auriga_harness__DOT__mock_data_mem_rdata)))));
        }
        vlSelf->auriga_harness__DOT__mock_data_mem_rdata 
            = ((IData)(vlSelf->data_mem_req_o) ? ((IData)(vlSelf->data_mem_ren_o)
                                                   ? 
                                                  vlSelf->auriga_harness__DOT__data_memory
                                                  [
                                                  (0x3fU 
                                                   & (vlSelf->data_mem_addr_o 
                                                      >> 2U))]
                                                   : 0U)
                : 0U);
        if ((1U & (~ (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__stall_r)))) {
            vlSelf->auriga_harness__DOT__u_core__DOT__u_core_writeback__DOT__alu_result_q 
                = vlSelf->auriga_harness__DOT__u_core__DOT__alu_result_mem;
            vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[0U] 
                = vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[0U];
            vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[1U] 
                = vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[1U];
            vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U] 
                = vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U];
            vlSelf->auriga_harness__DOT__u_core__DOT__alu_result_mem 
                = vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[0U];
            vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[0U] 
                = vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[0U];
            vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[1U] 
                = vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U];
            vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                = vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U];
            if (((0U != (7U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                               >> 0x12U))) & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__csr_valid))) {
                vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[0U] 
                    = vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__alu_result_d[0U];
                vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[1U] 
                    = vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__alu_result_d[1U];
                vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[2U] 
                    = vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__alu_result_d[2U];
                vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[3U] 
                    = vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__alu_result_d[3U];
                vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[2U] 
                    = ((0xfU & vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[2U]) 
                       | (vlSelf->auriga_harness__DOT__u_core__DOT__csr_rdata 
                          << 4U));
                vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[3U] 
                    = (vlSelf->auriga_harness__DOT__u_core__DOT__csr_rdata 
                       >> 0x1cU);
            } else if (((vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[0U] 
                         >> 2U) & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__valid_q))) {
                vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[0U] 
                    = vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__alu_result_d[0U];
                vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[1U] 
                    = vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__alu_result_d[1U];
                vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[2U] 
                    = vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__alu_result_d[2U];
                vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[3U] 
                    = vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__alu_result_d[3U];
                vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[2U] 
                    = ((0xfU & vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[2U]) 
                       | (((4U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_op_q))
                            ? ((2U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_op_q))
                                ? ((1U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_op_q))
                                    ? ((0U == vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q)
                                        ? vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q
                                        : VL_MODDIV_III(32, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q))
                                    : ((0U == vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q)
                                        ? vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q
                                        : VL_MODDIVS_III(32, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q)))
                                : ((1U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_op_q))
                                    ? ((0U == vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q)
                                        ? 0xffffffffU
                                        : VL_DIV_III(32, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q))
                                    : ((0U == vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q)
                                        ? 0xffffffffU
                                        : VL_DIVS_III(32, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q))))
                            : ((2U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_op_q))
                                ? (IData)((vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_result_unsigned 
                                           >> 0x20U))
                                : ((1U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_op_q))
                                    ? (IData)((VL_MULS_QQQ(64, 
                                                           VL_EXTENDS_QI(64,32, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q), 
                                                           VL_EXTENDS_QI(64,32, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q)) 
                                               >> 0x20U))
                                    : (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_result_unsigned)))) 
                          << 4U));
                vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[3U] 
                    = (((4U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_op_q))
                         ? ((2U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_op_q))
                             ? ((1U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_op_q))
                                 ? ((0U == vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q)
                                     ? vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q
                                     : VL_MODDIV_III(32, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q))
                                 : ((0U == vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q)
                                     ? vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q
                                     : VL_MODDIVS_III(32, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q)))
                             : ((1U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_op_q))
                                 ? ((0U == vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q)
                                     ? 0xffffffffU : 
                                    VL_DIV_III(32, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q))
                                 : ((0U == vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q)
                                     ? 0xffffffffU : 
                                    VL_DIVS_III(32, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q))))
                         : ((2U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_op_q))
                             ? (IData)((vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_result_unsigned 
                                        >> 0x20U)) : 
                            ((1U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_op_q))
                              ? (IData)((VL_MULS_QQQ(64, 
                                                     VL_EXTENDS_QI(64,32, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q), 
                                                     VL_EXTENDS_QI(64,32, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q)) 
                                         >> 0x20U))
                              : (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_result_unsigned)))) 
                       >> 0x1cU);
            } else {
                vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[0U] 
                    = vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__alu_result_d[0U];
                vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[1U] 
                    = vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__alu_result_d[1U];
                vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[2U] 
                    = vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__alu_result_d[2U];
                vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[3U] 
                    = vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__alu_result_d[3U];
            }
        }
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q 
            = vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[1U];
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q 
            = vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U];
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_op_q 
            = (7U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[0U] 
                     >> 3U));
    } else {
        vlSelf->__Vdlyvset__auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile__v1 = 1U;
        vlSelf->__Vdlyvset__auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile__v1 = 1U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sip_q = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mip_q = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mcycle_q = 0ULL;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__minstret_q = 0ULL;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__priv_level_q = 3U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__satp_q = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__stval_q = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__scause_q = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sepc_q = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__stvec_q = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sie_q = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sscratch_q = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__misa_q = 0x40041104U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mie_q = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mtvec_q = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mscratch_q = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sstatus_q = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mtval_q = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mepc_q = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mcause_q = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_q = 0U;
        vlSelf->auriga_harness__DOT__mock_inst_data = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instr_valid_q = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instr_req_q = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__program_cnt_q = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__program_counter_q = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_writeback__DOT__mem_read_data_q = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_writeback__DOT__alu_result_q = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[0U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[1U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U] = 0U;
        vlSelf->auriga_harness__DOT__mock_data_mem_rdata = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__alu_result_mem = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[0U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[1U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[0U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[1U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[2U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[3U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_op_q = 0U;
    }
    vlSelf->auriga_harness__DOT__mock_inst_grnt = 1U;
    vlSelf->auriga_harness__DOT__mock_data_mem_grnt = 1U;
    vlSelf->auriga_harness__DOT__mock_inst_valid = 
        ((IData)(vlSelf->arst_ni) && (IData)(vlSelf->inst_req_o));
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sip_d 
        = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sip_q;
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sip_d 
        = (0xfffffdffU & vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sip_d);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sip_d 
        = (0xffffffdfU & vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sip_d);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sip_d 
        = (0xfffffffdU & vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sip_d);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mip_d 
        = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mip_q;
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mip_d 
        = (0xfffff7ffU & vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mip_d);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mip_d 
        = (0xffffff7fU & vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mip_d);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mip_d 
        = (0xfffffff7U & vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mip_d);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mcycle_d 
        = (1ULL + vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mcycle_q);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__minstret_d 
        = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__minstret_q;
    vlSelf->inst_req_o = vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instr_req_q;
    vlSelf->inst_addr_o = vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__program_counter_q;
    __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction 
        = vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q;
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__Vstatic__imm 
        = ((0x40U & __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction)
            ? ((0x20U & __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction)
                ? ((0x10U & __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction)
                    ? 0U : ((8U & __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction)
                             ? ((4U & __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction)
                                 ? ((2U & __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction)
                                     ? ((1U & __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction)
                                         ? (((- (IData)(
                                                        (__Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction 
                                                         >> 0x1fU))) 
                                             << 0x14U) 
                                            | ((0xff000U 
                                                & __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction) 
                                               | ((0x800U 
                                                   & (__Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction 
                                                      >> 9U)) 
                                                  | (0x7feU 
                                                     & (__Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction 
                                                        >> 0x14U)))))
                                         : 0U) : 0U)
                                 : 0U) : ((4U & __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction)
                                           ? ((2U & __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction)
                                               ? ((1U 
                                                   & __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction)
                                                   ? 
                                                  (((- (IData)(
                                                               (__Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction 
                                                                >> 0x1fU))) 
                                                    << 0xcU) 
                                                   | (__Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction 
                                                      >> 0x14U))
                                                   : 0U)
                                               : 0U)
                                           : ((2U & __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction)
                                               ? ((1U 
                                                   & __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction)
                                                   ? 
                                                  (((- (IData)(
                                                               (__Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction 
                                                                >> 0x1fU))) 
                                                    << 0xcU) 
                                                   | ((0x800U 
                                                       & (__Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction 
                                                          << 4U)) 
                                                      | ((0x7e0U 
                                                          & (__Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction 
                                                             >> 0x14U)) 
                                                         | (0x1eU 
                                                            & (__Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction 
                                                               >> 7U)))))
                                                   : 0U)
                                               : 0U))))
                : 0U) : ((0x20U & __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction)
                          ? ((0x10U & __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction)
                              ? ((8U & __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction)
                                  ? 0U : ((4U & __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction)
                                           ? ((2U & __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction)
                                               ? ((1U 
                                                   & __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction)
                                                   ? 
                                                  (0xfffff000U 
                                                   & __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction)
                                                   : 0U)
                                               : 0U)
                                           : 0U)) : 
                             ((8U & __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction)
                               ? 0U : ((4U & __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction)
                                        ? 0U : ((2U 
                                                 & __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction)
                                                 ? 
                                                ((1U 
                                                  & __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction)
                                                  ? 
                                                 (((- (IData)(
                                                              (__Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction 
                                                               >> 0x1fU))) 
                                                   << 0xcU) 
                                                  | ((0xfe0U 
                                                      & (__Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction 
                                                         >> 0x14U)) 
                                                     | (0x1fU 
                                                        & (__Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction 
                                                           >> 7U))))
                                                  : 0U)
                                                 : 0U))))
                          : ((0x10U & __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction)
                              ? ((8U & __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction)
                                  ? 0U : ((4U & __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction)
                                           ? ((2U & __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction)
                                               ? ((1U 
                                                   & __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction)
                                                   ? 
                                                  (0xfffff000U 
                                                   & __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction)
                                                   : 0U)
                                               : 0U)
                                           : ((2U & __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction)
                                               ? ((1U 
                                                   & __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction)
                                                   ? 
                                                  (((- (IData)(
                                                               (__Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction 
                                                                >> 0x1fU))) 
                                                    << 0xcU) 
                                                   | (__Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction 
                                                      >> 0x14U))
                                                   : 0U)
                                               : 0U)))
                              : ((8U & __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction)
                                  ? 0U : ((4U & __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction)
                                           ? 0U : (
                                                   (2U 
                                                    & __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction)
                                                    ? 
                                                   ((1U 
                                                     & __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction)
                                                     ? 
                                                    (((- (IData)(
                                                                 (__Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction 
                                                                  >> 0x1fU))) 
                                                      << 0xcU) 
                                                     | (__Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__instruction 
                                                        >> 0x14U))
                                                     : 0U)
                                                    : 0U))))));
    __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__Vfuncout 
        = vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__Vstatic__imm;
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__imm_full 
        = __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__3__Vfuncout;
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__is_mul_div 
        = (IData)((0x2000033U == (0xfe00007fU & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)));
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__is_mul = 0U;
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__is_div = 0U;
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mul_div_req_o = 0U;
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mul_div_valid_o = 0U;
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mul_op = 0U;
    if (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__is_mul_div) {
        if ((1U & (~ (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q 
                      >> 0xeU)))) {
            vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__is_mul = 1U;
        }
        if ((0x4000U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
            vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__is_div = 1U;
            vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mul_op 
                = ((0x2000U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)
                    ? ((0x1000U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)
                        ? 7U : 6U) : ((0x1000U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)
                                       ? 5U : 4U));
        } else {
            vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mul_op 
                = ((0x2000U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)
                    ? ((0x1000U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)
                        ? 3U : 2U) : ((0x1000U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)
                                       ? 1U : 0U));
        }
    }
    if ((1U & (~ (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q 
                  >> 6U)))) {
        if ((0x20U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
            if ((0x10U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
                if ((1U & (~ (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q 
                              >> 3U)))) {
                    if ((1U & (~ (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q 
                                  >> 2U)))) {
                        if ((2U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
                            if ((1U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
                                if (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__is_mul_div) {
                                    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mul_div_req_o = 1U;
                                    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mul_div_valid_o = 1U;
                                    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mul_div_op_o 
                                        = vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mul_op;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (__Vdlyvset__auriga_harness__DOT__data_memory__v0) {
        vlSelf->auriga_harness__DOT__data_memory[__Vdlyvdim0__auriga_harness__DOT__data_memory__v0] 
            = __Vdlyvval__auriga_harness__DOT__data_memory__v0;
    }
    __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_writeback__DOT__select_writeback_result__4__mem_sel 
        = (1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U] 
                 >> 5U));
    __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_writeback__DOT__select_writeback_result__4__mem_read_data 
        = vlSelf->auriga_harness__DOT__u_core__DOT__u_core_writeback__DOT__mem_read_data_q;
    __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_writeback__DOT__select_writeback_result__4__alu_result 
        = vlSelf->auriga_harness__DOT__u_core__DOT__u_core_writeback__DOT__alu_result_q;
    __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_writeback__DOT__select_writeback_result__4__Vfuncout 
        = ((IData)(__Vfunc_auriga_harness__DOT__u_core__DOT__u_core_writeback__DOT__select_writeback_result__4__mem_sel)
            ? __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_writeback__DOT__select_writeback_result__4__mem_read_data
            : __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_writeback__DOT__select_writeback_result__4__alu_result);
    vlSelf->auriga_harness__DOT__u_core__DOT__alu_result_wb 
        = __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_writeback__DOT__select_writeback_result__4__Vfuncout;
    vlSelf->data_mem_req_o = 0U;
    vlSelf->data_mem_valid_o = 0U;
    vlSelf->data_mem_ren_o = 0U;
    if ((0x100U & vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U])) {
        if ((1U & (~ (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                      >> 7U)))) {
            vlSelf->data_mem_req_o = 1U;
            vlSelf->data_mem_valid_o = 1U;
            vlSelf->data_mem_ren_o = 1U;
        }
    } else if ((0x80U & vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U])) {
        if ((1U & (~ (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                      >> 6U)))) {
            vlSelf->data_mem_req_o = 1U;
            vlSelf->data_mem_valid_o = 1U;
            if ((1U & (~ (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                          >> 3U)))) {
                vlSelf->data_mem_ren_o = 1U;
            }
        }
    } else {
        vlSelf->data_mem_req_o = 1U;
        vlSelf->data_mem_valid_o = 1U;
        vlSelf->data_mem_ren_o = 1U;
    }
    vlSelf->data_mem_wen_o = 0U;
    if ((1U & (~ (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                  >> 8U)))) {
        if ((0x80U & vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U])) {
            if ((1U & (~ (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                          >> 6U)))) {
                if ((8U & vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U])) {
                    vlSelf->data_mem_wen_o = 1U;
                }
            }
        }
    }
    vlSelf->data_mem_addr_o = vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[0U];
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__valid_q 
        = ((IData)(vlSelf->arst_ni) && (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT____Vcellinp__u_mul_div_unit__valid_i));
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_result_unsigned 
        = ((QData)((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q)) 
           * (QData)((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q)));
}

VL_INLINE_OPT void Vauriga_harness___024root___nba_sequent__TOP__1(Vauriga_harness___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root___nba_sequent__TOP__1\n"); );
    // Body
    if (vlSelf->arst_ni) {
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__u_BranchPredictionUnit__DOT__unnamedblk1__DOT__i = 0U;
        while (VL_GTS_III(32, 0x100U, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__u_BranchPredictionUnit__DOT__unnamedblk1__DOT__i)) {
            vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__u_BranchPredictionUnit__DOT__BHT[(0xffU 
                                                                                & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__u_BranchPredictionUnit__DOT__unnamedblk1__DOT__i)] = 0U;
            vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__u_BranchPredictionUnit__DOT__unnamedblk1__DOT__i 
                = ((IData)(1U) + vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__u_BranchPredictionUnit__DOT__unnamedblk1__DOT__i);
        }
    }
}

VL_INLINE_OPT void Vauriga_harness___024root___nba_sequent__TOP__2(Vauriga_harness___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root___nba_sequent__TOP__2\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__stall_r)))) {
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__rs2_data 
            = vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile
            [(0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__regfile_addr 
                       >> 7U))];
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__rs1_data 
            = vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile
            [(0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__regfile_addr 
                       >> 0xdU))];
    }
    if ((1U & (~ (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__stall)))) {
        vlSelf->auriga_harness__DOT__u_core__DOT__rs2_data 
            = vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile
            [(0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] 
                       >> 0x15U))];
        vlSelf->auriga_harness__DOT__u_core__DOT__rs1_data 
            = vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile
            [(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] 
              >> 0x1bU)];
    }
}

VL_INLINE_OPT void Vauriga_harness___024root___nba_comb__TOP__0(Vauriga_harness___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root___nba_comb__TOP__0\n"); );
    // Init
    CData/*0:0*/ __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__update_pc__2__branch;
    __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__update_pc__2__branch = 0;
    CData/*0:0*/ __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__update_pc__2__flush;
    __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__update_pc__2__flush = 0;
    CData/*0:0*/ __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__update_pc__2__exception;
    __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__update_pc__2__exception = 0;
    IData/*31:0*/ __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__update_pc__2__branch_target;
    __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__update_pc__2__branch_target = 0;
    IData/*31:0*/ __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__update_pc__2__next_pc;
    __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__update_pc__2__next_pc = 0;
    IData/*31:0*/ __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__update_pc__2__predicted_pc_i;
    __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__update_pc__2__predicted_pc_i = 0;
    // Body
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__u_BranchPredictionUnit__DOT__state 
        = vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__u_BranchPredictionUnit__DOT__BHT
        [(0xffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__program_counter_q 
                   >> 2U))];
    __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__update_pc__2__predicted_pc_i 
        = ((2U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__u_BranchPredictionUnit__DOT__state))
            ? 0U : ((IData)(4U) + vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__program_counter_q));
    __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__update_pc__2__next_pc 
        = vlSelf->inst_addr_o;
    __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__update_pc__2__branch_target = 0U;
    __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__update_pc__2__exception = 0U;
    __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__update_pc__2__flush = 0U;
    __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__update_pc__2__branch = 0U;
    {
        if (__Vfunc_auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__update_pc__2__branch) {
            vlSelf->__Vfunc_auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__update_pc__2__Vfuncout 
                = __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__update_pc__2__branch_target;
            goto __Vlabel1;
        } else if ((((IData)(__Vfunc_auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__update_pc__2__flush) 
                     | (IData)(__Vfunc_auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__update_pc__2__exception)) 
                    | ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__u_BranchPredictionUnit__DOT__state) 
                       >> 1U))) {
            vlSelf->__Vfunc_auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__update_pc__2__Vfuncout 
                = __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__update_pc__2__next_pc;
            goto __Vlabel1;
        } else {
            vlSelf->__Vfunc_auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__update_pc__2__Vfuncout 
                = __Vfunc_auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__update_pc__2__predicted_pc_i;
            goto __Vlabel1;
        }
        __Vlabel1: ;
    }
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__program_counter_d 
        = vlSelf->__Vfunc_auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__update_pc__2__Vfuncout;
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instr_req_d = 1U;
    if (vlSelf->auriga_harness__DOT__mock_inst_valid) {
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instr_valid_d = 1U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_d 
            = vlSelf->auriga_harness__DOT__mock_inst_data;
    } else {
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instr_valid_d = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_d 
            = vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q;
    }
}

VL_INLINE_OPT void Vauriga_harness___024root___nba_comb__TOP__1(Vauriga_harness___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root___nba_comb__TOP__1\n"); );
    // Body
    if (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__is_mul_div) {
        vlSelf->auriga_harness__DOT__u_core__DOT__operands_dec[1U] 
            = (IData)((((QData)((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__rs1_data)) 
                        << 0x20U) | (QData)((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__rs2_data))));
        vlSelf->auriga_harness__DOT__u_core__DOT__operands_dec[2U] 
            = (IData)(((((QData)((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__rs1_data)) 
                         << 0x20U) | (QData)((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__rs2_data))) 
                       >> 0x20U));
    }
    vlSelf->auriga_harness__DOT__u_core__DOT__operands_dec[1U] 
        = (IData)((((QData)((IData)(((1U == (3U & ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl) 
                                                   >> 8U)))
                                      ? vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__rs1_data
                                      : ((0U == (3U 
                                                 & ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl) 
                                                    >> 8U)))
                                          ? vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__imm_full
                                          : 0U)))) 
                    << 0x20U) | (QData)((IData)(((1U 
                                                  == 
                                                  (3U 
                                                   & ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl) 
                                                      >> 6U)))
                                                  ? vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__rs2_data
                                                  : 
                                                 ((0U 
                                                   == 
                                                   (3U 
                                                    & ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl) 
                                                       >> 6U)))
                                                   ? vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__imm_full
                                                   : 0U))))));
    vlSelf->auriga_harness__DOT__u_core__DOT__operands_dec[2U] 
        = (IData)(((((QData)((IData)(((1U == (3U & 
                                              ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl) 
                                               >> 8U)))
                                       ? vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__rs1_data
                                       : ((0U == (3U 
                                                  & ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl) 
                                                     >> 8U)))
                                           ? vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__imm_full
                                           : 0U)))) 
                     << 0x20U) | (QData)((IData)(((1U 
                                                   == 
                                                   (3U 
                                                    & ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl) 
                                                       >> 6U)))
                                                   ? vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__rs2_data
                                                   : 
                                                  ((0U 
                                                    == 
                                                    (3U 
                                                     & ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl) 
                                                        >> 6U)))
                                                    ? vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__imm_full
                                                    : 0U))))) 
                   >> 0x20U));
}

void Vauriga_harness___024root___nba_sequent__TOP__3(Vauriga_harness___024root* vlSelf);

void Vauriga_harness___024root___eval_nba(Vauriga_harness___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root___eval_nba\n"); );
    // Body
    if ((1ULL & vlSelf->__VnbaTriggered.word(0U))) {
        Vauriga_harness___024root___nba_sequent__TOP__0(vlSelf);
        vlSelf->__Vm_traceActivity[1U] = 1U;
    }
    if ((4ULL & vlSelf->__VnbaTriggered.word(0U))) {
        Vauriga_harness___024root___nba_sequent__TOP__1(vlSelf);
    }
    if ((2ULL & vlSelf->__VnbaTriggered.word(0U))) {
        Vauriga_harness___024root___nba_sequent__TOP__2(vlSelf);
        vlSelf->__Vm_traceActivity[2U] = 1U;
    }
    if ((1ULL & vlSelf->__VnbaTriggered.word(0U))) {
        Vauriga_harness___024root___nba_sequent__TOP__3(vlSelf);
        vlSelf->__Vm_traceActivity[3U] = 1U;
    }
    if ((5ULL & vlSelf->__VnbaTriggered.word(0U))) {
        Vauriga_harness___024root___nba_comb__TOP__0(vlSelf);
        vlSelf->__Vm_traceActivity[4U] = 1U;
    }
    if ((3ULL & vlSelf->__VnbaTriggered.word(0U))) {
        Vauriga_harness___024root___nba_comb__TOP__1(vlSelf);
        vlSelf->__Vm_traceActivity[5U] = 1U;
    }
}

void Vauriga_harness___024root___timing_resume(Vauriga_harness___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root___timing_resume\n"); );
    // Body
    if ((8ULL & vlSelf->__VactTriggered.word(0U))) {
        vlSelf->__VtrigSched_hd956e499__0.resume("@(posedge arst_ni)");
    }
    if ((2ULL & vlSelf->__VactTriggered.word(0U))) {
        vlSelf->__VtrigSched_h5784ef6c__0.resume("@(posedge clk_i)");
    }
}

void Vauriga_harness___024root___timing_commit(Vauriga_harness___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root___timing_commit\n"); );
    // Body
    if ((! (8ULL & vlSelf->__VactTriggered.word(0U)))) {
        vlSelf->__VtrigSched_hd956e499__0.commit("@(posedge arst_ni)");
    }
    if ((! (2ULL & vlSelf->__VactTriggered.word(0U)))) {
        vlSelf->__VtrigSched_h5784ef6c__0.commit("@(posedge clk_i)");
    }
}

void Vauriga_harness___024root___eval_triggers__act(Vauriga_harness___024root* vlSelf);

bool Vauriga_harness___024root___eval_phase__act(Vauriga_harness___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root___eval_phase__act\n"); );
    // Init
    VlTriggerVec<4> __VpreTriggered;
    CData/*0:0*/ __VactExecute;
    // Body
    Vauriga_harness___024root___eval_triggers__act(vlSelf);
    Vauriga_harness___024root___timing_commit(vlSelf);
    __VactExecute = vlSelf->__VactTriggered.any();
    if (__VactExecute) {
        __VpreTriggered.andNot(vlSelf->__VactTriggered, vlSelf->__VnbaTriggered);
        vlSelf->__VnbaTriggered.thisOr(vlSelf->__VactTriggered);
        Vauriga_harness___024root___timing_resume(vlSelf);
        Vauriga_harness___024root___eval_act(vlSelf);
    }
    return (__VactExecute);
}

bool Vauriga_harness___024root___eval_phase__nba(Vauriga_harness___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root___eval_phase__nba\n"); );
    // Init
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = vlSelf->__VnbaTriggered.any();
    if (__VnbaExecute) {
        Vauriga_harness___024root___eval_nba(vlSelf);
        vlSelf->__VnbaTriggered.clear();
    }
    return (__VnbaExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vauriga_harness___024root___dump_triggers__ico(Vauriga_harness___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void Vauriga_harness___024root___dump_triggers__nba(Vauriga_harness___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void Vauriga_harness___024root___dump_triggers__act(Vauriga_harness___024root* vlSelf);
#endif  // VL_DEBUG

void Vauriga_harness___024root___eval(Vauriga_harness___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root___eval\n"); );
    // Init
    IData/*31:0*/ __VicoIterCount;
    CData/*0:0*/ __VicoContinue;
    IData/*31:0*/ __VnbaIterCount;
    CData/*0:0*/ __VnbaContinue;
    // Body
    __VicoIterCount = 0U;
    vlSelf->__VicoFirstIteration = 1U;
    __VicoContinue = 1U;
    while (__VicoContinue) {
        if (VL_UNLIKELY((0x64U < __VicoIterCount))) {
#ifdef VL_DEBUG
            Vauriga_harness___024root___dump_triggers__ico(vlSelf);
#endif
            VL_FATAL_MT("harness.sv", 3, "", "Input combinational region did not converge.");
        }
        __VicoIterCount = ((IData)(1U) + __VicoIterCount);
        __VicoContinue = 0U;
        if (Vauriga_harness___024root___eval_phase__ico(vlSelf)) {
            __VicoContinue = 1U;
        }
        vlSelf->__VicoFirstIteration = 0U;
    }
    __VnbaIterCount = 0U;
    __VnbaContinue = 1U;
    while (__VnbaContinue) {
        if (VL_UNLIKELY((0x64U < __VnbaIterCount))) {
#ifdef VL_DEBUG
            Vauriga_harness___024root___dump_triggers__nba(vlSelf);
#endif
            VL_FATAL_MT("harness.sv", 3, "", "NBA region did not converge.");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        __VnbaContinue = 0U;
        vlSelf->__VactIterCount = 0U;
        vlSelf->__VactContinue = 1U;
        while (vlSelf->__VactContinue) {
            if (VL_UNLIKELY((0x64U < vlSelf->__VactIterCount))) {
#ifdef VL_DEBUG
                Vauriga_harness___024root___dump_triggers__act(vlSelf);
#endif
                VL_FATAL_MT("harness.sv", 3, "", "Active region did not converge.");
            }
            vlSelf->__VactIterCount = ((IData)(1U) 
                                       + vlSelf->__VactIterCount);
            vlSelf->__VactContinue = 0U;
            if (Vauriga_harness___024root___eval_phase__act(vlSelf)) {
                vlSelf->__VactContinue = 1U;
            }
        }
        if (Vauriga_harness___024root___eval_phase__nba(vlSelf)) {
            __VnbaContinue = 1U;
        }
    }
}

#ifdef VL_DEBUG
void Vauriga_harness___024root___eval_debug_assertions(Vauriga_harness___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root___eval_debug_assertions\n"); );
    // Body
    if (VL_UNLIKELY((vlSelf->clk_i & 0xfeU))) {
        Verilated::overWidthError("clk_i");}
    if (VL_UNLIKELY((vlSelf->arst_ni & 0xfeU))) {
        Verilated::overWidthError("arst_ni");}
    if (VL_UNLIKELY((vlSelf->inst_grnt_i & 0xfeU))) {
        Verilated::overWidthError("inst_grnt_i");}
    if (VL_UNLIKELY((vlSelf->inst_valid_i & 0xfeU))) {
        Verilated::overWidthError("inst_valid_i");}
    if (VL_UNLIKELY((vlSelf->data_mem_grnt_i & 0xfeU))) {
        Verilated::overWidthError("data_mem_grnt_i");}
}
#endif  // VL_DEBUG
