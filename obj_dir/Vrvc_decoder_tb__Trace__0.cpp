// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Tracing implementation internals
#include "verilated_fst_c.h"
#include "Vrvc_decoder_tb__Syms.h"


void Vrvc_decoder_tb___024root__trace_chg_0_sub_0(Vrvc_decoder_tb___024root* vlSelf, VerilatedFst::Buffer* bufp);

void Vrvc_decoder_tb___024root__trace_chg_0(void* voidSelf, VerilatedFst::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vrvc_decoder_tb___024root__trace_chg_0\n"); );
    // Init
    Vrvc_decoder_tb___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vrvc_decoder_tb___024root*>(voidSelf);
    Vrvc_decoder_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    if (VL_UNLIKELY(!vlSymsp->__Vm_activity)) return;
    // Body
    Vrvc_decoder_tb___024root__trace_chg_0_sub_0((&vlSymsp->TOP), bufp);
}

void Vrvc_decoder_tb___024root__trace_chg_0_sub_0(Vrvc_decoder_tb___024root* vlSelf, VerilatedFst::Buffer* bufp) {
    if (false && vlSelf) {}  // Prevent unused
    Vrvc_decoder_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vrvc_decoder_tb___024root__trace_chg_0_sub_0\n"); );
    // Init
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode + 1);
    // Body
    if (VL_UNLIKELY((vlSelf->__Vm_traceActivity[1U] 
                     | vlSelf->__Vm_traceActivity[2U]))) {
        bufp->chgSData(oldp+0,(vlSelf->rvc_decoder_tb__DOT__compressed_instr),16);
        bufp->chgIData(oldp+1,(vlSelf->rvc_decoder_tb__DOT__program_cnt),32);
        bufp->chgIData(oldp+2,(vlSelf->rvc_decoder_tb__DOT__test_count),32);
        bufp->chgIData(oldp+3,(vlSelf->rvc_decoder_tb__DOT__pass_count),32);
        bufp->chgIData(oldp+4,(vlSelf->rvc_decoder_tb__DOT__fail_count),32);
        bufp->chgCData(oldp+5,((3U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))),2);
        bufp->chgCData(oldp+6,((7U & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                      >> 0xdU))),3);
        bufp->chgBit(oldp+7,((1U & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                    >> 5U))));
        bufp->chgCData(oldp+8,((0x1fU & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                         >> 7U))),5);
        bufp->chgCData(oldp+9,((0x1fU & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                         >> 2U))),5);
        bufp->chgCData(oldp+10,((8U | (7U & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                             >> 2U)))),5);
        bufp->chgCData(oldp+11,((8U | (7U & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                             >> 2U)))),6);
    }
    bufp->chgIData(oldp+12,(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr),32);
    bufp->chgBit(oldp+13,(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid));
    bufp->chgSData(oldp+14,(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12),12);
    bufp->chgIData(oldp+15,(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm18),18);
}

void Vrvc_decoder_tb___024root__trace_cleanup(void* voidSelf, VerilatedFst* /*unused*/) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vrvc_decoder_tb___024root__trace_cleanup\n"); );
    // Init
    Vrvc_decoder_tb___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vrvc_decoder_tb___024root*>(voidSelf);
    Vrvc_decoder_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    // Body
    vlSymsp->__Vm_activity = false;
    vlSymsp->TOP.__Vm_traceActivity[0U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[1U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[2U] = 0U;
}
