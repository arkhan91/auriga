// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Tracing implementation internals

#include "verilated_vcd_c.h"
#include "Vtb_cdc_extra__Syms.h"


void Vtb_cdc_extra___024root__trace_chg_0_sub_0(Vtb_cdc_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp);

void Vtb_cdc_extra___024root__trace_chg_0(void* voidSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root__trace_chg_0\n"); );
    // Body
    Vtb_cdc_extra___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_cdc_extra___024root*>(voidSelf);
    Vtb_cdc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    if (VL_UNLIKELY(!vlSymsp->__Vm_activity)) return;
    Vtb_cdc_extra___024root__trace_chg_0_sub_0((&vlSymsp->TOP), bufp);
}

void Vtb_cdc_extra___024root__trace_chg_0_sub_0(Vtb_cdc_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root__trace_chg_0_sub_0\n"); );
    Vtb_cdc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode + 0);
    if (VL_UNLIKELY((vlSelfRef.__Vm_traceActivity[1U]))) {
        bufp->chgBit(oldp+0,((1U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__feed_back_q) 
                                    >> 1U))));
        bufp->chgBit(oldp+1,(((~ ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                  >> 1U)) & (IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__u_edge_detector__DOT__data_stream_q))));
        bufp->chgBit(oldp+2,((1U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                    >> 1U))));
        bufp->chgBit(oldp+3,(((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__u_edge_detector__DOT__data_stream_q) 
                              ^ ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                 >> 1U))));
        bufp->chgBit(oldp+4,(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__u_edge_detector__DOT__data_stream_q));
        bufp->chgCData(oldp+5,(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q),2);
        bufp->chgBit(oldp+6,(((~ ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                  >> 1U)) & (IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__u_edge_detector__DOT__data_stream_q))));
        bufp->chgBit(oldp+7,((1U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                    >> 1U))));
        bufp->chgCData(oldp+8,(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__feed_back_q),2);
        bufp->chgBit(oldp+9,(((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__u_edge_detector__DOT__data_stream_q) 
                              ^ ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                 >> 1U))));
        bufp->chgBit(oldp+10,(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__u_edge_detector__DOT__data_stream_q));
        bufp->chgCData(oldp+11,(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q),2);
        bufp->chgBit(oldp+12,(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__request_toggle_q));
        bufp->chgBit(oldp+13,((1U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__u_acknowledge_sync__DOT__sync_q) 
                                     >> 1U))));
        bufp->chgCData(oldp+14,(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__u_acknowledge_sync__DOT__sync_q),2);
    }
    if (VL_UNLIKELY(((vlSelfRef.__Vm_traceActivity[2U] 
                      | vlSelfRef.__Vm_traceActivity[3U])))) {
        bufp->chgCData(oldp+15,((0x000000ffU & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_data_q) 
                                                >> 8U))),8);
        bufp->chgBit(oldp+16,((1U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_en_q) 
                                     >> 1U))));
        bufp->chgCData(oldp+17,((0x000000ffU & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_data_q) 
                                                >> 8U))),8);
        bufp->chgBit(oldp+18,((1U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_en_q) 
                                     >> 8U))));
        bufp->chgSData(oldp+19,(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_data_q),16);
        bufp->chgCData(oldp+20,(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_en_q),2);
        bufp->chgSData(oldp+21,(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_data_q),16);
        bufp->chgSData(oldp+22,(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_en_q),16);
    }
    if (VL_UNLIKELY((vlSelfRef.__Vm_traceActivity[3U]))) {
        bufp->chgBit(oldp+23,(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__pulse_q));
        bufp->chgBit(oldp+24,((1U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__u_request_sync__DOT__sync_q) 
                                     >> 1U))));
        bufp->chgBit(oldp+25,(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__request_seen_q));
        bufp->chgCData(oldp+26,(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__u_request_sync__DOT__sync_q),2);
    }
    bufp->chgBit(oldp+27,(vlSelfRef.tb_cdc_extra__DOT__wclk));
    bufp->chgBit(oldp+28,(vlSelfRef.tb_cdc_extra__DOT__rclk));
    bufp->chgBit(oldp+29,(vlSelfRef.tb_cdc_extra__DOT__warst_n));
    bufp->chgBit(oldp+30,(vlSelfRef.tb_cdc_extra__DOT__rarst_n));
    bufp->chgCData(oldp+31,(vlSelfRef.tb_cdc_extra__DOT__stream_in),8);
    bufp->chgBit(oldp+32,(vlSelfRef.tb_cdc_extra__DOT__enable_in));
    bufp->chgCData(oldp+33,(vlSelfRef.tb_cdc_extra__DOT__bus_in),8);
    bufp->chgBit(oldp+34,(vlSelfRef.tb_cdc_extra__DOT__write_pulse));
    bufp->chgBit(oldp+35,(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__wack_o));
    bufp->chgCData(oldp+36,(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__read_data_q),8);
    bufp->chgBit(oldp+37,(vlSelfRef.tb_cdc_extra__DOT__saw_read_pulse));
    bufp->chgSData(oldp+38,(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_data_d),16);
    bufp->chgCData(oldp+39,(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_en_d),2);
    bufp->chgBit(oldp+40,(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__rising_edge));
    bufp->chgCData(oldp+41,(((2U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                    << 1U)) | (IData)(vlSelfRef.tb_cdc_extra__DOT__enable_in))),2);
    bufp->chgSData(oldp+42,(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_data_d),16);
    bufp->chgSData(oldp+43,(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_en_d),16);
    bufp->chgBit(oldp+44,(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__rising_edge));
    bufp->chgCData(oldp+45,(((2U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                    << 1U)) | (IData)(vlSelfRef.tb_cdc_extra__DOT__enable_in))),2);
    bufp->chgBit(oldp+46,(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__acknowledge_toggle_q));
    bufp->chgCData(oldp+47,(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__write_data_q),8);
    bufp->chgCData(oldp+48,(((2U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__u_acknowledge_sync__DOT__sync_q) 
                                    << 1U)) | (IData)(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__acknowledge_toggle_q))),2);
    bufp->chgCData(oldp+49,(((2U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__u_request_sync__DOT__sync_q) 
                                    << 1U)) | (IData)(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__request_toggle_q))),2);
}

void Vtb_cdc_extra___024root__trace_cleanup(void* voidSelf, VerilatedVcd* /*unused*/) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root__trace_cleanup\n"); );
    // Body
    Vtb_cdc_extra___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_cdc_extra___024root*>(voidSelf);
    Vtb_cdc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    vlSymsp->__Vm_activity = false;
    vlSymsp->TOP.__Vm_traceActivity[0U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[1U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[2U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[3U] = 0U;
}
