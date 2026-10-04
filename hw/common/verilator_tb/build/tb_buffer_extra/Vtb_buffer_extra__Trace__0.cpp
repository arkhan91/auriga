// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Tracing implementation internals

#include "verilated_vcd_c.h"
#include "Vtb_buffer_extra__Syms.h"


void Vtb_buffer_extra___024root__trace_chg_0_sub_0(Vtb_buffer_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp);

void Vtb_buffer_extra___024root__trace_chg_0(void* voidSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root__trace_chg_0\n"); );
    // Body
    Vtb_buffer_extra___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_buffer_extra___024root*>(voidSelf);
    Vtb_buffer_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    if (VL_UNLIKELY(!vlSymsp->__Vm_activity)) return;
    Vtb_buffer_extra___024root__trace_chg_0_sub_0((&vlSymsp->TOP), bufp);
}

extern const VlUnpacked<CData/*1:0*/, 16> Vtb_buffer_extra__ConstPool__TABLE_1;
void Vtb_buffer_extra___024root__trace_chg_dtype____0(Vtb_buffer_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp, uint32_t offset, const VlUnpacked<IData/*31:0*/, 2>& __VdtypeVar);
void Vtb_buffer_extra___024root__trace_chg_dtype____1(Vtb_buffer_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp, uint32_t offset, const VlUnpacked<CData/*3:0*/, 2>& __VdtypeVar);
void Vtb_buffer_extra___024root__trace_chg_dtype____2(Vtb_buffer_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp, uint32_t offset, const VlUnpacked<CData/*7:0*/, 2>& __VdtypeVar);
void Vtb_buffer_extra___024root__trace_chg_dtype____3(Vtb_buffer_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp, uint32_t offset, const VlUnpacked<CData/*7:0*/, 16>& __VdtypeVar);

void Vtb_buffer_extra___024root__trace_chg_0_sub_0(Vtb_buffer_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root__trace_chg_0_sub_0\n"); );
    Vtb_buffer_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode + 0);
    if (VL_UNLIKELY((((vlSelfRef.__Vm_traceActivity[1U] 
                       | vlSelfRef.__Vm_traceActivity[2U]) 
                      | vlSelfRef.__Vm_traceActivity[3U])))) {
        bufp->chgBit(oldp+0,(vlSelfRef.tb_buffer_extra__DOT__arst_n));
        bufp->chgCData(oldp+1,(vlSelfRef.tb_buffer_extra__DOT__mux_select),2);
        bufp->chgIData(oldp+2,(vlSelfRef.tb_buffer_extra__DOT__mux_inputs),32);
        bufp->chgCData(oldp+3,(vlSelfRef.tb_buffer_extra__DOT__demux_input),8);
        bufp->chgCData(oldp+4,(vlSelfRef.tb_buffer_extra__DOT__demux_select),2);
        bufp->chgCData(oldp+5,(vlSelfRef.tb_buffer_extra__DOT__input_valid),4);
        bufp->chgCData(oldp+6,((((((IData)(vlSelfRef.tb_buffer_extra__DOT__output_ready) 
                                   & (3U == Vtb_buffer_extra__ConstPool__TABLE_1
                                      [vlSelfRef.tb_buffer_extra__DOT__input_valid])) 
                                  << 3U) | (((IData)(vlSelfRef.tb_buffer_extra__DOT__output_ready) 
                                             & (2U 
                                                == Vtb_buffer_extra__ConstPool__TABLE_1
                                                [vlSelfRef.tb_buffer_extra__DOT__input_valid])) 
                                            << 2U)) 
                                | ((((IData)(vlSelfRef.tb_buffer_extra__DOT__output_ready) 
                                     & (1U == Vtb_buffer_extra__ConstPool__TABLE_1
                                        [vlSelfRef.tb_buffer_extra__DOT__input_valid])) 
                                    << 1U) | ((IData)(vlSelfRef.tb_buffer_extra__DOT__output_ready) 
                                              & (0U 
                                                 == Vtb_buffer_extra__ConstPool__TABLE_1
                                                 [vlSelfRef.tb_buffer_extra__DOT__input_valid]))))),4);
        bufp->chgIData(oldp+7,(vlSelfRef.tb_buffer_extra__DOT__input_data),32);
        bufp->chgBit(oldp+8,(vlSelfRef.tb_buffer_extra__DOT__output_ready));
        bufp->chgCData(oldp+9,((0x000000ffU & (vlSelfRef.tb_buffer_extra__DOT__input_data 
                                               >> ((IData)(Vtb_buffer_extra__ConstPool__TABLE_1
                                                           [vlSelfRef.tb_buffer_extra__DOT__input_valid]) 
                                                   << 3U)))),8);
        bufp->chgCData(oldp+10,(Vtb_buffer_extra__ConstPool__TABLE_1
                                [vlSelfRef.tb_buffer_extra__DOT__input_valid]),2);
        bufp->chgBit(oldp+11,(vlSelfRef.tb_buffer_extra__DOT__write_enable));
        bufp->chgCData(oldp+12,(vlSelfRef.tb_buffer_extra__DOT__write_address),4);
        bufp->chgCData(oldp+13,(vlSelfRef.tb_buffer_extra__DOT__write_data),8);
        bufp->chgCData(oldp+14,(vlSelfRef.tb_buffer_extra__DOT__read_address),4);
        bufp->chgCData(oldp+15,((0x000000ffU & (vlSelfRef.tb_buffer_extra__DOT__mux_inputs 
                                                >> 
                                                ((IData)(vlSelfRef.tb_buffer_extra__DOT__mux_select) 
                                                 << 3U)))),8);
    }
    if (VL_UNLIKELY(((vlSelfRef.__Vm_traceActivity[4U] 
                      | vlSelfRef.__Vm_traceActivity[6U])))) {
        bufp->chgBit(oldp+16,(vlSelfRef.tb_buffer_extra__DOT__output_valid));
        bufp->chgCData(oldp+17,(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__arbiter_grant),4);
        bufp->chgCData(oldp+18,(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__rr_ptr_d),2);
        bufp->chgCData(oldp+19,(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_req),4);
        bufp->chgCData(oldp+20,(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_grant),4);
    }
    if (VL_UNLIKELY((vlSelfRef.__Vm_traceActivity[5U]))) {
        bufp->chgCData(oldp+21,(vlSelfRef.tb_buffer_extra__DOT__u_mux_pipe__DOT__gen_pipe__DOT__pipe_q[1U]),8);
        bufp->chgIData(oldp+22,(vlSelfRef.tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_data_q[1U]),32);
        bufp->chgCData(oldp+23,(vlSelfRef.tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_valid_q[1U]),4);
        Vtb_buffer_extra___024root__trace_chg_dtype____0(vlSelf, bufp, 24, vlSelfRef.tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_data_q);
        Vtb_buffer_extra___024root__trace_chg_dtype____1(vlSelf, bufp, 26, vlSelfRef.tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_valid_q);
        bufp->chgCData(oldp+28,(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__rr_ptr_q),2);
        Vtb_buffer_extra___024root__trace_chg_dtype____2(vlSelf, bufp, 29, vlSelfRef.tb_buffer_extra__DOT__u_mux_pipe__DOT__gen_pipe__DOT__pipe_q);
    }
    bufp->chgBit(oldp+31,(vlSelfRef.tb_buffer_extra__DOT__clk));
    bufp->chgCData(oldp+32,(vlSelfRef.tb_buffer_extra__DOT__u_instruction_buffer__DOT__ram_q
                            [vlSelfRef.tb_buffer_extra__DOT__read_address]),8);
    bufp->chgIData(oldp+33,(vlSelfRef.tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__demux_out),32);
    bufp->chgCData(oldp+34,(vlSelfRef.tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__demux_valid),4);
    Vtb_buffer_extra___024root__trace_chg_dtype____3(vlSelf, bufp, 35, vlSelfRef.tb_buffer_extra__DOT__u_instruction_buffer__DOT__ram_q);
}

void Vtb_buffer_extra___024root__trace_chg_dtype____0(Vtb_buffer_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp, uint32_t offset, const VlUnpacked<IData/*31:0*/, 2>& __VdtypeVar) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root__trace_chg_dtype____0\n"); );
    Vtb_buffer_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode +  offset);
    bufp->chgIData(oldp+0,(__VdtypeVar[1U]),32);
    bufp->chgIData(oldp+1,(__VdtypeVar[0U]),32);
}

void Vtb_buffer_extra___024root__trace_chg_dtype____1(Vtb_buffer_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp, uint32_t offset, const VlUnpacked<CData/*3:0*/, 2>& __VdtypeVar) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root__trace_chg_dtype____1\n"); );
    Vtb_buffer_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode +  offset);
    bufp->chgCData(oldp+0,(__VdtypeVar[1]),4);
    bufp->chgCData(oldp+1,(__VdtypeVar[0]),4);
}

void Vtb_buffer_extra___024root__trace_chg_dtype____2(Vtb_buffer_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp, uint32_t offset, const VlUnpacked<CData/*7:0*/, 2>& __VdtypeVar) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root__trace_chg_dtype____2\n"); );
    Vtb_buffer_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode +  offset);
    bufp->chgCData(oldp+0,(__VdtypeVar[1]),8);
    bufp->chgCData(oldp+1,(__VdtypeVar[0]),8);
}

void Vtb_buffer_extra___024root__trace_chg_dtype____3(Vtb_buffer_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp, uint32_t offset, const VlUnpacked<CData/*7:0*/, 16>& __VdtypeVar) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root__trace_chg_dtype____3\n"); );
    Vtb_buffer_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode +  offset);
    bufp->chgCData(oldp+0,(__VdtypeVar[15]),8);
    bufp->chgCData(oldp+1,(__VdtypeVar[14]),8);
    bufp->chgCData(oldp+2,(__VdtypeVar[13]),8);
    bufp->chgCData(oldp+3,(__VdtypeVar[12]),8);
    bufp->chgCData(oldp+4,(__VdtypeVar[11]),8);
    bufp->chgCData(oldp+5,(__VdtypeVar[10]),8);
    bufp->chgCData(oldp+6,(__VdtypeVar[9]),8);
    bufp->chgCData(oldp+7,(__VdtypeVar[8]),8);
    bufp->chgCData(oldp+8,(__VdtypeVar[7]),8);
    bufp->chgCData(oldp+9,(__VdtypeVar[6]),8);
    bufp->chgCData(oldp+10,(__VdtypeVar[5]),8);
    bufp->chgCData(oldp+11,(__VdtypeVar[4]),8);
    bufp->chgCData(oldp+12,(__VdtypeVar[3]),8);
    bufp->chgCData(oldp+13,(__VdtypeVar[2]),8);
    bufp->chgCData(oldp+14,(__VdtypeVar[1]),8);
    bufp->chgCData(oldp+15,(__VdtypeVar[0]),8);
}

void Vtb_buffer_extra___024root__trace_cleanup(void* voidSelf, VerilatedVcd* /*unused*/) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root__trace_cleanup\n"); );
    // Body
    Vtb_buffer_extra___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_buffer_extra___024root*>(voidSelf);
    Vtb_buffer_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    vlSymsp->__Vm_activity = false;
    vlSymsp->TOP.__Vm_traceActivity[0U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[1U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[2U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[3U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[4U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[5U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[6U] = 0U;
}
