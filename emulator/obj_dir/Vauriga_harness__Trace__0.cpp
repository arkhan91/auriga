// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Tracing implementation internals
#include "verilated_fst_c.h"
#include "Vauriga_harness__Syms.h"


void Vauriga_harness___024root__trace_chg_0_sub_0(Vauriga_harness___024root* vlSelf, VerilatedFst::Buffer* bufp);

void Vauriga_harness___024root__trace_chg_0(void* voidSelf, VerilatedFst::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root__trace_chg_0\n"); );
    // Init
    Vauriga_harness___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vauriga_harness___024root*>(voidSelf);
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    if (VL_UNLIKELY(!vlSymsp->__Vm_activity)) return;
    // Body
    Vauriga_harness___024root__trace_chg_0_sub_0((&vlSymsp->TOP), bufp);
}

void Vauriga_harness___024root__trace_chg_0_sub_0(Vauriga_harness___024root* vlSelf, VerilatedFst::Buffer* bufp) {
    if (false && vlSelf) {}  // Prevent unused
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root__trace_chg_0_sub_0\n"); );
    // Init
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode + 1);
    // Body
    if (VL_UNLIKELY(vlSelf->__Vm_traceActivity[0U])) {
        bufp->chgIData(oldp+0,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_alu__DOT__div_result),32);
        bufp->chgIData(oldp+1,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_alu__DOT__rem_result),32);
    }
    if (VL_UNLIKELY(vlSelf->__Vm_traceActivity[1U])) {
        bufp->chgBit(oldp+2,(vlSelf->auriga_harness__DOT__mock_inst_grnt));
        bufp->chgIData(oldp+3,(vlSelf->auriga_harness__DOT__mock_inst_data),32);
        bufp->chgBit(oldp+4,(vlSelf->auriga_harness__DOT__mock_inst_valid));
        bufp->chgBit(oldp+5,(vlSelf->auriga_harness__DOT__mock_data_mem_grnt));
        bufp->chgIData(oldp+6,(vlSelf->auriga_harness__DOT__mock_data_mem_rdata),32);
        bufp->chgIData(oldp+7,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__program_cnt_q),32);
        bufp->chgIData(oldp+8,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q),32);
        bufp->chgBit(oldp+9,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instr_valid_q));
        bufp->chgIData(oldp+10,(vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[0U]),32);
        bufp->chgIData(oldp+11,(vlSelf->auriga_harness__DOT__u_core__DOT__alu_result_mem),32);
        bufp->chgIData(oldp+12,(vlSelf->auriga_harness__DOT__u_core__DOT__alu_result_wb),32);
        bufp->chgIData(oldp+13,(((0x100U & vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U])
                                  ? ((0x80U & vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U])
                                      ? 0U : ((0x40U 
                                               & vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U])
                                               ? (0xffffU 
                                                  & vlSelf->auriga_harness__DOT__mock_data_mem_rdata)
                                               : (0xffU 
                                                  & vlSelf->auriga_harness__DOT__mock_data_mem_rdata)))
                                  : ((0x80U & vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U])
                                      ? ((0x40U & vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U])
                                          ? 0U : vlSelf->auriga_harness__DOT__mock_data_mem_rdata)
                                      : ((0x40U & vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U])
                                          ? (((- (IData)(
                                                         (1U 
                                                          & (vlSelf->auriga_harness__DOT__mock_data_mem_rdata 
                                                             >> 0xfU)))) 
                                              << 0x10U) 
                                             | (0xffffU 
                                                & vlSelf->auriga_harness__DOT__mock_data_mem_rdata))
                                          : (((- (IData)(
                                                         (1U 
                                                          & (vlSelf->auriga_harness__DOT__mock_data_mem_rdata 
                                                             >> 7U)))) 
                                              << 8U) 
                                             | (0xffU 
                                                & vlSelf->auriga_harness__DOT__mock_data_mem_rdata)))))),32);
        bufp->chgBit(oldp+14,((0U != (0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[1U] 
                                               >> 0x15U)))));
        bufp->chgBit(oldp+15,((0U != (0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[1U] 
                                               >> 0x15U)))));
        bufp->chgCData(oldp+16,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__priv_level_q),2);
        bufp->chgIData(oldp+17,(((3U == (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__priv_level_q))
                                  ? vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mtvec_q
                                  : vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__stvec_q)),32);
        bufp->chgCData(oldp+18,((vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                                 >> 0x1bU)),5);
        bufp->chgBit(oldp+19,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                                     >> 0x1aU))));
        bufp->chgCData(oldp+20,((0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                                          >> 0x15U))),5);
        bufp->chgBit(oldp+21,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                                     >> 0x14U))));
        bufp->chgCData(oldp+22,((0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                                          >> 0xfU))),5);
        bufp->chgBit(oldp+23,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                                     >> 0xeU))));
        bufp->chgCData(oldp+24,((7U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                                       >> 0xbU))),3);
        bufp->chgBit(oldp+25,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                                     >> 0xaU))));
        bufp->chgBit(oldp+26,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                                     >> 9U))));
        bufp->chgCData(oldp+27,((7U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                                       >> 6U))),3);
        bufp->chgBit(oldp+28,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                                     >> 5U))));
        bufp->chgBit(oldp+29,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                                     >> 4U))));
        bufp->chgBit(oldp+30,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                                     >> 3U))));
        bufp->chgCData(oldp+31,((7U & vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U])),3);
        bufp->chgBit(oldp+32,((vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[1U] 
                               >> 0x1fU)));
        bufp->chgCData(oldp+33,((3U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[1U] 
                                       >> 0x1dU))),2);
        bufp->chgCData(oldp+34,((3U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[1U] 
                                       >> 0x1bU))),2);
        bufp->chgBit(oldp+35,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[1U] 
                                     >> 0x1aU))));
        bufp->chgCData(oldp+36,((0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[1U] 
                                          >> 0x15U))),5);
        bufp->chgCData(oldp+37,((7U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[1U] 
                                       >> 0x12U))),3);
        bufp->chgSData(oldp+38,((0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[1U] 
                                           >> 6U))),12);
        bufp->chgIData(oldp+39,(((vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[1U] 
                                  << 0x1aU) | (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[0U] 
                                               >> 6U))),32);
        bufp->chgCData(oldp+40,((7U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[0U] 
                                       >> 3U))),3);
        bufp->chgBit(oldp+41,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[0U] 
                                     >> 2U))));
        bufp->chgBit(oldp+42,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[0U] 
                                     >> 1U))));
        bufp->chgBit(oldp+43,((1U & vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[0U])));
        bufp->chgCData(oldp+44,((vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U] 
                                 >> 0x1bU)),5);
        bufp->chgBit(oldp+45,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U] 
                                     >> 0x1aU))));
        bufp->chgCData(oldp+46,((0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U] 
                                          >> 0x15U))),5);
        bufp->chgBit(oldp+47,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U] 
                                     >> 0x14U))));
        bufp->chgCData(oldp+48,((0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U] 
                                          >> 0xfU))),5);
        bufp->chgBit(oldp+49,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U] 
                                     >> 0xeU))));
        bufp->chgCData(oldp+50,((7U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U] 
                                       >> 0xbU))),3);
        bufp->chgBit(oldp+51,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U] 
                                     >> 0xaU))));
        bufp->chgBit(oldp+52,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U] 
                                     >> 9U))));
        bufp->chgCData(oldp+53,((7U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U] 
                                       >> 6U))),3);
        bufp->chgBit(oldp+54,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U] 
                                     >> 5U))));
        bufp->chgBit(oldp+55,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U] 
                                     >> 4U))));
        bufp->chgBit(oldp+56,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U] 
                                     >> 3U))));
        bufp->chgCData(oldp+57,((7U & vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U])),3);
        bufp->chgBit(oldp+58,((vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[1U] 
                               >> 0x1fU)));
        bufp->chgCData(oldp+59,((3U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[1U] 
                                       >> 0x1dU))),2);
        bufp->chgCData(oldp+60,((3U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[1U] 
                                       >> 0x1bU))),2);
        bufp->chgBit(oldp+61,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[1U] 
                                     >> 0x1aU))));
        bufp->chgCData(oldp+62,((0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[1U] 
                                          >> 0x15U))),5);
        bufp->chgCData(oldp+63,((7U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[1U] 
                                       >> 0x12U))),3);
        bufp->chgSData(oldp+64,((0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[1U] 
                                           >> 6U))),12);
        bufp->chgIData(oldp+65,(((vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[1U] 
                                  << 0x1aU) | (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[0U] 
                                               >> 6U))),32);
        bufp->chgCData(oldp+66,((7U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[0U] 
                                       >> 3U))),3);
        bufp->chgBit(oldp+67,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[0U] 
                                     >> 2U))));
        bufp->chgBit(oldp+68,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[0U] 
                                     >> 1U))));
        bufp->chgBit(oldp+69,((1U & vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[0U])));
        bufp->chgBit(oldp+70,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mul_div_req_o));
        bufp->chgCData(oldp+71,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mul_div_op_o),3);
        bufp->chgBit(oldp+72,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mul_div_valid_o));
        bufp->chgCData(oldp+73,((0x7fU & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)),7);
        bufp->chgCData(oldp+74,((7U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q 
                                       >> 0xcU))),3);
        bufp->chgCData(oldp+75,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mul_op),3);
        bufp->chgIData(oldp+76,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__imm_full),32);
        bufp->chgBit(oldp+77,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__is_mul_div));
        bufp->chgBit(oldp+78,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__is_mul));
        bufp->chgBit(oldp+79,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__is_div));
        bufp->chgIData(oldp+80,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__Vstatic__imm),32);
        bufp->chgIData(oldp+81,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__unnamedblk1__DOT__i),32);
        bufp->chgIData(oldp+82,(((vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[3U] 
                                  << 0x1cU) | (vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[2U] 
                                               >> 4U))),32);
        bufp->chgQData(oldp+83,((0x1ffffffffULL & (
                                                   ((QData)((IData)(
                                                                    vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[2U])) 
                                                    << 0x1dU) 
                                                   | ((QData)((IData)(
                                                                      vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[1U])) 
                                                      >> 3U)))),33);
        bufp->chgBit(oldp+85,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[1U] 
                                     >> 2U))));
        bufp->chgBit(oldp+86,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[1U] 
                                     >> 1U))));
        bufp->chgBit(oldp+87,((1U & vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[1U])));
        bufp->chgIData(oldp+88,(((4U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_op_q))
                                  ? ((2U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_op_q))
                                      ? ((1U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_op_q))
                                          ? ((0U == vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q)
                                              ? vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q
                                              : VL_MODDIV_III(32, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q))
                                          : ((0U == vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q)
                                              ? vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q
                                              : VL_MODDIVS_III(32, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q)))
                                      : ((1U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_op_q))
                                          ? ((0U == vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q)
                                              ? 0xffffffffU
                                              : VL_DIV_III(32, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q))
                                          : ((0U == vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q)
                                              ? 0xffffffffU
                                              : VL_DIVS_III(32, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q))))
                                  : ((2U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_op_q))
                                      ? (IData)((vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_result_unsigned 
                                                 >> 0x20U))
                                      : ((1U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_op_q))
                                          ? (IData)(
                                                    (VL_MULS_QQQ(64, 
                                                                 VL_EXTENDS_QI(64,32, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q), 
                                                                 VL_EXTENDS_QI(64,32, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q)) 
                                                     >> 0x20U))
                                          : (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_result_unsigned))))),32);
        bufp->chgBit(oldp+89,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__valid_q));
        bufp->chgIData(oldp+90,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q),32);
        bufp->chgIData(oldp+91,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q),32);
        bufp->chgCData(oldp+92,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_op_q),3);
        bufp->chgQData(oldp+93,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_result_unsigned),64);
        bufp->chgQData(oldp+95,(VL_MULS_QQQ(64, VL_EXTENDS_QI(64,32, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q), 
                                            VL_EXTENDS_QI(64,32, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q))),64);
        bufp->chgIData(oldp+97,(((0U == vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q)
                                  ? 0xffffffffU : VL_DIVS_III(32, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q))),32);
        bufp->chgIData(oldp+98,(((0U == vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q)
                                  ? vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q
                                  : VL_MODDIVS_III(32, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q))),32);
        bufp->chgBit(oldp+99,((0U == vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q)));
        bufp->chgIData(oldp+100,(((0U == vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q)
                                   ? 0xffffffffU : 
                                  VL_DIV_III(32, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q))),32);
        bufp->chgIData(oldp+101,(((0U == vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q)
                                   ? vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q
                                   : VL_MODDIV_III(32, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q))),32);
        bufp->chgIData(oldp+102,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__program_counter_q),32);
        bufp->chgBit(oldp+103,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instr_req_q));
        bufp->chgCData(oldp+104,((0xffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__program_counter_q 
                                           >> 2U))),8);
        bufp->chgIData(oldp+105,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__unnamedblk1__DOT__i),32);
        bufp->chgIData(oldp+106,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_writeback__DOT__alu_result_q),32);
        bufp->chgIData(oldp+107,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_writeback__DOT__mem_read_data_q),32);
        bufp->chgIData(oldp+108,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_q),32);
        bufp->chgIData(oldp+109,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__misa_q),32);
        bufp->chgIData(oldp+110,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mie_q),32);
        bufp->chgIData(oldp+111,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mtvec_q),32);
        bufp->chgIData(oldp+112,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mscratch_q),32);
        bufp->chgIData(oldp+113,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mepc_q),32);
        bufp->chgIData(oldp+114,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mcause_q),32);
        bufp->chgIData(oldp+115,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mtval_q),32);
        bufp->chgIData(oldp+116,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mip_q),32);
        bufp->chgIData(oldp+117,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mip_d),32);
        bufp->chgQData(oldp+118,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mcycle_q),64);
        bufp->chgQData(oldp+120,((1ULL + vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mcycle_q)),64);
        bufp->chgQData(oldp+122,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__minstret_q),64);
        bufp->chgIData(oldp+124,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mhartid_q),32);
        bufp->chgIData(oldp+125,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sstatus_q),32);
        bufp->chgIData(oldp+126,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sie_q),32);
        bufp->chgIData(oldp+127,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__stvec_q),32);
        bufp->chgIData(oldp+128,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sscratch_q),32);
        bufp->chgIData(oldp+129,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sepc_q),32);
        bufp->chgIData(oldp+130,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__scause_q),32);
        bufp->chgIData(oldp+131,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__stval_q),32);
        bufp->chgIData(oldp+132,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sip_q),32);
        bufp->chgIData(oldp+133,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sip_d),32);
        bufp->chgIData(oldp+134,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__satp_q),32);
    }
    if (VL_UNLIKELY(vlSelf->__Vm_traceActivity[2U])) {
        bufp->chgIData(oldp+135,(vlSelf->auriga_harness__DOT__u_core__DOT__rs1_data),32);
        bufp->chgIData(oldp+136,(vlSelf->auriga_harness__DOT__u_core__DOT__rs2_data),32);
        bufp->chgIData(oldp+137,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__rs1_data),32);
        bufp->chgIData(oldp+138,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__rs2_data),32);
    }
    if (VL_UNLIKELY(vlSelf->__Vm_traceActivity[3U])) {
        bufp->chgBit(oldp+139,(vlSelf->auriga_harness__DOT__u_core__DOT__stall_comb));
        bufp->chgBit(oldp+140,(vlSelf->auriga_harness__DOT__u_core__DOT__stall_r));
        bufp->chgCData(oldp+141,(vlSelf->auriga_harness__DOT__u_core__DOT__forward_a),2);
        bufp->chgCData(oldp+142,(vlSelf->auriga_harness__DOT__u_core__DOT__forward_b),2);
        bufp->chgIData(oldp+143,(vlSelf->auriga_harness__DOT__u_core__DOT__forward_data_a),32);
        bufp->chgIData(oldp+144,(vlSelf->auriga_harness__DOT__u_core__DOT__forward_data_b),32);
        bufp->chgBit(oldp+145,(vlSelf->auriga_harness__DOT__u_core__DOT__csr_en));
        bufp->chgCData(oldp+146,((7U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                        >> 0x12U))),3);
        bufp->chgSData(oldp+147,((0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                            >> 6U))),12);
        bufp->chgIData(oldp+148,(vlSelf->auriga_harness__DOT__u_core__DOT__csr_rdata),32);
        bufp->chgBit(oldp+149,(vlSelf->auriga_harness__DOT__u_core__DOT__csr_valid));
        bufp->chgBit(oldp+150,(vlSelf->auriga_harness__DOT__u_core__DOT__exception));
        bufp->chgCData(oldp+151,(vlSelf->auriga_harness__DOT__u_core__DOT__exc_cause),5);
        bufp->chgBit(oldp+152,(vlSelf->auriga_harness__DOT__u_core__DOT__mret));
        bufp->chgBit(oldp+153,(vlSelf->auriga_harness__DOT__u_core__DOT__sret));
        bufp->chgCData(oldp+154,((vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] 
                                  >> 0x1bU)),5);
        bufp->chgBit(oldp+155,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] 
                                      >> 0x1aU))));
        bufp->chgCData(oldp+156,((0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] 
                                           >> 0x15U))),5);
        bufp->chgBit(oldp+157,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] 
                                      >> 0x14U))));
        bufp->chgCData(oldp+158,((0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] 
                                           >> 0xfU))),5);
        bufp->chgBit(oldp+159,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] 
                                      >> 0xeU))));
        bufp->chgCData(oldp+160,((7U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] 
                                        >> 0xbU))),3);
        bufp->chgBit(oldp+161,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] 
                                      >> 0xaU))));
        bufp->chgBit(oldp+162,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] 
                                      >> 9U))));
        bufp->chgCData(oldp+163,((7U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] 
                                        >> 6U))),3);
        bufp->chgBit(oldp+164,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] 
                                      >> 5U))));
        bufp->chgBit(oldp+165,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] 
                                      >> 4U))));
        bufp->chgBit(oldp+166,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] 
                                      >> 3U))));
        bufp->chgCData(oldp+167,((7U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U])),3);
        bufp->chgBit(oldp+168,((vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                >> 0x1fU)));
        bufp->chgCData(oldp+169,((3U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                        >> 0x1dU))),2);
        bufp->chgCData(oldp+170,((3U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                        >> 0x1bU))),2);
        bufp->chgBit(oldp+171,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                      >> 0x1aU))));
        bufp->chgCData(oldp+172,((0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                           >> 0x15U))),5);
        bufp->chgIData(oldp+173,(((vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                   << 0x1aU) | (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[0U] 
                                                >> 6U))),32);
        bufp->chgCData(oldp+174,((7U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[0U] 
                                        >> 3U))),3);
        bufp->chgBit(oldp+175,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[0U] 
                                      >> 2U))));
        bufp->chgBit(oldp+176,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[0U] 
                                      >> 1U))));
        bufp->chgBit(oldp+177,((1U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[0U])));
        bufp->chgCData(oldp+178,((vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[2U] 
                                  >> 0x1bU)),5);
        bufp->chgBit(oldp+179,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[2U] 
                                      >> 0x1aU))));
        bufp->chgCData(oldp+180,((0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[2U] 
                                           >> 0x15U))),5);
        bufp->chgBit(oldp+181,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[2U] 
                                      >> 0x14U))));
        bufp->chgCData(oldp+182,((0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[2U] 
                                           >> 0xfU))),5);
        bufp->chgBit(oldp+183,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[2U] 
                                      >> 0xeU))));
        bufp->chgCData(oldp+184,((7U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[2U] 
                                        >> 0xbU))),3);
        bufp->chgBit(oldp+185,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[2U] 
                                      >> 0xaU))));
        bufp->chgBit(oldp+186,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[2U] 
                                      >> 9U))));
        bufp->chgCData(oldp+187,((7U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[2U] 
                                        >> 6U))),3);
        bufp->chgBit(oldp+188,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[2U] 
                                      >> 5U))));
        bufp->chgBit(oldp+189,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[2U] 
                                      >> 4U))));
        bufp->chgBit(oldp+190,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[2U] 
                                      >> 3U))));
        bufp->chgCData(oldp+191,((7U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[2U])),3);
        bufp->chgBit(oldp+192,((vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[1U] 
                                >> 0x1fU)));
        bufp->chgCData(oldp+193,((3U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[1U] 
                                        >> 0x1dU))),2);
        bufp->chgCData(oldp+194,((3U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[1U] 
                                        >> 0x1bU))),2);
        bufp->chgBit(oldp+195,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[1U] 
                                      >> 0x1aU))));
        bufp->chgCData(oldp+196,((0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[1U] 
                                           >> 0x15U))),5);
        bufp->chgCData(oldp+197,((7U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[1U] 
                                        >> 0x12U))),3);
        bufp->chgSData(oldp+198,((0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[1U] 
                                            >> 6U))),12);
        bufp->chgIData(oldp+199,(((vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[1U] 
                                   << 0x1aU) | (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                                                >> 6U))),32);
        bufp->chgCData(oldp+200,((7U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                                        >> 3U))),3);
        bufp->chgBit(oldp+201,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                                      >> 2U))));
        bufp->chgBit(oldp+202,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                                      >> 1U))));
        bufp->chgBit(oldp+203,((1U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U])));
        bufp->chgCData(oldp+204,((7U & ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__alu_ctrl) 
                                        >> 2U))),3);
        bufp->chgBit(oldp+205,((1U & ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__alu_ctrl) 
                                      >> 1U))));
        bufp->chgBit(oldp+206,((1U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__alu_ctrl))));
        bufp->chgCData(oldp+207,((7U & ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mem_ctrl) 
                                        >> 3U))),3);
        bufp->chgBit(oldp+208,((1U & ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mem_ctrl) 
                                      >> 2U))));
        bufp->chgBit(oldp+209,((1U & ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mem_ctrl) 
                                      >> 1U))));
        bufp->chgBit(oldp+210,((1U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mem_ctrl))));
        bufp->chgCData(oldp+211,((7U & ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__branch_ctrl) 
                                        >> 1U))),3);
        bufp->chgBit(oldp+212,((1U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__branch_ctrl))));
        bufp->chgCData(oldp+213,((3U & ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl) 
                                        >> 8U))),2);
        bufp->chgCData(oldp+214,((3U & ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl) 
                                        >> 6U))),2);
        bufp->chgBit(oldp+215,((1U & ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl) 
                                      >> 5U))));
        bufp->chgCData(oldp+216,((0x1fU & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl))),5);
        bufp->chgCData(oldp+217,((0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__regfile_addr 
                                           >> 0xdU))),5);
        bufp->chgBit(oldp+218,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__regfile_addr 
                                      >> 0xcU))));
        bufp->chgCData(oldp+219,((0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__regfile_addr 
                                           >> 7U))),5);
        bufp->chgBit(oldp+220,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__regfile_addr 
                                      >> 6U))));
        bufp->chgCData(oldp+221,((0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__regfile_addr 
                                           >> 1U))),5);
        bufp->chgBit(oldp+222,((1U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__regfile_addr)));
        bufp->chgIData(oldp+223,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[0]),32);
        bufp->chgIData(oldp+224,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[1]),32);
        bufp->chgIData(oldp+225,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[2]),32);
        bufp->chgIData(oldp+226,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[3]),32);
        bufp->chgIData(oldp+227,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[4]),32);
        bufp->chgIData(oldp+228,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[5]),32);
        bufp->chgIData(oldp+229,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[6]),32);
        bufp->chgIData(oldp+230,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[7]),32);
        bufp->chgIData(oldp+231,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[8]),32);
        bufp->chgIData(oldp+232,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[9]),32);
        bufp->chgIData(oldp+233,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[10]),32);
        bufp->chgIData(oldp+234,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[11]),32);
        bufp->chgIData(oldp+235,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[12]),32);
        bufp->chgIData(oldp+236,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[13]),32);
        bufp->chgIData(oldp+237,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[14]),32);
        bufp->chgIData(oldp+238,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[15]),32);
        bufp->chgIData(oldp+239,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[16]),32);
        bufp->chgIData(oldp+240,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[17]),32);
        bufp->chgIData(oldp+241,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[18]),32);
        bufp->chgIData(oldp+242,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[19]),32);
        bufp->chgIData(oldp+243,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[20]),32);
        bufp->chgIData(oldp+244,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[21]),32);
        bufp->chgIData(oldp+245,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[22]),32);
        bufp->chgIData(oldp+246,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[23]),32);
        bufp->chgIData(oldp+247,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[24]),32);
        bufp->chgIData(oldp+248,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[25]),32);
        bufp->chgIData(oldp+249,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[26]),32);
        bufp->chgIData(oldp+250,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[27]),32);
        bufp->chgIData(oldp+251,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[28]),32);
        bufp->chgIData(oldp+252,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[29]),32);
        bufp->chgIData(oldp+253,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[30]),32);
        bufp->chgIData(oldp+254,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[31]),32);
        bufp->chgIData(oldp+255,(((vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__alu_result_d[3U] 
                                   << 0x1cU) | (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__alu_result_d[2U] 
                                                >> 4U))),32);
        bufp->chgQData(oldp+256,((0x1ffffffffULL & 
                                  (((QData)((IData)(
                                                    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__alu_result_d[2U])) 
                                    << 0x1dU) | ((QData)((IData)(
                                                                 vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__alu_result_d[1U])) 
                                                 >> 3U)))),33);
        bufp->chgBit(oldp+258,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__alu_result_d[1U] 
                                      >> 2U))));
        bufp->chgBit(oldp+259,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__alu_result_d[1U] 
                                      >> 1U))));
        bufp->chgBit(oldp+260,((1U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__alu_result_d[1U])));
        bufp->chgIData(oldp+261,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__alu_result_d[0U]),32);
        bufp->chgBit(oldp+262,((0U != (7U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                             >> 0x12U)))));
        bufp->chgBit(oldp+263,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__is_ecall));
        bufp->chgBit(oldp+264,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__is_ebreak));
        bufp->chgBit(oldp+265,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__is_mret));
        bufp->chgBit(oldp+266,((IData)((0x4080U == 
                                        (0x1fffc0U 
                                         & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])))));
        bufp->chgIData(oldp+267,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_alu__DOT__alu_out),32);
        bufp->chgQData(oldp+268,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_alu__DOT__adder_result),33);
        bufp->chgBit(oldp+270,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_alu__DOT__branch_taken));
        bufp->chgBit(oldp+271,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT____Vcellinp__u_mul_div_unit__valid_i));
        bufp->chgIData(oldp+272,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[0]),32);
        bufp->chgIData(oldp+273,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[1]),32);
        bufp->chgIData(oldp+274,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[2]),32);
        bufp->chgIData(oldp+275,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[3]),32);
        bufp->chgIData(oldp+276,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[4]),32);
        bufp->chgIData(oldp+277,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[5]),32);
        bufp->chgIData(oldp+278,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[6]),32);
        bufp->chgIData(oldp+279,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[7]),32);
        bufp->chgIData(oldp+280,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[8]),32);
        bufp->chgIData(oldp+281,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[9]),32);
        bufp->chgIData(oldp+282,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[10]),32);
        bufp->chgIData(oldp+283,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[11]),32);
        bufp->chgIData(oldp+284,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[12]),32);
        bufp->chgIData(oldp+285,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[13]),32);
        bufp->chgIData(oldp+286,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[14]),32);
        bufp->chgIData(oldp+287,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[15]),32);
        bufp->chgIData(oldp+288,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[16]),32);
        bufp->chgIData(oldp+289,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[17]),32);
        bufp->chgIData(oldp+290,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[18]),32);
        bufp->chgIData(oldp+291,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[19]),32);
        bufp->chgIData(oldp+292,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[20]),32);
        bufp->chgIData(oldp+293,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[21]),32);
        bufp->chgIData(oldp+294,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[22]),32);
        bufp->chgIData(oldp+295,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[23]),32);
        bufp->chgIData(oldp+296,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[24]),32);
        bufp->chgIData(oldp+297,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[25]),32);
        bufp->chgIData(oldp+298,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[26]),32);
        bufp->chgIData(oldp+299,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[27]),32);
        bufp->chgIData(oldp+300,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[28]),32);
        bufp->chgIData(oldp+301,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[29]),32);
        bufp->chgIData(oldp+302,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[30]),32);
        bufp->chgIData(oldp+303,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[31]),32);
        bufp->chgIData(oldp+304,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d),32);
        bufp->chgIData(oldp+305,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__misa_d),32);
        bufp->chgIData(oldp+306,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mie_d),32);
        bufp->chgIData(oldp+307,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mtvec_d),32);
        bufp->chgIData(oldp+308,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mscratch_d),32);
        bufp->chgIData(oldp+309,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mepc_d),32);
        bufp->chgIData(oldp+310,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mcause_d),32);
        bufp->chgIData(oldp+311,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mtval_d),32);
        bufp->chgIData(oldp+312,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sstatus_d),32);
        bufp->chgIData(oldp+313,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sie_d),32);
        bufp->chgIData(oldp+314,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__stvec_d),32);
        bufp->chgIData(oldp+315,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sscratch_d),32);
        bufp->chgIData(oldp+316,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sepc_d),32);
        bufp->chgIData(oldp+317,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__scause_d),32);
        bufp->chgIData(oldp+318,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__stval_d),32);
        bufp->chgIData(oldp+319,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__satp_d),32);
        bufp->chgCData(oldp+320,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__priv_level_d),2);
        bufp->chgBit(oldp+321,(vlSelf->auriga_harness__DOT__u_core__DOT__u_hazard_detection__DOT__hazard_exe));
    }
    if (VL_UNLIKELY(vlSelf->__Vm_traceActivity[4U])) {
        bufp->chgIData(oldp+322,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__program_counter_d),32);
        bufp->chgIData(oldp+323,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_d),32);
        bufp->chgBit(oldp+324,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instr_req_d));
        bufp->chgBit(oldp+325,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instr_valid_d));
        bufp->chgBit(oldp+326,((1U & ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__u_BranchPredictionUnit__DOT__state) 
                                      >> 1U))));
        bufp->chgCData(oldp+327,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__u_BranchPredictionUnit__DOT__state),2);
    }
    if (VL_UNLIKELY(vlSelf->__Vm_traceActivity[5U])) {
        bufp->chgIData(oldp+328,(vlSelf->auriga_harness__DOT__u_core__DOT__operands_dec[2U]),32);
        bufp->chgIData(oldp+329,(vlSelf->auriga_harness__DOT__u_core__DOT__operands_dec[1U]),32);
        bufp->chgIData(oldp+330,(vlSelf->auriga_harness__DOT__u_core__DOT__operands_dec[0U]),32);
    }
    bufp->chgBit(oldp+331,(vlSelf->clk_i));
    bufp->chgBit(oldp+332,(vlSelf->arst_ni));
    bufp->chgBit(oldp+333,(vlSelf->inst_req_o));
    bufp->chgBit(oldp+334,(vlSelf->inst_grnt_i));
    bufp->chgIData(oldp+335,(vlSelf->inst_addr_o),32);
    bufp->chgIData(oldp+336,(vlSelf->inst_data_i),32);
    bufp->chgBit(oldp+337,(vlSelf->inst_valid_i));
    bufp->chgBit(oldp+338,(vlSelf->data_mem_req_o));
    bufp->chgBit(oldp+339,(vlSelf->data_mem_grnt_i));
    bufp->chgIData(oldp+340,(vlSelf->data_mem_addr_o),32);
    bufp->chgIData(oldp+341,(vlSelf->data_mem_rdata_i),32);
    bufp->chgIData(oldp+342,(vlSelf->data_mem_wdata_o),32);
    bufp->chgBit(oldp+343,(vlSelf->data_mem_valid_o));
    bufp->chgBit(oldp+344,(vlSelf->data_mem_ren_o));
    bufp->chgBit(oldp+345,(vlSelf->data_mem_wen_o));
    bufp->chgBit(oldp+346,(((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT____Vcellinp__u_mul_div_unit__valid_i) 
                            | (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__valid_q))));
    bufp->chgIData(oldp+347,(((2U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__u_BranchPredictionUnit__DOT__state))
                               ? 0U : ((IData)(4U) 
                                       + vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__program_counter_q))),32);
    bufp->chgIData(oldp+348,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__u_BranchPredictionUnit__DOT__unnamedblk1__DOT__i),32);
}

void Vauriga_harness___024root__trace_cleanup(void* voidSelf, VerilatedFst* /*unused*/) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root__trace_cleanup\n"); );
    // Init
    Vauriga_harness___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vauriga_harness___024root*>(voidSelf);
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    // Body
    vlSymsp->__Vm_activity = false;
    vlSymsp->TOP.__Vm_traceActivity[0U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[1U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[2U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[3U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[4U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[5U] = 0U;
}
