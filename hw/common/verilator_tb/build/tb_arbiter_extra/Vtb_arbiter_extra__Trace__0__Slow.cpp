// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Tracing implementation internals

#include "verilated_vcd_c.h"
#include "Vtb_arbiter_extra__Syms.h"


VL_ATTR_COLD void Vtb_arbiter_extra___024root__trace_init_sub__TOP__0(Vtb_arbiter_extra___024root* vlSelf, VerilatedVcd* tracep) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_arbiter_extra___024root__trace_init_sub__TOP__0\n"); );
    Vtb_arbiter_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    const int c = vlSymsp->__Vm_baseCode;
    VL_TRACE_PUSH_PREFIX(tracep, "tb_arbiter_extra", VerilatedTracePrefixType::SCOPE_MODULE, 0, 0);
    VL_TRACE_DECL_BIT(tracep,c+9,0,"clk",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BIT(tracep,c+10,0,"arst_n",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BIT(tracep,c+11,0,"load",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BIT(tracep,c+12,0,"count_up",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BUS(tracep,c+13,0,"load_data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 3,0);
    VL_TRACE_DECL_BUS(tracep,c+6,0,"count_data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 3,0);
    VL_TRACE_DECL_BIT(tracep,c+7,0,"overflow",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BUS(tracep,c+14,0,"requests",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 3,0);
    VL_TRACE_DECL_BUS(tracep,c+0,0,"grants",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 3,0);
    VL_TRACE_DECL_BIT(tracep,c+1,0,"grant_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC);
    VL_TRACE_PUSH_PREFIX(tracep, "weights", VerilatedTracePrefixType::ARRAY_UNPACKED, 3, 0);
    for (int i = 0; i < 4; ++i) {
        VL_TRACE_DECL_BUS_ARRAY(tracep,c+15+i*1,0,"",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, (3 - i), 2,0);
    }
    VL_TRACE_POP_PREFIX(tracep);
    VL_TRACE_PUSH_PREFIX(tracep, "u_arbiter", VerilatedTracePrefixType::SCOPE_MODULE, 0, 0);
    VL_TRACE_DECL_BUS(tracep,c+20,0,"NUM_PORTS",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BUS(tracep,c+21,0,"PORT_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BIT(tracep,c+9,0,"clk_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BIT(tracep,c+10,0,"arst_ni",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BUS(tracep,c+14,0,"req_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 3,0);
    VL_TRACE_DECL_BUS(tracep,c+0,0,"grant_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 3,0);
    VL_TRACE_DECL_BIT(tracep,c+1,0,"grant_valid_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC);
    VL_TRACE_PUSH_PREFIX(tracep, "priority_p_i", VerilatedTracePrefixType::ARRAY_UNPACKED, 3, 0);
    for (int i = 0; i < 4; ++i) {
        VL_TRACE_DECL_BUS_ARRAY(tracep,c+2+i*1,0,"",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, (3 - i), 2,0);
    }
    VL_TRACE_POP_PREFIX(tracep);
    VL_TRACE_DECL_BUS(tracep,c+22,0,"rr_ptr_d",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 1,0);
    VL_TRACE_DECL_BUS(tracep,c+23,0,"rr_ptr_q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 1,0);
    VL_TRACE_DECL_BUS(tracep,c+0,0,"arbiter_grant",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 3,0);
    VL_TRACE_POP_PREFIX(tracep);
    VL_TRACE_PUSH_PREFIX(tracep, "u_counter", VerilatedTracePrefixType::SCOPE_MODULE, 0, 0);
    VL_TRACE_DECL_BUS(tracep,c+20,0,"WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BIT(tracep,c+9,0,"clk_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BIT(tracep,c+10,0,"arst_ni",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BIT(tracep,c+24,0,"en_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BIT(tracep,c+11,0,"load_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BIT(tracep,c+12,0,"type_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BUS(tracep,c+13,0,"data_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 3,0);
    VL_TRACE_DECL_BUS(tracep,c+6,0,"data_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 3,0);
    VL_TRACE_DECL_BIT(tracep,c+7,0,"over_flow_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BUS(tracep,c+19,0,"cnt_d",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 4,0);
    VL_TRACE_DECL_BUS(tracep,c+8,0,"cnt_q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 4,0);
    VL_TRACE_POP_PREFIX(tracep);
    VL_TRACE_POP_PREFIX(tracep);
}

VL_ATTR_COLD void Vtb_arbiter_extra___024root__trace_init_top(Vtb_arbiter_extra___024root* vlSelf, VerilatedVcd* tracep) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_arbiter_extra___024root__trace_init_top\n"); );
    Vtb_arbiter_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_arbiter_extra___024root__trace_init_sub__TOP__0(vlSelf, tracep);
}

VL_ATTR_COLD void Vtb_arbiter_extra___024root__trace_const_0(void* voidSelf, VerilatedVcd::Buffer* bufp);
VL_ATTR_COLD void Vtb_arbiter_extra___024root__trace_full_0(void* voidSelf, VerilatedVcd::Buffer* bufp);
void Vtb_arbiter_extra___024root__trace_chg_0(void* voidSelf, VerilatedVcd::Buffer* bufp);
void Vtb_arbiter_extra___024root__trace_cleanup(void* voidSelf, VerilatedVcd* /*unused*/);

VL_ATTR_COLD void Vtb_arbiter_extra___024root__trace_register(Vtb_arbiter_extra___024root* vlSelf, VerilatedVcd* tracep) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_arbiter_extra___024root__trace_register\n"); );
    Vtb_arbiter_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    tracep->addConstCb(&Vtb_arbiter_extra___024root__trace_const_0, 0, vlSelf);
    tracep->addFullCb(&Vtb_arbiter_extra___024root__trace_full_0, 0, vlSelf);
    tracep->addChgCb(&Vtb_arbiter_extra___024root__trace_chg_0, 0, vlSelf);
    tracep->addCleanupCb(&Vtb_arbiter_extra___024root__trace_cleanup, vlSelf);
}

VL_ATTR_COLD void Vtb_arbiter_extra___024root__trace_const_0_sub_0(Vtb_arbiter_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp);

VL_ATTR_COLD void Vtb_arbiter_extra___024root__trace_const_0(void* voidSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_arbiter_extra___024root__trace_const_0\n"); );
    // Body
    Vtb_arbiter_extra___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_arbiter_extra___024root*>(voidSelf);
    Vtb_arbiter_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    Vtb_arbiter_extra___024root__trace_const_0_sub_0((&vlSymsp->TOP), bufp);
}

VL_ATTR_COLD void Vtb_arbiter_extra___024root__trace_const_0_sub_0(Vtb_arbiter_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_arbiter_extra___024root__trace_const_0_sub_0\n"); );
    Vtb_arbiter_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode);
    bufp->fullIData(oldp+20,(4U),32);
    bufp->fullIData(oldp+21,(8U),32);
    bufp->fullCData(oldp+22,(vlSelfRef.tb_arbiter_extra__DOT__u_arbiter__DOT__rr_ptr_d),2);
    bufp->fullCData(oldp+23,(vlSelfRef.tb_arbiter_extra__DOT__u_arbiter__DOT__rr_ptr_q),2);
    bufp->fullBit(oldp+24,(1U));
}

VL_ATTR_COLD void Vtb_arbiter_extra___024root__trace_full_0_sub_0(Vtb_arbiter_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp);

VL_ATTR_COLD void Vtb_arbiter_extra___024root__trace_full_0(void* voidSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_arbiter_extra___024root__trace_full_0\n"); );
    // Body
    Vtb_arbiter_extra___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_arbiter_extra___024root*>(voidSelf);
    Vtb_arbiter_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    Vtb_arbiter_extra___024root__trace_full_0_sub_0((&vlSymsp->TOP), bufp);
}

VL_ATTR_COLD void Vtb_arbiter_extra___024root__trace_full_0_sub_0(Vtb_arbiter_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_arbiter_extra___024root__trace_full_0_sub_0\n"); );
    Vtb_arbiter_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode);
    bufp->fullCData(oldp+0,(vlSelfRef.tb_arbiter_extra__DOT__u_arbiter__DOT__arbiter_grant),4);
    bufp->fullBit(oldp+1,(vlSelfRef.tb_arbiter_extra__DOT__grant_valid));
    bufp->fullCData(oldp+2,(vlSelfRef.tb_arbiter_extra__DOT____Vcellinp__u_arbiter__priority_p_i[3]),3);
    bufp->fullCData(oldp+3,(vlSelfRef.tb_arbiter_extra__DOT____Vcellinp__u_arbiter__priority_p_i[2]),3);
    bufp->fullCData(oldp+4,(vlSelfRef.tb_arbiter_extra__DOT____Vcellinp__u_arbiter__priority_p_i[1]),3);
    bufp->fullCData(oldp+5,(vlSelfRef.tb_arbiter_extra__DOT____Vcellinp__u_arbiter__priority_p_i[0]),3);
    bufp->fullCData(oldp+6,((0x0000000fU & (IData)(vlSelfRef.tb_arbiter_extra__DOT__u_counter__DOT__cnt_q))),4);
    bufp->fullBit(oldp+7,((1U & ((IData)(vlSelfRef.tb_arbiter_extra__DOT__u_counter__DOT__cnt_q) 
                                 >> 4U))));
    bufp->fullCData(oldp+8,(vlSelfRef.tb_arbiter_extra__DOT__u_counter__DOT__cnt_q),5);
    bufp->fullBit(oldp+9,(vlSelfRef.tb_arbiter_extra__DOT__clk));
    bufp->fullBit(oldp+10,(vlSelfRef.tb_arbiter_extra__DOT__arst_n));
    bufp->fullBit(oldp+11,(vlSelfRef.tb_arbiter_extra__DOT__load));
    bufp->fullBit(oldp+12,(vlSelfRef.tb_arbiter_extra__DOT__count_up));
    bufp->fullCData(oldp+13,(vlSelfRef.tb_arbiter_extra__DOT__load_data),4);
    bufp->fullCData(oldp+14,(vlSelfRef.tb_arbiter_extra__DOT__requests),4);
    bufp->fullCData(oldp+15,(vlSelfRef.tb_arbiter_extra__DOT__weights[3]),3);
    bufp->fullCData(oldp+16,(vlSelfRef.tb_arbiter_extra__DOT__weights[2]),3);
    bufp->fullCData(oldp+17,(vlSelfRef.tb_arbiter_extra__DOT__weights[1]),3);
    bufp->fullCData(oldp+18,(vlSelfRef.tb_arbiter_extra__DOT__weights[0]),3);
    bufp->fullCData(oldp+19,((0x0000001fU & ((IData)(vlSelfRef.tb_arbiter_extra__DOT__load)
                                              ? (IData)(vlSelfRef.tb_arbiter_extra__DOT__load_data)
                                              : ((IData)(vlSelfRef.tb_arbiter_extra__DOT__count_up)
                                                  ? 
                                                 ((IData)(1U) 
                                                  + (IData)(vlSelfRef.tb_arbiter_extra__DOT__u_counter__DOT__cnt_q))
                                                  : 
                                                 ((IData)(vlSelfRef.tb_arbiter_extra__DOT__u_counter__DOT__cnt_q) 
                                                  - (IData)(1U)))))),5);
}
