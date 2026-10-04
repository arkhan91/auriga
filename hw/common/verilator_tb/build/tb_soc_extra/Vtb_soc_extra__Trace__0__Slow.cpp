// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Tracing implementation internals

#include "verilated_vcd_c.h"
#include "Vtb_soc_extra__Syms.h"


VL_ATTR_COLD void Vtb_soc_extra___024root__trace_init_dtype____0(Vtb_soc_extra___024root* vlSelf, VerilatedVcd* tracep, const char* name, uint32_t fidx, uint32_t c, VerilatedTraceSigDirection direction);
VL_ATTR_COLD void Vtb_soc_extra___024root__trace_init_dtype____1(Vtb_soc_extra___024root* vlSelf, VerilatedVcd* tracep, const char* name, uint32_t fidx, uint32_t c, VerilatedTraceSigDirection direction);

VL_ATTR_COLD void Vtb_soc_extra___024root__trace_init_sub__TOP__0(Vtb_soc_extra___024root* vlSelf, VerilatedVcd* tracep) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_soc_extra___024root__trace_init_sub__TOP__0\n"); );
    Vtb_soc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    const int c = vlSymsp->__Vm_baseCode;
    VL_TRACE_PUSH_PREFIX(tracep, "tb_soc_extra", VerilatedTracePrefixType::SCOPE_MODULE, 0, 0);
    VL_TRACE_DECL_BUS(tracep,c+0,0,"address",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 31,0);
    VL_TRACE_DECL_BUS(tracep,c+9,0,"static_cs",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 3,0);
    VL_TRACE_DECL_BIT(tracep,c+10,0,"static_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BIT(tracep,c+11,0,"static_error",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BUS(tracep,c+12,0,"static_slave",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 1,0);
    VL_TRACE_DECL_BUS(tracep,c+20,0,"static_offset",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 31,0);
    VL_TRACE_DECL_WIDE(tracep,c+1,0,"base_addresses",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 127,0);
    VL_TRACE_DECL_WIDE(tracep,c+5,0,"address_masks",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 127,0);
    VL_TRACE_DECL_BUS(tracep,c+13,0,"dynamic_cs",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 3,0);
    VL_TRACE_DECL_BIT(tracep,c+14,0,"dynamic_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BIT(tracep,c+15,0,"dynamic_error",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BUS(tracep,c+16,0,"dynamic_slave",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 1,0);
    VL_TRACE_DECL_BUS(tracep,c+21,0,"dynamic_offset",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 31,0);
    VL_TRACE_PUSH_PREFIX(tracep, "u_dynamic_decoder", VerilatedTracePrefixType::SCOPE_MODULE, 0, 0);
    VL_TRACE_DECL_BUS(tracep,c+22,0,"NUM_SLAVES",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BUS(tracep,c+23,0,"ADDR_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_WIDE(tracep,c+1,0,"base_addr_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 127,0);
    VL_TRACE_DECL_WIDE(tracep,c+5,0,"addr_mask_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 127,0);
    VL_TRACE_DECL_BUS(tracep,c+0,0,"addr_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 31,0);
    VL_TRACE_DECL_BUS(tracep,c+13,0,"cs_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 3,0);
    VL_TRACE_DECL_BIT(tracep,c+14,0,"cs_valid_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BIT(tracep,c+15,0,"cs_error_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BUS(tracep,c+16,0,"selected_slave_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 1,0);
    VL_TRACE_DECL_BUS(tracep,c+21,0,"addr_offset_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 31,0);
    VL_TRACE_DECL_BUS(tracep,c+13,0,"cs_match",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 3,0);
    VL_TRACE_DECL_BUS(tracep,c+17,0,"match_count",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 2,0);
    VL_TRACE_POP_PREFIX(tracep);
    VL_TRACE_PUSH_PREFIX(tracep, "u_static_decoder", VerilatedTracePrefixType::SCOPE_MODULE, 0, 0);
    VL_TRACE_DECL_BUS(tracep,c+22,0,"NUM_SLAVES",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BUS(tracep,c+23,0,"ADDR_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BUS(tracep,c+24,0,"RANGE_BITS",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BIT(tracep,c+25,0,"ENABLE_RAS",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::BIT);
    VL_TRACE_DECL_BUS(tracep,c+0,0,"addr_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 31,0);
    VL_TRACE_DECL_BUS(tracep,c+9,0,"cs_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 3,0);
    VL_TRACE_DECL_BIT(tracep,c+10,0,"cs_valid_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BIT(tracep,c+11,0,"cs_error_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BUS(tracep,c+12,0,"selected_slave_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 1,0);
    VL_TRACE_DECL_BUS(tracep,c+20,0,"addr_offset_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 31,0);

    Vtb_soc_extra___024root__trace_init_dtype____0(vlSelf, tracep, "BASE_ADDR", 0, c+26, VerilatedTraceSigDirection::NONE);

    Vtb_soc_extra___024root__trace_init_dtype____1(vlSelf, tracep, "ADDR_MASK", 0, c+30, VerilatedTraceSigDirection::NONE);
    VL_TRACE_DECL_BUS(tracep,c+18,0,"cs_match",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 3,0);
    VL_TRACE_DECL_BIT(tracep,c+10,0,"match_count_nonzero",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BUS(tracep,c+19,0,"match_count",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 2,0);
    VL_TRACE_DECL_BUS(tracep,c+9,0,"cs_selected",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 3,0);
    VL_TRACE_DECL_BUS(tracep,c+12,0,"slave_index",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 1,0);
    VL_TRACE_POP_PREFIX(tracep);
    VL_TRACE_POP_PREFIX(tracep);
}

VL_ATTR_COLD void Vtb_soc_extra___024root__trace_init_dtype_sub____0(Vtb_soc_extra___024root* vlSelf, VerilatedVcd* tracep, const char* name, uint32_t fidx, uint32_t c, VerilatedTraceSigDirection direction);

VL_ATTR_COLD void Vtb_soc_extra___024root__trace_init_dtype____0(Vtb_soc_extra___024root* vlSelf, VerilatedVcd* tracep, const char* name, uint32_t fidx, uint32_t c, VerilatedTraceSigDirection direction) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_soc_extra___024root__trace_init_dtype____0\n"); );
    Vtb_soc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_soc_extra___024root__trace_init_dtype_sub____0(vlSelf, tracep, name, fidx, c, direction);
}

VL_ATTR_COLD void Vtb_soc_extra___024root__trace_init_dtype_sub____0(Vtb_soc_extra___024root* vlSelf, VerilatedVcd* tracep, const char* name, uint32_t fidx, uint32_t c, VerilatedTraceSigDirection direction) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_soc_extra___024root__trace_init_dtype_sub____0\n"); );
    Vtb_soc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    VL_TRACE_PUSH_PREFIX(tracep, name, VerilatedTracePrefixType::ARRAY_UNPACKED, 3, 0);
    for (int i = 0; i < 4; ++i) {
        VL_TRACE_DECL_BUS_ARRAY(tracep,c+0+i*1,fidx,"",-1, direction, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, (3 - i), 31,0);
    }
    VL_TRACE_POP_PREFIX(tracep);
}

VL_ATTR_COLD void Vtb_soc_extra___024root__trace_init_dtype_sub____1(Vtb_soc_extra___024root* vlSelf, VerilatedVcd* tracep, const char* name, uint32_t fidx, uint32_t c, VerilatedTraceSigDirection direction);

VL_ATTR_COLD void Vtb_soc_extra___024root__trace_init_dtype____1(Vtb_soc_extra___024root* vlSelf, VerilatedVcd* tracep, const char* name, uint32_t fidx, uint32_t c, VerilatedTraceSigDirection direction) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_soc_extra___024root__trace_init_dtype____1\n"); );
    Vtb_soc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_soc_extra___024root__trace_init_dtype_sub____1(vlSelf, tracep, name, fidx, c, direction);
}

VL_ATTR_COLD void Vtb_soc_extra___024root__trace_init_dtype_sub____1(Vtb_soc_extra___024root* vlSelf, VerilatedVcd* tracep, const char* name, uint32_t fidx, uint32_t c, VerilatedTraceSigDirection direction) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_soc_extra___024root__trace_init_dtype_sub____1\n"); );
    Vtb_soc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    VL_TRACE_PUSH_PREFIX(tracep, name, VerilatedTracePrefixType::ARRAY_UNPACKED, 3, 0);
    for (int i = 0; i < 4; ++i) {
        VL_TRACE_DECL_BUS_ARRAY(tracep,c+0+i*1,fidx,"",-1, direction, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, (3 - i), 31,0);
    }
    VL_TRACE_POP_PREFIX(tracep);
}

VL_ATTR_COLD void Vtb_soc_extra___024root__trace_init_top(Vtb_soc_extra___024root* vlSelf, VerilatedVcd* tracep) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_soc_extra___024root__trace_init_top\n"); );
    Vtb_soc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_soc_extra___024root__trace_init_sub__TOP__0(vlSelf, tracep);
}

VL_ATTR_COLD void Vtb_soc_extra___024root__trace_const_0(void* voidSelf, VerilatedVcd::Buffer* bufp);
VL_ATTR_COLD void Vtb_soc_extra___024root__trace_full_0(void* voidSelf, VerilatedVcd::Buffer* bufp);
void Vtb_soc_extra___024root__trace_chg_0(void* voidSelf, VerilatedVcd::Buffer* bufp);
void Vtb_soc_extra___024root__trace_cleanup(void* voidSelf, VerilatedVcd* /*unused*/);

VL_ATTR_COLD void Vtb_soc_extra___024root__trace_register(Vtb_soc_extra___024root* vlSelf, VerilatedVcd* tracep) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_soc_extra___024root__trace_register\n"); );
    Vtb_soc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    tracep->addConstCb(&Vtb_soc_extra___024root__trace_const_0, 0, vlSelf);
    tracep->addFullCb(&Vtb_soc_extra___024root__trace_full_0, 0, vlSelf);
    tracep->addChgCb(&Vtb_soc_extra___024root__trace_chg_0, 0, vlSelf);
    tracep->addCleanupCb(&Vtb_soc_extra___024root__trace_cleanup, vlSelf);
}

VL_ATTR_COLD void Vtb_soc_extra___024root__trace_const_0_sub_0(Vtb_soc_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp);

VL_ATTR_COLD void Vtb_soc_extra___024root__trace_const_0(void* voidSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_soc_extra___024root__trace_const_0\n"); );
    // Body
    Vtb_soc_extra___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_soc_extra___024root*>(voidSelf);
    Vtb_soc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    Vtb_soc_extra___024root__trace_const_0_sub_0((&vlSymsp->TOP), bufp);
}

VL_ATTR_COLD void Vtb_soc_extra___024root__trace_const_dtype____0(Vtb_soc_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp, uint32_t offset, const VlUnpacked<IData/*31:0*/, 4>& __VdtypeVar);
VL_ATTR_COLD void Vtb_soc_extra___024root__trace_const_dtype____1(Vtb_soc_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp, uint32_t offset, const VlUnpacked<IData/*31:0*/, 4>& __VdtypeVar);

VL_ATTR_COLD void Vtb_soc_extra___024root__trace_const_0_sub_0(Vtb_soc_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_soc_extra___024root__trace_const_0_sub_0\n"); );
    Vtb_soc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode);
    bufp->fullIData(oldp+22,(4U),32);
    bufp->fullIData(oldp+23,(0x00000020U),32);
    bufp->fullIData(oldp+24,(0x0000000cU),32);
    bufp->fullBit(oldp+25,(1U));
    Vtb_soc_extra___024root__trace_const_dtype____0(vlSelf, bufp, 26, vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__BASE_ADDR);
    Vtb_soc_extra___024root__trace_const_dtype____1(vlSelf, bufp, 30, vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__ADDR_MASK);
}

VL_ATTR_COLD void Vtb_soc_extra___024root__trace_const_dtype____0(Vtb_soc_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp, uint32_t offset, const VlUnpacked<IData/*31:0*/, 4>& __VdtypeVar) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_soc_extra___024root__trace_const_dtype____0\n"); );
    Vtb_soc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode + offset);
    bufp->fullIData(oldp+0,(__VdtypeVar[3]),32);
    bufp->fullIData(oldp+1,(__VdtypeVar[2]),32);
    bufp->fullIData(oldp+2,(__VdtypeVar[1]),32);
    bufp->fullIData(oldp+3,(__VdtypeVar[0]),32);
}

VL_ATTR_COLD void Vtb_soc_extra___024root__trace_const_dtype____1(Vtb_soc_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp, uint32_t offset, const VlUnpacked<IData/*31:0*/, 4>& __VdtypeVar) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_soc_extra___024root__trace_const_dtype____1\n"); );
    Vtb_soc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode + offset);
    bufp->fullIData(oldp+0,(__VdtypeVar[3]),32);
    bufp->fullIData(oldp+1,(__VdtypeVar[2]),32);
    bufp->fullIData(oldp+2,(__VdtypeVar[1]),32);
    bufp->fullIData(oldp+3,(__VdtypeVar[0]),32);
}

VL_ATTR_COLD void Vtb_soc_extra___024root__trace_full_0_sub_0(Vtb_soc_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp);

VL_ATTR_COLD void Vtb_soc_extra___024root__trace_full_0(void* voidSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_soc_extra___024root__trace_full_0\n"); );
    // Body
    Vtb_soc_extra___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_soc_extra___024root*>(voidSelf);
    Vtb_soc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    Vtb_soc_extra___024root__trace_full_0_sub_0((&vlSymsp->TOP), bufp);
}

extern const VlUnpacked<CData/*1:0*/, 16> Vtb_soc_extra__ConstPool__TABLE_1;

VL_ATTR_COLD void Vtb_soc_extra___024root__trace_full_0_sub_0(Vtb_soc_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_soc_extra___024root__trace_full_0_sub_0\n"); );
    Vtb_soc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode);
    bufp->fullIData(oldp+0,(vlSelfRef.tb_soc_extra__DOT__address),32);
    bufp->fullWData(oldp+1,(vlSelfRef.tb_soc_extra__DOT__base_addresses),128);
    bufp->fullWData(oldp+5,(vlSelfRef.tb_soc_extra__DOT__address_masks),128);
    bufp->fullCData(oldp+9,(vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__cs_o),4);
    bufp->fullBit(oldp+10,((0U < (7U & VL_COUNTONES_I((IData)(vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__cs_match))))));
    bufp->fullBit(oldp+11,((1U < (7U & VL_COUNTONES_I((IData)(vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__cs_match))))));
    bufp->fullCData(oldp+12,(Vtb_soc_extra__ConstPool__TABLE_1
                             [vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__cs_o]),2);
    bufp->fullCData(oldp+13,(((((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_215) 
                                << 3U) | ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_214) 
                                          << 2U)) | 
                              (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_213) 
                                << 1U) | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_212)))),4);
    bufp->fullBit(oldp+14,((0U < (7U & ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_212) 
                                        + ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_213) 
                                           + ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_215) 
                                              + (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_214))))))));
    bufp->fullBit(oldp+15,((1U < (7U & ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_212) 
                                        + ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_213) 
                                           + ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_215) 
                                              + (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_214))))))));
    bufp->fullCData(oldp+16,(Vtb_soc_extra__ConstPool__TABLE_1
                             [((((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_215) 
                                 << 3U) | ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_214) 
                                           << 2U)) 
                               | (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_213) 
                                   << 1U) | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_212)))]),2);
    bufp->fullCData(oldp+17,((7U & ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_212) 
                                    + ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_213) 
                                       + ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_215) 
                                          + (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_214)))))),3);
    bufp->fullCData(oldp+18,(vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__cs_match),4);
    bufp->fullCData(oldp+19,((7U & VL_COUNTONES_I((IData)(vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__cs_match)))),3);
    bufp->fullIData(oldp+20,(((8U & (IData)(vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__cs_o))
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
    bufp->fullIData(oldp+21,(((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_215)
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
