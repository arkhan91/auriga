// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Tracing implementation internals

#include "verilated_vcd_c.h"
#include "Vtb_sync_modules__Syms.h"


void Vtb_sync_modules___024root__trace_chg_0_sub_0(Vtb_sync_modules___024root* vlSelf, VerilatedVcd::Buffer* bufp);

void Vtb_sync_modules___024root__trace_chg_0(void* voidSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root__trace_chg_0\n"); );
    // Body
    Vtb_sync_modules___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_sync_modules___024root*>(voidSelf);
    Vtb_sync_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    if (VL_UNLIKELY(!vlSymsp->__Vm_activity)) return;
    Vtb_sync_modules___024root__trace_chg_0_sub_0((&vlSymsp->TOP), bufp);
}

void Vtb_sync_modules___024root__trace_chg_0_sub_0(Vtb_sync_modules___024root* vlSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root__trace_chg_0_sub_0\n"); );
    Vtb_sync_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode + 0);
    if (VL_UNLIKELY((((vlSelfRef.__Vm_traceActivity[1U] 
                       | vlSelfRef.__Vm_traceActivity[2U]) 
                      | vlSelfRef.__Vm_traceActivity[3U])))) {
        bufp->chgBit(oldp+0,(vlSelfRef.tb_sync_modules__DOT__warst_n));
        bufp->chgBit(oldp+1,(vlSelfRef.tb_sync_modules__DOT__rarst_n));
        bufp->chgBit(oldp+2,(vlSelfRef.tb_sync_modules__DOT__sync_arst_n));
        bufp->chgBit(oldp+3,(vlSelfRef.tb_sync_modules__DOT__edge_arst_n));
        bufp->chgCData(oldp+4,(vlSelfRef.tb_sync_modules__DOT__async_data_in),8);
        bufp->chgBit(oldp+5,(vlSelfRef.tb_sync_modules__DOT__sync_data_in));
        bufp->chgBit(oldp+6,(vlSelfRef.tb_sync_modules__DOT__edge_data_in));
    }
    if (VL_UNLIKELY((vlSelfRef.__Vm_traceActivity[4U]))) {
        bufp->chgBit(oldp+7,((1U & ((IData)(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                    >> 1U))));
        bufp->chgBit(oldp+8,(((IData)(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__data_stream_q) 
                              ^ ((IData)(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                 >> 1U))));
        bufp->chgBit(oldp+9,(((~ (IData)(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__data_stream_q)) 
                              & ((IData)(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                 >> 1U))));
        bufp->chgBit(oldp+10,(((~ ((IData)(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                   >> 1U)) & (IData)(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__data_stream_q))));
        bufp->chgBit(oldp+11,(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__data_stream_q));
        bufp->chgCData(oldp+12,(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q),2);
    }
    bufp->chgBit(oldp+13,(vlSelfRef.tb_sync_modules__DOT__wclk));
    bufp->chgBit(oldp+14,(vlSelfRef.tb_sync_modules__DOT__rclk));
    bufp->chgBit(oldp+15,(vlSelfRef.tb_sync_modules__DOT__sync_clk));
    bufp->chgBit(oldp+16,(vlSelfRef.tb_sync_modules__DOT__edge_clk));
    bufp->chgCData(oldp+17,((0x000000ffU & ((IData)(vlSelfRef.tb_sync_modules__DOT__u_async_ff__DOT__sync_q) 
                                            >> 8U))),8);
    bufp->chgBit(oldp+18,((1U & ((IData)(vlSelfRef.tb_sync_modules__DOT__u_sync_ff__DOT__sync_q) 
                                 >> 1U))));
    bufp->chgCData(oldp+19,(vlSelfRef.tb_sync_modules__DOT__u_async_ff__DOT__sync_w),8);
    bufp->chgSData(oldp+20,(vlSelfRef.tb_sync_modules__DOT__u_async_ff__DOT__sync_q),16);
    bufp->chgCData(oldp+21,(((2U & ((IData)(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                    << 1U)) | (IData)(vlSelfRef.tb_sync_modules__DOT__edge_data_in))),2);
    bufp->chgCData(oldp+22,(vlSelfRef.tb_sync_modules__DOT__u_sync_ff__DOT__sync_q),2);
    bufp->chgCData(oldp+23,(((2U & ((IData)(vlSelfRef.tb_sync_modules__DOT__u_sync_ff__DOT__sync_q) 
                                    << 1U)) | (IData)(vlSelfRef.tb_sync_modules__DOT__sync_data_in))),2);
}

void Vtb_sync_modules___024root__trace_cleanup(void* voidSelf, VerilatedVcd* /*unused*/) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root__trace_cleanup\n"); );
    // Body
    Vtb_sync_modules___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_sync_modules___024root*>(voidSelf);
    Vtb_sync_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    vlSymsp->__Vm_activity = false;
    vlSymsp->TOP.__Vm_traceActivity[0U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[1U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[2U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[3U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[4U] = 0U;
}
