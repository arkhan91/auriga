// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Tracing implementation internals

#include "verilated_vcd_c.h"
#include "Vtb_soc_extra__Syms.h"


void Vtb_soc_extra___024root__trace_chg_0_sub_0(Vtb_soc_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp);

void Vtb_soc_extra___024root__trace_chg_0(void* voidSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_soc_extra___024root__trace_chg_0\n"); );
    // Body
    Vtb_soc_extra___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_soc_extra___024root*>(voidSelf);
    Vtb_soc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    if (VL_UNLIKELY(!vlSymsp->__Vm_activity)) return;
    Vtb_soc_extra___024root__trace_chg_0_sub_0((&vlSymsp->TOP), bufp);
}

extern const VlUnpacked<CData/*1:0*/, 16> Vtb_soc_extra__ConstPool__TABLE_1;

void Vtb_soc_extra___024root__trace_chg_0_sub_0(Vtb_soc_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_soc_extra___024root__trace_chg_0_sub_0\n"); );
    Vtb_soc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode + 0);
    if (VL_UNLIKELY(((vlSelfRef.__Vm_traceActivity[1U] 
                      | vlSelfRef.__Vm_traceActivity[2U])))) {
        bufp->chgIData(oldp+0,(vlSelfRef.tb_soc_extra__DOT__address),32);
        bufp->chgWData(oldp+1,(vlSelfRef.tb_soc_extra__DOT__base_addresses),128);
        bufp->chgWData(oldp+5,(vlSelfRef.tb_soc_extra__DOT__address_masks),128);
    }
    if (VL_UNLIKELY(((vlSelfRef.__Vm_traceActivity[3U] 
                      | vlSelfRef.__Vm_traceActivity[4U])))) {
        bufp->chgCData(oldp+9,(vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__cs_o),4);
        bufp->chgBit(oldp+10,((0U < (7U & VL_COUNTONES_I((IData)(vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__cs_match))))));
        bufp->chgBit(oldp+11,((1U < (7U & VL_COUNTONES_I((IData)(vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__cs_match))))));
        bufp->chgCData(oldp+12,(Vtb_soc_extra__ConstPool__TABLE_1
                                [vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__cs_o]),2);
        bufp->chgCData(oldp+13,(((((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_215) 
                                   << 3U) | ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_214) 
                                             << 2U)) 
                                 | (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_213) 
                                     << 1U) | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_212)))),4);
        bufp->chgBit(oldp+14,((0U < (7U & ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_212) 
                                           + ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_213) 
                                              + ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_215) 
                                                 + (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_214))))))));
        bufp->chgBit(oldp+15,((1U < (7U & ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_212) 
                                           + ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_213) 
                                              + ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_215) 
                                                 + (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_214))))))));
        bufp->chgCData(oldp+16,(Vtb_soc_extra__ConstPool__TABLE_1
                                [((((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_215) 
                                    << 3U) | ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_214) 
                                              << 2U)) 
                                  | (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_213) 
                                      << 1U) | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_212)))]),2);
        bufp->chgCData(oldp+17,((7U & ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_212) 
                                       + ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_213) 
                                          + ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_215) 
                                             + (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_214)))))),3);
        bufp->chgCData(oldp+18,(vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__cs_match),4);
        bufp->chgCData(oldp+19,((7U & VL_COUNTONES_I((IData)(vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__cs_match)))),3);
    }
    bufp->chgIData(oldp+20,(((8U & (IData)(vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__cs_o))
                              ? (vlSelfRef.tb_soc_extra__DOT__address 
                                 - (IData)(0x00030000U))
                              : ((4U & (IData)(vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__cs_o))
                                  ? (vlSelfRef.tb_soc_extra__DOT__address 
                                     - (IData)(0x00020000U))
                                  : ((2U & (IData)(vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__cs_o))
                                      ? (vlSelfRef.tb_soc_extra__DOT__address 
                                         - (IData)(0x00010000U))
                                      : (vlSelfRef.tb_soc_extra__DOT__address 
                                         & (- (IData)(
                                                      (1U 
                                                       & (IData)(vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__cs_o))))))))),32);
    bufp->chgIData(oldp+21,(((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_215)
                              ? (vlSelfRef.tb_soc_extra__DOT__address 
                                 - vlSelfRef.tb_soc_extra__DOT__base_addresses[3U])
                              : ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_214)
                                  ? (vlSelfRef.tb_soc_extra__DOT__address 
                                     - vlSelfRef.tb_soc_extra__DOT__base_addresses[2U])
                                  : ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_213)
                                      ? (vlSelfRef.tb_soc_extra__DOT__address 
                                         - vlSelfRef.tb_soc_extra__DOT__base_addresses[1U])
                                      : ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_212)
                                          ? (vlSelfRef.tb_soc_extra__DOT__address 
                                             - vlSelfRef.tb_soc_extra__DOT__base_addresses[0U])
                                          : vlSelfRef.tb_soc_extra__DOT__address))))),32);
}

void Vtb_soc_extra___024root__trace_cleanup(void* voidSelf, VerilatedVcd* /*unused*/) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_soc_extra___024root__trace_cleanup\n"); );
    // Body
    Vtb_soc_extra___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_soc_extra___024root*>(voidSelf);
    Vtb_soc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    vlSymsp->__Vm_activity = false;
    vlSymsp->TOP.__Vm_traceActivity[0U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[1U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[2U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[3U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[4U] = 0U;
}
