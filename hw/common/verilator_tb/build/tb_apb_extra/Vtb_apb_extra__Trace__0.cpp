// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Tracing implementation internals

#include "verilated_vcd_c.h"
#include "Vtb_apb_extra__Syms.h"


void Vtb_apb_extra___024root__trace_chg_0_sub_0(Vtb_apb_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp);

void Vtb_apb_extra___024root__trace_chg_0(void* voidSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root__trace_chg_0\n"); );
    // Body
    Vtb_apb_extra___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_apb_extra___024root*>(voidSelf);
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    if (VL_UNLIKELY(!vlSymsp->__Vm_activity)) return;
    Vtb_apb_extra___024root__trace_chg_0_sub_0((&vlSymsp->TOP), bufp);
}

void Vtb_apb_extra___024root__trace_chg_0_sub_0(Vtb_apb_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root__trace_chg_0_sub_0\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlWide<4>/*127:0*/ __Vtemp_1;
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode + 0);
    if (VL_UNLIKELY(((vlSelfRef.__Vm_traceActivity[1U] 
                      | vlSelfRef.__Vm_traceActivity[2U])))) {
        bufp->chgCData(oldp+0,(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__arbiter_grant),2);
        bufp->chgCData(oldp+1,(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__master_grant_valid),4);
        bufp->chgBit(oldp+2,(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__master_grant_valid));
        bufp->chgBit(oldp+3,(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master));
        bufp->chgBit(oldp+4,(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__rr_ptr_d));
        bufp->chgCData(oldp+5,(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__gen_round_robin__DOT__rotated_req),2);
        bufp->chgCData(oldp+6,(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__gen_round_robin__DOT__rotated_grant),2);
    }
    bufp->chgBit(oldp+7,(vlSelfRef.tb_apb_extra__DOT__clk));
    bufp->chgBit(oldp+8,(vlSelfRef.tb_apb_extra__DOT__reset_n));
    bufp->chgIData(oldp+9,(vlSelfRef.tb_apb_extra__DOT__master_addr),24);
    bufp->chgQData(oldp+10,(vlSelfRef.tb_apb_extra__DOT__master_wdata),64);
    bufp->chgCData(oldp+12,(vlSelfRef.tb_apb_extra__DOT__master_write),2);
    bufp->chgCData(oldp+13,(vlSelfRef.tb_apb_extra__DOT__master_valid),2);
    bufp->chgQData(oldp+14,((0x0000ffffffffffffULL 
                             & (((QData)((IData)(((0x17U 
                                                   >= 
                                                   (0x0000001fU 
                                                    & ((IData)(0x0000000cU) 
                                                       * (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master))))
                                                   ? 
                                                  (0x00000fffU 
                                                   & (vlSelfRef.tb_apb_extra__DOT__master_addr 
                                                      >> 
                                                      (0x0000001fU 
                                                       & ((IData)(0x0000000cU) 
                                                          * (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master)))))
                                                   : 0U))) 
                                 << 0x00000024U) | 
                                (((QData)((IData)((
                                                   (0x17U 
                                                    >= 
                                                    (0x0000001fU 
                                                     & ((IData)(0x0000000cU) 
                                                        * (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master))))
                                                    ? 
                                                   (0x00000fffU 
                                                    & (vlSelfRef.tb_apb_extra__DOT__master_addr 
                                                       >> 
                                                       (0x0000001fU 
                                                        & ((IData)(0x0000000cU) 
                                                           * (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master)))))
                                                    : 0U))) 
                                  << 0x00000018U) | 
                                 (((QData)((IData)(
                                                   ((0x17U 
                                                     >= 
                                                     (0x0000001fU 
                                                      & ((IData)(0x0000000cU) 
                                                         * (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master))))
                                                     ? 
                                                    (0x00000fffU 
                                                     & (vlSelfRef.tb_apb_extra__DOT__master_addr 
                                                        >> 
                                                        (0x0000001fU 
                                                         & ((IData)(0x0000000cU) 
                                                            * (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master)))))
                                                     : 0U))) 
                                   << 0x0000000cU) 
                                  | (QData)((IData)(
                                                    ((0x17U 
                                                      >= 
                                                      (0x0000001fU 
                                                       & ((IData)(0x0000000cU) 
                                                          * (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master))))
                                                      ? 
                                                     (0x00000fffU 
                                                      & (vlSelfRef.tb_apb_extra__DOT__master_addr 
                                                         >> 
                                                         (0x0000001fU 
                                                          & ((IData)(0x0000000cU) 
                                                             * (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master)))))
                                                      : 0U)))))))),48);
    __Vtemp_1[0U] = (IData)((vlSelfRef.tb_apb_extra__DOT__master_wdata 
                             >> ((IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master) 
                                 << 5U)));
    __Vtemp_1[1U] = (IData)((vlSelfRef.tb_apb_extra__DOT__master_wdata 
                             >> ((IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master) 
                                 << 5U)));
    __Vtemp_1[2U] = (IData)((vlSelfRef.tb_apb_extra__DOT__master_wdata 
                             >> ((IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master) 
                                 << 5U)));
    __Vtemp_1[3U] = (IData)((vlSelfRef.tb_apb_extra__DOT__master_wdata 
                             >> ((IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master) 
                                 << 5U)));
    bufp->chgWData(oldp+16,(__Vtemp_1),128);
    bufp->chgCData(oldp+20,((0x0000000fU & (- (IData)(
                                                      (1U 
                                                       & ((IData)(vlSelfRef.tb_apb_extra__DOT__master_write) 
                                                          >> (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master))))))),4);
    bufp->chgSData(oldp+21,(((0x17U >= (0x0000001fU 
                                        & ((IData)(0x0000000cU) 
                                           * (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master))))
                              ? (0x00000fffU & (vlSelfRef.tb_apb_extra__DOT__master_addr 
                                                >> 
                                                (0x0000001fU 
                                                 & ((IData)(0x0000000cU) 
                                                    * (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master)))))
                              : 0U)),12);
    bufp->chgBit(oldp+22,(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__rr_ptr_q));
}

void Vtb_apb_extra___024root__trace_cleanup(void* voidSelf, VerilatedVcd* /*unused*/) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root__trace_cleanup\n"); );
    // Body
    Vtb_apb_extra___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_apb_extra___024root*>(voidSelf);
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    vlSymsp->__Vm_activity = false;
    vlSymsp->TOP.__Vm_traceActivity[0U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[1U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[2U] = 0U;
}
