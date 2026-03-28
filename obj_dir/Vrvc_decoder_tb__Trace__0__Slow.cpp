// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Tracing implementation internals
#include "verilated_fst_c.h"
#include "Vrvc_decoder_tb__Syms.h"


VL_ATTR_COLD void Vrvc_decoder_tb___024root__trace_init_sub__TOP__core_pkg__0(Vrvc_decoder_tb___024root* vlSelf, VerilatedFst* tracep);

VL_ATTR_COLD void Vrvc_decoder_tb___024root__trace_init_sub__TOP__0(Vrvc_decoder_tb___024root* vlSelf, VerilatedFst* tracep) {
    if (false && vlSelf) {}  // Prevent unused
    Vrvc_decoder_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vrvc_decoder_tb___024root__trace_init_sub__TOP__0\n"); );
    // Init
    const int c = vlSymsp->__Vm_baseCode;
    // Body
    tracep->pushPrefix("core_pkg", VerilatedTracePrefixType::SCOPE_MODULE);
    Vrvc_decoder_tb___024root__trace_init_sub__TOP__core_pkg__0(vlSelf, tracep);
    tracep->popPrefix();
    tracep->pushPrefix("rvc_decoder_tb", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+1,0,"compressed_instr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->declBus(c+2,0,"program_cnt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+13,0,"expanded_instr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+17,0,"is_compressed",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+14,0,"is_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+3,0,"test_count",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->declBus(c+4,0,"pass_count",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->declBus(c+5,0,"fail_count",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->pushPrefix("u_rvc_decoder", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+1,0,"compressed_instr_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 15,0);
    tracep->declBus(c+2,0,"program_cnt_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+13,0,"expanded_instr_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+17,0,"is_compressed_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+14,0,"is_valid_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+6,0,"opcode_low",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+7,0,"funct3",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+8,0,"funct2",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+9,0,"rd",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+9,0,"rs1",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+10,0,"rs2",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+11,0,"rd_s",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+12,0,"rs2_s",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 5,0);
    tracep->declBus(c+18,0,"imm6",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 5,0);
    tracep->declBus(c+19,0,"imm9",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 8,0);
    tracep->declBus(c+15,0,"imm12",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+16,0,"imm18",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 17,0);
    tracep->declBus(c+13,0,"expanded_instr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+14,0,"is_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+17,0,"is_compressed",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+20,0,"sign_ext_imm_addi16sp__Vstatic__imm12_val",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+21,0,"sign_ext_imm_j__Vstatic__imm21",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 20,0);
    tracep->declBus(c+22,0,"sign_ext_imm_b__Vstatic__imm13",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 12,0);
    tracep->popPrefix();
    tracep->popPrefix();
}

VL_ATTR_COLD void Vrvc_decoder_tb___024root__trace_init_sub__TOP__core_pkg__0(Vrvc_decoder_tb___024root* vlSelf, VerilatedFst* tracep) {
    if (false && vlSelf) {}  // Prevent unused
    Vrvc_decoder_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vrvc_decoder_tb___024root__trace_init_sub__TOP__core_pkg__0\n"); );
    // Init
    const int c = vlSymsp->__Vm_baseCode;
    // Body
    tracep->declBus(c+23,0,"XLEN",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->declBus(c+24,0,"REG_ADDR_W",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->declBus(c+23,0,"NUM_REGS",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->declBus(c+25,0,"REG_ADDR_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->declBus(c+26,0,"ALU_OP_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->declBus(c+27,0,"OPCODE_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->declBus(c+26,0,"FUNCT3_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->declBus(c+27,0,"FUNCT7_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->declBus(c+28,0,"DATA_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->declBus(c+29,0,"CSR_ADDR_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->declBus(c+30,0,"EXCEPTION_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->declBus(c+31,0,"CSR_MSTATUS_ADDR",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+32,0,"CSR_MEPC_ADDR",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+33,0,"CSR_MTVEC_ADDR",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
}

VL_ATTR_COLD void Vrvc_decoder_tb___024root__trace_init_top(Vrvc_decoder_tb___024root* vlSelf, VerilatedFst* tracep) {
    if (false && vlSelf) {}  // Prevent unused
    Vrvc_decoder_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vrvc_decoder_tb___024root__trace_init_top\n"); );
    // Body
    Vrvc_decoder_tb___024root__trace_init_sub__TOP__0(vlSelf, tracep);
}

VL_ATTR_COLD void Vrvc_decoder_tb___024root__trace_const_0(void* voidSelf, VerilatedFst::Buffer* bufp);
VL_ATTR_COLD void Vrvc_decoder_tb___024root__trace_full_0(void* voidSelf, VerilatedFst::Buffer* bufp);
void Vrvc_decoder_tb___024root__trace_chg_0(void* voidSelf, VerilatedFst::Buffer* bufp);
void Vrvc_decoder_tb___024root__trace_cleanup(void* voidSelf, VerilatedFst* /*unused*/);

VL_ATTR_COLD void Vrvc_decoder_tb___024root__trace_register(Vrvc_decoder_tb___024root* vlSelf, VerilatedFst* tracep) {
    if (false && vlSelf) {}  // Prevent unused
    Vrvc_decoder_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vrvc_decoder_tb___024root__trace_register\n"); );
    // Body
    tracep->addConstCb(&Vrvc_decoder_tb___024root__trace_const_0, 0U, vlSelf);
    tracep->addFullCb(&Vrvc_decoder_tb___024root__trace_full_0, 0U, vlSelf);
    tracep->addChgCb(&Vrvc_decoder_tb___024root__trace_chg_0, 0U, vlSelf);
    tracep->addCleanupCb(&Vrvc_decoder_tb___024root__trace_cleanup, vlSelf);
}

VL_ATTR_COLD void Vrvc_decoder_tb___024root__trace_const_0_sub_0(Vrvc_decoder_tb___024root* vlSelf, VerilatedFst::Buffer* bufp);

VL_ATTR_COLD void Vrvc_decoder_tb___024root__trace_const_0(void* voidSelf, VerilatedFst::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vrvc_decoder_tb___024root__trace_const_0\n"); );
    // Init
    Vrvc_decoder_tb___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vrvc_decoder_tb___024root*>(voidSelf);
    Vrvc_decoder_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    // Body
    Vrvc_decoder_tb___024root__trace_const_0_sub_0((&vlSymsp->TOP), bufp);
}

VL_ATTR_COLD void Vrvc_decoder_tb___024root__trace_const_0_sub_0(Vrvc_decoder_tb___024root* vlSelf, VerilatedFst::Buffer* bufp) {
    if (false && vlSelf) {}  // Prevent unused
    Vrvc_decoder_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vrvc_decoder_tb___024root__trace_const_0_sub_0\n"); );
    // Init
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode);
    // Body
    bufp->fullBit(oldp+17,(1U));
    bufp->fullCData(oldp+18,(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm6),6);
    bufp->fullSData(oldp+19,(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm9),9);
    bufp->fullSData(oldp+20,(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__sign_ext_imm_addi16sp__Vstatic__imm12_val),12);
    bufp->fullIData(oldp+21,(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__sign_ext_imm_j__Vstatic__imm21),21);
    bufp->fullSData(oldp+22,(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__sign_ext_imm_b__Vstatic__imm13),13);
    bufp->fullIData(oldp+23,(0x20U),32);
    bufp->fullIData(oldp+24,(5U),32);
    bufp->fullIData(oldp+25,(5U),32);
    bufp->fullIData(oldp+26,(3U),32);
    bufp->fullIData(oldp+27,(7U),32);
    bufp->fullIData(oldp+28,(0x20U),32);
    bufp->fullIData(oldp+29,(0xcU),32);
    bufp->fullIData(oldp+30,(6U),32);
    bufp->fullSData(oldp+31,(0x300U),12);
    bufp->fullSData(oldp+32,(0x341U),12);
    bufp->fullSData(oldp+33,(0x305U),12);
}

VL_ATTR_COLD void Vrvc_decoder_tb___024root__trace_full_0_sub_0(Vrvc_decoder_tb___024root* vlSelf, VerilatedFst::Buffer* bufp);

VL_ATTR_COLD void Vrvc_decoder_tb___024root__trace_full_0(void* voidSelf, VerilatedFst::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vrvc_decoder_tb___024root__trace_full_0\n"); );
    // Init
    Vrvc_decoder_tb___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vrvc_decoder_tb___024root*>(voidSelf);
    Vrvc_decoder_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    // Body
    Vrvc_decoder_tb___024root__trace_full_0_sub_0((&vlSymsp->TOP), bufp);
}

VL_ATTR_COLD void Vrvc_decoder_tb___024root__trace_full_0_sub_0(Vrvc_decoder_tb___024root* vlSelf, VerilatedFst::Buffer* bufp) {
    if (false && vlSelf) {}  // Prevent unused
    Vrvc_decoder_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vrvc_decoder_tb___024root__trace_full_0_sub_0\n"); );
    // Init
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode);
    // Body
    bufp->fullSData(oldp+1,(vlSelf->rvc_decoder_tb__DOT__compressed_instr),16);
    bufp->fullIData(oldp+2,(vlSelf->rvc_decoder_tb__DOT__program_cnt),32);
    bufp->fullIData(oldp+3,(vlSelf->rvc_decoder_tb__DOT__test_count),32);
    bufp->fullIData(oldp+4,(vlSelf->rvc_decoder_tb__DOT__pass_count),32);
    bufp->fullIData(oldp+5,(vlSelf->rvc_decoder_tb__DOT__fail_count),32);
    bufp->fullCData(oldp+6,((3U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))),2);
    bufp->fullCData(oldp+7,((7U & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                   >> 0xdU))),3);
    bufp->fullBit(oldp+8,((1U & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                 >> 5U))));
    bufp->fullCData(oldp+9,((0x1fU & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                      >> 7U))),5);
    bufp->fullCData(oldp+10,((0x1fU & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                       >> 2U))),5);
    bufp->fullCData(oldp+11,((8U | (7U & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                          >> 2U)))),5);
    bufp->fullCData(oldp+12,((8U | (7U & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                          >> 2U)))),6);
    bufp->fullIData(oldp+13,(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr),32);
    bufp->fullBit(oldp+14,(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid));
    bufp->fullSData(oldp+15,(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12),12);
    bufp->fullIData(oldp+16,(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm18),18);
}
