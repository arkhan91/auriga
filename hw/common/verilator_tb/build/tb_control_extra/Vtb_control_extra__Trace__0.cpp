// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Tracing implementation internals

#include "verilated_vcd_c.h"
#include "Vtb_control_extra__Syms.h"


void Vtb_control_extra___024root__trace_chg_0_sub_0(Vtb_control_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp);

void Vtb_control_extra___024root__trace_chg_0(void* voidSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root__trace_chg_0\n"); );
    // Body
    Vtb_control_extra___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_control_extra___024root*>(voidSelf);
    Vtb_control_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    if (VL_UNLIKELY(!vlSymsp->__Vm_activity)) return;
    Vtb_control_extra___024root__trace_chg_0_sub_0((&vlSymsp->TOP), bufp);
}

extern const VlUnpacked<CData/*3:0*/, 512> Vtb_control_extra__ConstPool__TABLE_1;

void Vtb_control_extra___024root__trace_chg_0_sub_0(Vtb_control_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root__trace_chg_0_sub_0\n"); );
    Vtb_control_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode + 0);
    if (VL_UNLIKELY((((vlSelfRef.__Vm_traceActivity[1U] 
                       | vlSelfRef.__Vm_traceActivity[2U]) 
                      | vlSelfRef.__Vm_traceActivity[3U])))) {
        bufp->chgBit(oldp+0,(vlSelfRef.tb_control_extra__DOT__sel_i));
        bufp->chgBit(oldp+1,(vlSelfRef.tb_control_extra__DOT__rst_n));
        bufp->chgBit(oldp+2,(vlSelfRef.tb_control_extra__DOT__counter_rst_n));
        bufp->chgBit(oldp+3,(vlSelfRef.tb_control_extra__DOT__enable));
        bufp->chgBit(oldp+4,(vlSelfRef.tb_control_extra__DOT__load));
        bufp->chgCData(oldp+5,(vlSelfRef.tb_control_extra__DOT__load_value),3);
        bufp->chgBit(oldp+6,(vlSelfRef.tb_control_extra__DOT__src_pulse));
        bufp->chgBit(oldp+7,(vlSelfRef.tb_control_extra__DOT__sel_i));
        bufp->chgCData(oldp+8,((3U & ((IData)(1U) << (IData)(vlSelfRef.tb_control_extra__DOT__sel_i)))),2);
    }
    if (VL_UNLIKELY((vlSelfRef.__Vm_traceActivity[4U]))) {
        bufp->chgCData(oldp+9,((7U & (IData)(vlSelfRef.tb_control_extra__DOT__u_counter_val__DOT__cnt_q))),3);
        bufp->chgBit(oldp+10,((4U == (IData)(vlSelfRef.tb_control_extra__DOT__u_counter_val__DOT__cnt_q))));
        bufp->chgCData(oldp+11,(vlSelfRef.tb_control_extra__DOT__u_counter_val__DOT__cnt_q),4);
    }
    if (VL_UNLIKELY((vlSelfRef.__Vm_traceActivity[5U]))) {
        bufp->chgBit(oldp+12,(((IData)(vlSelfRef.tb_control_extra__DOT__u_pulse_sync__DOT__u_edge_detector__DOT__data_stream_q) 
                               ^ ((IData)(vlSelfRef.tb_control_extra__DOT__u_pulse_sync__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                  >> 1U))));
        bufp->chgBit(oldp+13,(vlSelfRef.tb_control_extra__DOT__u_pulse_sync__DOT__wpulse_q));
        bufp->chgBit(oldp+14,((1U & ((IData)(vlSelfRef.tb_control_extra__DOT__u_pulse_sync__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                     >> 1U))));
        bufp->chgBit(oldp+15,(((~ ((IData)(vlSelfRef.tb_control_extra__DOT__u_pulse_sync__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                   >> 1U)) & (IData)(vlSelfRef.tb_control_extra__DOT__u_pulse_sync__DOT__u_edge_detector__DOT__data_stream_q))));
        bufp->chgBit(oldp+16,(((~ (IData)(vlSelfRef.tb_control_extra__DOT__u_pulse_sync__DOT__u_edge_detector__DOT__data_stream_q)) 
                               & ((IData)(vlSelfRef.tb_control_extra__DOT__u_pulse_sync__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                  >> 1U))));
        bufp->chgBit(oldp+17,(vlSelfRef.tb_control_extra__DOT__u_pulse_sync__DOT__u_edge_detector__DOT__data_stream_q));
        bufp->chgCData(oldp+18,(vlSelfRef.tb_control_extra__DOT__u_pulse_sync__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q),2);
        bufp->chgCData(oldp+19,(((2U & ((IData)(vlSelfRef.tb_control_extra__DOT__u_pulse_sync__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                        << 1U)) | (IData)(vlSelfRef.tb_control_extra__DOT__u_pulse_sync__DOT__wpulse_q))),2);
    }
    bufp->chgBit(oldp+20,(vlSelfRef.tb_control_extra__DOT__clk_a));
    bufp->chgBit(oldp+21,(vlSelfRef.tb_control_extra__DOT__clk_b));
    bufp->chgBit(oldp+22,(vlSelfRef.tb_control_extra__DOT__clk));
    bufp->chgBit(oldp+23,((0U != ((IData)(vlSelfRef.tb_control_extra__DOT__selected_clock) 
                                  & (IData)(vlSelfRef.tb_control_extra__DOT__u_clock_mux__DOT__active_sel)))));
    bufp->chgBit(oldp+24,((((IData)(vlSelfRef.tb_control_extra__DOT__clk_a) 
                            & (IData)(vlSelfRef.tb_control_extra__DOT__u_clk_switch__DOT__en_a_q)) 
                           | ((IData)(vlSelfRef.tb_control_extra__DOT__clk_b) 
                              & (IData)(vlSelfRef.tb_control_extra__DOT__u_clk_switch__DOT__en_b_q)))));
    bufp->chgCData(oldp+25,(vlSelfRef.tb_control_extra__DOT__selected_clock),2);
    bufp->chgCData(oldp+26,(((2U & (IData)(vlSelfRef.tb_control_extra__DOT__u_reset_sync__DOT__gen_reset_sync__BRA__1__KET____DOT__sync_chain_q)) 
                             | (1U & ((IData)(vlSelfRef.tb_control_extra__DOT__u_reset_sync__DOT__gen_reset_sync__BRA__0__KET____DOT__sync_chain_q) 
                                      >> 1U)))),2);
    bufp->chgBit(oldp+27,(vlSelfRef.tb_control_extra__DOT__saw_switched_clock));
    bufp->chgCData(oldp+28,(vlSelfRef.tb_control_extra__DOT__u_reset_sync__DOT__clk_i),2);
    bufp->chgBit(oldp+29,(vlSelfRef.tb_control_extra__DOT__u_clk_switch__DOT__en_a_q));
    bufp->chgBit(oldp+30,(vlSelfRef.tb_control_extra__DOT__u_clk_switch__DOT__en_b_q));
    bufp->chgCData(oldp+31,(vlSelfRef.tb_control_extra__DOT__u_clock_mux__DOT__active_sel),2);
    bufp->chgCData(oldp+32,(((IData)(vlSelfRef.tb_control_extra__DOT__selected_clock) 
                             & (IData)(vlSelfRef.tb_control_extra__DOT__u_clock_mux__DOT__active_sel))),2);
    bufp->chgCData(oldp+33,(Vtb_control_extra__ConstPool__TABLE_1
                            [(0x00000010U | (((IData)(vlSelfRef.tb_control_extra__DOT__u_counter_val__DOT__cnt_q) 
                                              << 5U) 
                                             | (((IData)(vlSelfRef.tb_control_extra__DOT__load_value) 
                                                 << 1U) 
                                                | (IData)(vlSelfRef.tb_control_extra__DOT__load))))]),4);
    bufp->chgCData(oldp+34,(vlSelfRef.tb_control_extra__DOT__u_reset_sync__DOT__gen_reset_sync__BRA__0__KET____DOT__sync_chain_q),2);
    bufp->chgCData(oldp+35,(vlSelfRef.tb_control_extra__DOT__u_reset_sync__DOT__gen_reset_sync__BRA__1__KET____DOT__sync_chain_q),2);
}

void Vtb_control_extra___024root__trace_cleanup(void* voidSelf, VerilatedVcd* /*unused*/) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root__trace_cleanup\n"); );
    // Body
    Vtb_control_extra___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_control_extra___024root*>(voidSelf);
    Vtb_control_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    vlSymsp->__Vm_activity = false;
    vlSymsp->TOP.__Vm_traceActivity[0U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[1U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[2U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[3U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[4U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[5U] = 0U;
}
