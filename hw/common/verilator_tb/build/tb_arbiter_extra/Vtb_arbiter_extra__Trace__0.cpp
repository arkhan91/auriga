// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Tracing implementation internals

#include "verilated_vcd_c.h"
#include "Vtb_arbiter_extra__Syms.h"


void Vtb_arbiter_extra___024root__trace_chg_0_sub_0(Vtb_arbiter_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp);

void Vtb_arbiter_extra___024root__trace_chg_0(void* voidSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_arbiter_extra___024root__trace_chg_0\n"); );
    // Body
    Vtb_arbiter_extra___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_arbiter_extra___024root*>(voidSelf);
    Vtb_arbiter_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    if (VL_UNLIKELY(!vlSymsp->__Vm_activity)) return;
    Vtb_arbiter_extra___024root__trace_chg_0_sub_0((&vlSymsp->TOP), bufp);
}

void Vtb_arbiter_extra___024root__trace_chg_0_sub_0(Vtb_arbiter_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_arbiter_extra___024root__trace_chg_0_sub_0\n"); );
    Vtb_arbiter_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode + 0);
    if (VL_UNLIKELY(((vlSelfRef.__Vm_traceActivity[1U] 
                      | vlSelfRef.__Vm_traceActivity[2U])))) {
        bufp->chgCData(oldp+0,(vlSelfRef.tb_arbiter_extra__DOT__u_arbiter__DOT__arbiter_grant),4);
        bufp->chgBit(oldp+1,(vlSelfRef.tb_arbiter_extra__DOT__grant_valid));
        bufp->chgCData(oldp+2,(vlSelfRef.tb_arbiter_extra__DOT____Vcellinp__u_arbiter__priority_p_i[3]),3);
        bufp->chgCData(oldp+3,(vlSelfRef.tb_arbiter_extra__DOT____Vcellinp__u_arbiter__priority_p_i[2]),3);
        bufp->chgCData(oldp+4,(vlSelfRef.tb_arbiter_extra__DOT____Vcellinp__u_arbiter__priority_p_i[1]),3);
        bufp->chgCData(oldp+5,(vlSelfRef.tb_arbiter_extra__DOT____Vcellinp__u_arbiter__priority_p_i[0]),3);
    }
    if (VL_UNLIKELY((vlSelfRef.__Vm_traceActivity[3U]))) {
        bufp->chgCData(oldp+6,((0x0000000fU & (IData)(vlSelfRef.tb_arbiter_extra__DOT__u_counter__DOT__cnt_q))),4);
        bufp->chgBit(oldp+7,((1U & ((IData)(vlSelfRef.tb_arbiter_extra__DOT__u_counter__DOT__cnt_q) 
                                    >> 4U))));
        bufp->chgCData(oldp+8,(vlSelfRef.tb_arbiter_extra__DOT__u_counter__DOT__cnt_q),5);
    }
    bufp->chgBit(oldp+9,(vlSelfRef.tb_arbiter_extra__DOT__clk));
    bufp->chgBit(oldp+10,(vlSelfRef.tb_arbiter_extra__DOT__arst_n));
    bufp->chgBit(oldp+11,(vlSelfRef.tb_arbiter_extra__DOT__load));
    bufp->chgBit(oldp+12,(vlSelfRef.tb_arbiter_extra__DOT__count_up));
    bufp->chgCData(oldp+13,(vlSelfRef.tb_arbiter_extra__DOT__load_data),4);
    bufp->chgCData(oldp+14,(vlSelfRef.tb_arbiter_extra__DOT__requests),4);
    bufp->chgCData(oldp+15,(vlSelfRef.tb_arbiter_extra__DOT__weights[3]),3);
    bufp->chgCData(oldp+16,(vlSelfRef.tb_arbiter_extra__DOT__weights[2]),3);
    bufp->chgCData(oldp+17,(vlSelfRef.tb_arbiter_extra__DOT__weights[1]),3);
    bufp->chgCData(oldp+18,(vlSelfRef.tb_arbiter_extra__DOT__weights[0]),3);
    bufp->chgCData(oldp+19,((0x0000001fU & ((IData)(vlSelfRef.tb_arbiter_extra__DOT__load)
                                             ? (IData)(vlSelfRef.tb_arbiter_extra__DOT__load_data)
                                             : ((IData)(vlSelfRef.tb_arbiter_extra__DOT__count_up)
                                                 ? 
                                                ((IData)(1U) 
                                                 + (IData)(vlSelfRef.tb_arbiter_extra__DOT__u_counter__DOT__cnt_q))
                                                 : 
                                                ((IData)(vlSelfRef.tb_arbiter_extra__DOT__u_counter__DOT__cnt_q) 
                                                 - (IData)(1U)))))),5);
}

void Vtb_arbiter_extra___024root__trace_cleanup(void* voidSelf, VerilatedVcd* /*unused*/) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_arbiter_extra___024root__trace_cleanup\n"); );
    // Body
    Vtb_arbiter_extra___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_arbiter_extra___024root*>(voidSelf);
    Vtb_arbiter_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    vlSymsp->__Vm_activity = false;
    vlSymsp->TOP.__Vm_traceActivity[0U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[1U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[2U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[3U] = 0U;
}
