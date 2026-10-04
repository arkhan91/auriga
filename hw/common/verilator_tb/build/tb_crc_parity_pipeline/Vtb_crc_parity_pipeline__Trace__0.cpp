// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Tracing implementation internals

#include "verilated_vcd_c.h"
#include "Vtb_crc_parity_pipeline__Syms.h"


void Vtb_crc_parity_pipeline___024root__trace_chg_0_sub_0(Vtb_crc_parity_pipeline___024root* vlSelf, VerilatedVcd::Buffer* bufp);

void Vtb_crc_parity_pipeline___024root__trace_chg_0(void* voidSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root__trace_chg_0\n"); );
    // Body
    Vtb_crc_parity_pipeline___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_crc_parity_pipeline___024root*>(voidSelf);
    Vtb_crc_parity_pipeline__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    if (VL_UNLIKELY(!vlSymsp->__Vm_activity)) return;
    Vtb_crc_parity_pipeline___024root__trace_chg_0_sub_0((&vlSymsp->TOP), bufp);
}

void Vtb_crc_parity_pipeline___024root__trace_chg_dtype____0(Vtb_crc_parity_pipeline___024root* vlSelf, VerilatedVcd::Buffer* bufp, uint32_t offset, const VlUnpacked<CData/*7:0*/, 2>& __VdtypeVar);
void Vtb_crc_parity_pipeline___024root__trace_chg_dtype____1(Vtb_crc_parity_pipeline___024root* vlSelf, VerilatedVcd::Buffer* bufp, uint32_t offset, const VlUnpacked<CData/*7:0*/, 9>& __VdtypeVar);

void Vtb_crc_parity_pipeline___024root__trace_chg_0_sub_0(Vtb_crc_parity_pipeline___024root* vlSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root__trace_chg_0_sub_0\n"); );
    Vtb_crc_parity_pipeline__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode + 0);
    if (VL_UNLIKELY((((vlSelfRef.__Vm_traceActivity[1U] 
                       | vlSelfRef.__Vm_traceActivity[2U]) 
                      | vlSelfRef.__Vm_traceActivity[3U])))) {
        bufp->chgCData(oldp+0,(vlSelfRef.tb_crc_parity_pipeline__DOT__crc_data),8);
        bufp->chgCData(oldp+1,(vlSelfRef.tb_crc_parity_pipeline__DOT__crc_state),8);
        bufp->chgBit(oldp+2,(vlSelfRef.tb_crc_parity_pipeline__DOT__even_parity_in));
        bufp->chgBit(oldp+3,(vlSelfRef.tb_crc_parity_pipeline__DOT__odd_parity_in));
        bufp->chgBit(oldp+4,((1U & (~ (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__odd_parity_in)))));
        bufp->chgBit(oldp+5,(vlSelfRef.tb_crc_parity_pipeline__DOT__arst_n));
        bufp->chgBit(oldp+6,(vlSelfRef.tb_crc_parity_pipeline__DOT__valid_in));
        bufp->chgCData(oldp+7,(vlSelfRef.tb_crc_parity_pipeline__DOT__pipeline_data_in),8);
        bufp->chgBit(oldp+8,(vlSelfRef.tb_crc_parity_pipeline__DOT__ready_out));
    }
    if (VL_UNLIKELY((vlSelfRef.__Vm_traceActivity[4U]))) {
        bufp->chgBit(oldp+9,((1U & ((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_pipeline__DOT__valid_q) 
                                    >> 1U))));
        bufp->chgCData(oldp+10,(vlSelfRef.tb_crc_parity_pipeline__DOT__u_pipeline__DOT__data_q[1U]),8);
        bufp->chgCData(oldp+11,(vlSelfRef.tb_crc_parity_pipeline__DOT__u_pipeline__DOT__valid_q),2);
        Vtb_crc_parity_pipeline___024root__trace_chg_dtype____0(vlSelf, bufp, 12, vlSelfRef.tb_crc_parity_pipeline__DOT__u_pipeline__DOT__data_q);
    }
    bufp->chgCData(oldp+14,(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next),8);
    bufp->chgBit(oldp+15,(vlSelfRef.tb_crc_parity_pipeline__DOT__clk));
    bufp->chgBit(oldp+16,((1U & ((~ (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_pipeline__DOT__valid_q)) 
                                 | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_30)))));
    Vtb_crc_parity_pipeline___024root__trace_chg_dtype____1(vlSelf, bufp, 17, vlSelfRef.tb_crc_parity_pipeline__DOT__message);
    bufp->chgBit(oldp+26,(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__feedback));
    bufp->chgCData(oldp+27,(vlSelfRef.tb_crc_parity_pipeline__DOT__u_pipeline__DOT__stage_ready),3);
}

void Vtb_crc_parity_pipeline___024root__trace_chg_dtype____0(Vtb_crc_parity_pipeline___024root* vlSelf, VerilatedVcd::Buffer* bufp, uint32_t offset, const VlUnpacked<CData/*7:0*/, 2>& __VdtypeVar) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root__trace_chg_dtype____0\n"); );
    Vtb_crc_parity_pipeline__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode +  offset);
    bufp->chgCData(oldp+0,(__VdtypeVar[1]),8);
    bufp->chgCData(oldp+1,(__VdtypeVar[0]),8);
}

void Vtb_crc_parity_pipeline___024root__trace_chg_dtype____1(Vtb_crc_parity_pipeline___024root* vlSelf, VerilatedVcd::Buffer* bufp, uint32_t offset, const VlUnpacked<CData/*7:0*/, 9>& __VdtypeVar) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root__trace_chg_dtype____1\n"); );
    Vtb_crc_parity_pipeline__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode +  offset);
    bufp->chgCData(oldp+0,(__VdtypeVar[0]),8);
    bufp->chgCData(oldp+1,(__VdtypeVar[1]),8);
    bufp->chgCData(oldp+2,(__VdtypeVar[2]),8);
    bufp->chgCData(oldp+3,(__VdtypeVar[3]),8);
    bufp->chgCData(oldp+4,(__VdtypeVar[4]),8);
    bufp->chgCData(oldp+5,(__VdtypeVar[5]),8);
    bufp->chgCData(oldp+6,(__VdtypeVar[6]),8);
    bufp->chgCData(oldp+7,(__VdtypeVar[7]),8);
    bufp->chgCData(oldp+8,(__VdtypeVar[8]),8);
}

void Vtb_crc_parity_pipeline___024root__trace_cleanup(void* voidSelf, VerilatedVcd* /*unused*/) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root__trace_cleanup\n"); );
    // Body
    Vtb_crc_parity_pipeline___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_crc_parity_pipeline___024root*>(voidSelf);
    Vtb_crc_parity_pipeline__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    vlSymsp->__Vm_activity = false;
    vlSymsp->TOP.__Vm_traceActivity[0U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[1U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[2U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[3U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[4U] = 0U;
}
