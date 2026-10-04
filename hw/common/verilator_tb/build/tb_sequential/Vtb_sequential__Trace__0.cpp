// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Tracing implementation internals

#include "verilated_vcd_c.h"
#include "Vtb_sequential__Syms.h"


void Vtb_sequential___024root__trace_chg_0_sub_0(Vtb_sequential___024root* vlSelf, VerilatedVcd::Buffer* bufp);

void Vtb_sequential___024root__trace_chg_0(void* voidSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sequential___024root__trace_chg_0\n"); );
    // Body
    Vtb_sequential___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_sequential___024root*>(voidSelf);
    Vtb_sequential__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    if (VL_UNLIKELY(!vlSymsp->__Vm_activity)) return;
    Vtb_sequential___024root__trace_chg_0_sub_0((&vlSymsp->TOP), bufp);
}

void Vtb_sequential___024root__trace_chg_0_sub_0(Vtb_sequential___024root* vlSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sequential___024root__trace_chg_0_sub_0\n"); );
    Vtb_sequential__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode + 0);
    if (VL_UNLIKELY((vlSelfRef.__Vm_traceActivity[1U]))) {
        bufp->chgCData(oldp+0,((7U & (IData)(vlSelfRef.tb_sequential__DOT__u_counter__DOT__cnt_q))),3);
        bufp->chgBit(oldp+1,((1U & ((IData)(vlSelfRef.tb_sequential__DOT__u_sync_ff__DOT__sync_q) 
                                    >> 2U))));
        bufp->chgCData(oldp+2,((0x0000000fU & (((IData)(1U) 
                                                + (IData)(vlSelfRef.tb_sequential__DOT__u_counter__DOT__cnt_q)) 
                                               & (- (IData)(
                                                            (5U 
                                                             != (IData)(vlSelfRef.tb_sequential__DOT__u_counter__DOT__cnt_q))))))),4);
        bufp->chgCData(oldp+3,(vlSelfRef.tb_sequential__DOT__u_counter__DOT__cnt_q),4);
        bufp->chgCData(oldp+4,(vlSelfRef.tb_sequential__DOT__u_sync_ff__DOT__sync_q),3);
    }
    bufp->chgBit(oldp+5,(vlSelfRef.tb_sequential__DOT__clk));
    bufp->chgBit(oldp+6,(vlSelfRef.tb_sequential__DOT__arst_n));
    bufp->chgBit(oldp+7,(vlSelfRef.tb_sequential__DOT__counter_enable));
    bufp->chgBit(oldp+8,(vlSelfRef.tb_sequential__DOT__sync_input));
    bufp->chgCData(oldp+9,(((6U & ((IData)(vlSelfRef.tb_sequential__DOT__u_sync_ff__DOT__sync_q) 
                                   << 1U)) | (IData)(vlSelfRef.tb_sequential__DOT__sync_input))),3);
}

void Vtb_sequential___024root__trace_cleanup(void* voidSelf, VerilatedVcd* /*unused*/) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sequential___024root__trace_cleanup\n"); );
    // Body
    Vtb_sequential___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_sequential___024root*>(voidSelf);
    Vtb_sequential__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    vlSymsp->__Vm_activity = false;
    vlSymsp->TOP.__Vm_traceActivity[0U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[1U] = 0U;
}
