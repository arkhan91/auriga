// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Tracing implementation internals

#include "verilated_vcd_c.h"
#include "Vtb_async_ff__Syms.h"


void Vtb_async_ff___024root__trace_chg_0_sub_0(Vtb_async_ff___024root* vlSelf, VerilatedVcd::Buffer* bufp);

void Vtb_async_ff___024root__trace_chg_0(void* voidSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_async_ff___024root__trace_chg_0\n"); );
    // Body
    Vtb_async_ff___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_async_ff___024root*>(voidSelf);
    Vtb_async_ff__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    if (VL_UNLIKELY(!vlSymsp->__Vm_activity)) return;
    Vtb_async_ff___024root__trace_chg_0_sub_0((&vlSymsp->TOP), bufp);
}

void Vtb_async_ff___024root__trace_chg_0_sub_0(Vtb_async_ff___024root* vlSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_async_ff___024root__trace_chg_0_sub_0\n"); );
    Vtb_async_ff__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode + 0);
    bufp->chgBit(oldp+0,(vlSelfRef.tb_async_ff__DOT__wclk));
    bufp->chgBit(oldp+1,(vlSelfRef.tb_async_ff__DOT__rclk));
    bufp->chgBit(oldp+2,(vlSelfRef.tb_async_ff__DOT__warst_n));
    bufp->chgBit(oldp+3,(vlSelfRef.tb_async_ff__DOT__rarst_n));
    bufp->chgCData(oldp+4,(vlSelfRef.tb_async_ff__DOT__stream_in),8);
    bufp->chgCData(oldp+5,((0x000000ffU & ((IData)(vlSelfRef.tb_async_ff__DOT__u_async_ff__DOT__sync_q) 
                                           >> 8U))),8);
    bufp->chgCData(oldp+6,(vlSelfRef.tb_async_ff__DOT__u_async_ff__DOT__sync_w),8);
    bufp->chgSData(oldp+7,(vlSelfRef.tb_async_ff__DOT__u_async_ff__DOT__sync_q),16);
}

void Vtb_async_ff___024root__trace_cleanup(void* voidSelf, VerilatedVcd* /*unused*/) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_async_ff___024root__trace_cleanup\n"); );
    // Locals
    VlUnpacked<CData/*0:0*/, 1> __Vm_traceActivity;
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        __Vm_traceActivity[__Vi0] = 0;
    }
    // Body
    Vtb_async_ff___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_async_ff___024root*>(voidSelf);
    Vtb_async_ff__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    vlSymsp->__Vm_activity = false;
    __Vm_traceActivity[0U] = 0U;
}
