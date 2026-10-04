// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Tracing implementation internals

#include "verilated_vcd_c.h"
#include "Vtb_datapath__Syms.h"


void Vtb_datapath___024root__trace_chg_0_sub_0(Vtb_datapath___024root* vlSelf, VerilatedVcd::Buffer* bufp);

void Vtb_datapath___024root__trace_chg_0(void* voidSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root__trace_chg_0\n"); );
    // Body
    Vtb_datapath___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_datapath___024root*>(voidSelf);
    Vtb_datapath__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    if (VL_UNLIKELY(!vlSymsp->__Vm_activity)) return;
    Vtb_datapath___024root__trace_chg_0_sub_0((&vlSymsp->TOP), bufp);
}

void Vtb_datapath___024root__trace_chg_0_sub_0(Vtb_datapath___024root* vlSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root__trace_chg_0_sub_0\n"); );
    Vtb_datapath__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode + 0);
    bufp->chgCData(oldp+0,(vlSelfRef.tb_datapath__DOT__bin_data),8);
    bufp->chgCData(oldp+1,(vlSelfRef.tb_datapath__DOT__u_bin_to_gray__DOT__gray_data_o),8);
    bufp->chgCData(oldp+2,((((((2U & ((IData)(vlSelfRef.tb_datapath__DOT__u_bin_to_gray__DOT__gray_data_o) 
                                      >> 6U)) | (1U 
                                                 & VL_REDXOR_32(
                                                                (3U 
                                                                 & ((IData)(vlSelfRef.tb_datapath__DOT__u_bin_to_gray__DOT__gray_data_o) 
                                                                    >> 6U))))) 
                              << 6U) | (((2U & (VL_REDXOR_32(
                                                             (7U 
                                                              & ((IData)(vlSelfRef.tb_datapath__DOT__u_bin_to_gray__DOT__gray_data_o) 
                                                                 >> 5U))) 
                                                << 1U)) 
                                         | (1U & VL_REDXOR_32(
                                                              (0x0000000fU 
                                                               & ((IData)(vlSelfRef.tb_datapath__DOT__u_bin_to_gray__DOT__gray_data_o) 
                                                                  >> 4U))))) 
                                        << 4U)) | (
                                                   (((2U 
                                                      & (VL_REDXOR_32(
                                                                      (0x0000001fU 
                                                                       & ((IData)(vlSelfRef.tb_datapath__DOT__u_bin_to_gray__DOT__gray_data_o) 
                                                                          >> 3U))) 
                                                         << 1U)) 
                                                     | (1U 
                                                        & VL_REDXOR_32(
                                                                       (0x0000003fU 
                                                                        & ((IData)(vlSelfRef.tb_datapath__DOT__u_bin_to_gray__DOT__gray_data_o) 
                                                                           >> 2U))))) 
                                                    << 2U) 
                                                   | ((2U 
                                                       & (VL_REDXOR_32(
                                                                       (0x0000007fU 
                                                                        & ((IData)(vlSelfRef.tb_datapath__DOT__u_bin_to_gray__DOT__gray_data_o) 
                                                                           >> 1U))) 
                                                          << 1U)) 
                                                      | (1U 
                                                         & VL_REDXOR_8(vlSelfRef.tb_datapath__DOT__u_bin_to_gray__DOT__gray_data_o)))))),8);
    bufp->chgIData(oldp+3,(vlSelfRef.tb_datapath__DOT__mux_data),32);
    bufp->chgCData(oldp+4,(vlSelfRef.tb_datapath__DOT__select),2);
    bufp->chgCData(oldp+5,((0x000000ffU & (vlSelfRef.tb_datapath__DOT__mux_data 
                                           >> ((IData)(vlSelfRef.tb_datapath__DOT__select) 
                                               << 3U)))),8);
    bufp->chgIData(oldp+6,(vlSelfRef.tb_datapath__DOT____Vcellout__u_demux__data_o),32);
    bufp->chgCData(oldp+7,(vlSelfRef.tb_datapath__DOT__demux_valid),4);
}

void Vtb_datapath___024root__trace_cleanup(void* voidSelf, VerilatedVcd* /*unused*/) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root__trace_cleanup\n"); );
    // Locals
    VlUnpacked<CData/*0:0*/, 1> __Vm_traceActivity;
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        __Vm_traceActivity[__Vi0] = 0;
    }
    // Body
    Vtb_datapath___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_datapath___024root*>(voidSelf);
    Vtb_datapath__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    vlSymsp->__Vm_activity = false;
    __Vm_traceActivity[0U] = 0U;
}
