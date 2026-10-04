// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Tracing implementation internals

#include "verilated_vcd_c.h"
#include "Vtb_datapath__Syms.h"


VL_ATTR_COLD void Vtb_datapath___024root__trace_init_sub__TOP__0(Vtb_datapath___024root* vlSelf, VerilatedVcd* tracep) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root__trace_init_sub__TOP__0\n"); );
    Vtb_datapath__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    const int c = vlSymsp->__Vm_baseCode;
    VL_TRACE_PUSH_PREFIX(tracep, "tb_datapath", VerilatedTracePrefixType::SCOPE_MODULE, 0, 0);
    VL_TRACE_DECL_BUS(tracep,c+8,0,"DATA_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BUS(tracep,c+9,0,"NUM_PORTS",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BUS(tracep,c+0,0,"bin_data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 7,0);
    VL_TRACE_DECL_BUS(tracep,c+1,0,"gray_data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 7,0);
    VL_TRACE_DECL_BUS(tracep,c+2,0,"decoded_data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 7,0);
    VL_TRACE_DECL_BUS(tracep,c+3,0,"mux_data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 31,0);
    VL_TRACE_DECL_BUS(tracep,c+4,0,"select",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 1,0);
    VL_TRACE_DECL_BUS(tracep,c+5,0,"mux_result",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 7,0);
    VL_TRACE_DECL_BUS(tracep,c+6,0,"demux_data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 31,0);
    VL_TRACE_DECL_BUS(tracep,c+7,0,"demux_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 3,0);
    VL_TRACE_PUSH_PREFIX(tracep, "u_bin_to_gray", VerilatedTracePrefixType::SCOPE_MODULE, 0, 0);
    VL_TRACE_DECL_BUS(tracep,c+10,0,"WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BUS(tracep,c+0,0,"bin_data_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 7,0);
    VL_TRACE_DECL_BUS(tracep,c+1,0,"gray_data_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 7,0);
    VL_TRACE_POP_PREFIX(tracep);
    VL_TRACE_PUSH_PREFIX(tracep, "u_demux", VerilatedTracePrefixType::SCOPE_MODULE, 0, 0);
    VL_TRACE_DECL_BUS(tracep,c+10,0,"DATA_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BUS(tracep,c+11,0,"NUM_PORTS",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BUS(tracep,c+5,0,"data_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 7,0);
    VL_TRACE_DECL_BUS(tracep,c+4,0,"sel_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 1,0);
    VL_TRACE_DECL_BUS(tracep,c+6,0,"data_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 31,0);
    VL_TRACE_DECL_BUS(tracep,c+7,0,"valid_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 3,0);
    VL_TRACE_POP_PREFIX(tracep);
    VL_TRACE_PUSH_PREFIX(tracep, "u_gray_to_bin", VerilatedTracePrefixType::SCOPE_MODULE, 0, 0);
    VL_TRACE_DECL_BUS(tracep,c+10,0,"WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BUS(tracep,c+1,0,"gray_data_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 7,0);
    VL_TRACE_DECL_BUS(tracep,c+2,0,"bin_data_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 7,0);
    VL_TRACE_POP_PREFIX(tracep);
    VL_TRACE_PUSH_PREFIX(tracep, "u_mux", VerilatedTracePrefixType::SCOPE_MODULE, 0, 0);
    VL_TRACE_DECL_BUS(tracep,c+10,0,"DATA_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BUS(tracep,c+11,0,"NUM_PORTS",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BUS(tracep,c+3,0,"data_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 31,0);
    VL_TRACE_DECL_BUS(tracep,c+4,0,"sel_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 1,0);
    VL_TRACE_DECL_BUS(tracep,c+5,0,"data_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 7,0);
    VL_TRACE_POP_PREFIX(tracep);
    VL_TRACE_POP_PREFIX(tracep);
}

VL_ATTR_COLD void Vtb_datapath___024root__trace_init_top(Vtb_datapath___024root* vlSelf, VerilatedVcd* tracep) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root__trace_init_top\n"); );
    Vtb_datapath__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_datapath___024root__trace_init_sub__TOP__0(vlSelf, tracep);
}

VL_ATTR_COLD void Vtb_datapath___024root__trace_const_0(void* voidSelf, VerilatedVcd::Buffer* bufp);
VL_ATTR_COLD void Vtb_datapath___024root__trace_full_0(void* voidSelf, VerilatedVcd::Buffer* bufp);
void Vtb_datapath___024root__trace_chg_0(void* voidSelf, VerilatedVcd::Buffer* bufp);
void Vtb_datapath___024root__trace_cleanup(void* voidSelf, VerilatedVcd* /*unused*/);

VL_ATTR_COLD void Vtb_datapath___024root__trace_register(Vtb_datapath___024root* vlSelf, VerilatedVcd* tracep) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root__trace_register\n"); );
    Vtb_datapath__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    tracep->addConstCb(&Vtb_datapath___024root__trace_const_0, 0, vlSelf);
    tracep->addFullCb(&Vtb_datapath___024root__trace_full_0, 0, vlSelf);
    tracep->addChgCb(&Vtb_datapath___024root__trace_chg_0, 0, vlSelf);
    tracep->addCleanupCb(&Vtb_datapath___024root__trace_cleanup, vlSelf);
}

VL_ATTR_COLD void Vtb_datapath___024root__trace_const_0_sub_0(Vtb_datapath___024root* vlSelf, VerilatedVcd::Buffer* bufp);

VL_ATTR_COLD void Vtb_datapath___024root__trace_const_0(void* voidSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root__trace_const_0\n"); );
    // Body
    Vtb_datapath___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_datapath___024root*>(voidSelf);
    Vtb_datapath__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    Vtb_datapath___024root__trace_const_0_sub_0((&vlSymsp->TOP), bufp);
}

VL_ATTR_COLD void Vtb_datapath___024root__trace_const_0_sub_0(Vtb_datapath___024root* vlSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root__trace_const_0_sub_0\n"); );
    Vtb_datapath__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode);
    bufp->fullIData(oldp+8,(8U),32);
    bufp->fullIData(oldp+9,(4U),32);
    bufp->fullIData(oldp+10,(8U),32);
    bufp->fullIData(oldp+11,(4U),32);
}

VL_ATTR_COLD void Vtb_datapath___024root__trace_full_0_sub_0(Vtb_datapath___024root* vlSelf, VerilatedVcd::Buffer* bufp);

VL_ATTR_COLD void Vtb_datapath___024root__trace_full_0(void* voidSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root__trace_full_0\n"); );
    // Body
    Vtb_datapath___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_datapath___024root*>(voidSelf);
    Vtb_datapath__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    Vtb_datapath___024root__trace_full_0_sub_0((&vlSymsp->TOP), bufp);
}

VL_ATTR_COLD void Vtb_datapath___024root__trace_full_0_sub_0(Vtb_datapath___024root* vlSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root__trace_full_0_sub_0\n"); );
    Vtb_datapath__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode);
    bufp->fullCData(oldp+0,(vlSelfRef.tb_datapath__DOT__bin_data),8);
    bufp->fullCData(oldp+1,(vlSelfRef.tb_datapath__DOT__u_bin_to_gray__DOT__gray_data_o),8);
    bufp->fullCData(oldp+2,((((((2U & ((IData)(vlSelfRef.tb_datapath__DOT__u_bin_to_gray__DOT__gray_data_o) 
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
                                         << 4U)) | 
                             ((((2U & (VL_REDXOR_32(
                                                    (0x0000001fU 
                                                     & ((IData)(vlSelfRef.tb_datapath__DOT__u_bin_to_gray__DOT__gray_data_o) 
                                                        >> 3U))) 
                                       << 1U)) | (1U 
                                                  & VL_REDXOR_32(
                                                                 (0x0000003fU 
                                                                  & ((IData)(vlSelfRef.tb_datapath__DOT__u_bin_to_gray__DOT__gray_data_o) 
                                                                     >> 2U))))) 
                               << 2U) | ((2U & (VL_REDXOR_32(
                                                             (0x0000007fU 
                                                              & ((IData)(vlSelfRef.tb_datapath__DOT__u_bin_to_gray__DOT__gray_data_o) 
                                                                 >> 1U))) 
                                                << 1U)) 
                                         | (1U & VL_REDXOR_8(vlSelfRef.tb_datapath__DOT__u_bin_to_gray__DOT__gray_data_o)))))),8);
    bufp->fullIData(oldp+3,(vlSelfRef.tb_datapath__DOT__mux_data),32);
    bufp->fullCData(oldp+4,(vlSelfRef.tb_datapath__DOT__select),2);
    bufp->fullCData(oldp+5,((0x000000ffU & (vlSelfRef.tb_datapath__DOT__mux_data 
                                            >> ((IData)(vlSelfRef.tb_datapath__DOT__select) 
                                                << 3U)))),8);
    bufp->fullIData(oldp+6,(vlSelfRef.tb_datapath__DOT____Vcellout__u_demux__data_o),32);
    bufp->fullCData(oldp+7,(vlSelfRef.tb_datapath__DOT__demux_valid),4);
}
