// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vrvc_decoder_tb.h for the primary calling header

#include "Vrvc_decoder_tb__pch.h"
#include "Vrvc_decoder_tb___024root.h"

VL_ATTR_COLD void Vrvc_decoder_tb___024root___eval_static__TOP(Vrvc_decoder_tb___024root* vlSelf);

VL_ATTR_COLD void Vrvc_decoder_tb___024root___eval_static(Vrvc_decoder_tb___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vrvc_decoder_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vrvc_decoder_tb___024root___eval_static\n"); );
    // Body
    Vrvc_decoder_tb___024root___eval_static__TOP(vlSelf);
    vlSelf->__Vm_traceActivity[2U] = 1U;
    vlSelf->__Vm_traceActivity[1U] = 1U;
    vlSelf->__Vm_traceActivity[0U] = 1U;
}

VL_ATTR_COLD void Vrvc_decoder_tb___024root___eval_static__TOP(Vrvc_decoder_tb___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vrvc_decoder_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vrvc_decoder_tb___024root___eval_static__TOP\n"); );
    // Body
    vlSelf->rvc_decoder_tb__DOT__test_count = 0U;
    vlSelf->rvc_decoder_tb__DOT__pass_count = 0U;
    vlSelf->rvc_decoder_tb__DOT__fail_count = 0U;
}

VL_ATTR_COLD void Vrvc_decoder_tb___024root___eval_final(Vrvc_decoder_tb___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vrvc_decoder_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vrvc_decoder_tb___024root___eval_final\n"); );
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vrvc_decoder_tb___024root___dump_triggers__stl(Vrvc_decoder_tb___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vrvc_decoder_tb___024root___eval_phase__stl(Vrvc_decoder_tb___024root* vlSelf);

VL_ATTR_COLD void Vrvc_decoder_tb___024root___eval_settle(Vrvc_decoder_tb___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vrvc_decoder_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vrvc_decoder_tb___024root___eval_settle\n"); );
    // Init
    IData/*31:0*/ __VstlIterCount;
    CData/*0:0*/ __VstlContinue;
    // Body
    __VstlIterCount = 0U;
    vlSelf->__VstlFirstIteration = 1U;
    __VstlContinue = 1U;
    while (__VstlContinue) {
        if (VL_UNLIKELY((0x64U < __VstlIterCount))) {
#ifdef VL_DEBUG
            Vrvc_decoder_tb___024root___dump_triggers__stl(vlSelf);
#endif
            VL_FATAL_MT("src/core/tb/rv32imc_tb.sv", 38, "", "Settle region did not converge.");
        }
        __VstlIterCount = ((IData)(1U) + __VstlIterCount);
        __VstlContinue = 0U;
        if (Vrvc_decoder_tb___024root___eval_phase__stl(vlSelf)) {
            __VstlContinue = 1U;
        }
        vlSelf->__VstlFirstIteration = 0U;
    }
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vrvc_decoder_tb___024root___dump_triggers__stl(Vrvc_decoder_tb___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vrvc_decoder_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vrvc_decoder_tb___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VstlTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VstlTriggered.word(0U))) {
        VL_DBG_MSGF("         'stl' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

void Vrvc_decoder_tb___024root___act_sequent__TOP__0(Vrvc_decoder_tb___024root* vlSelf);

VL_ATTR_COLD void Vrvc_decoder_tb___024root___eval_stl(Vrvc_decoder_tb___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vrvc_decoder_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vrvc_decoder_tb___024root___eval_stl\n"); );
    // Body
    if ((1ULL & vlSelf->__VstlTriggered.word(0U))) {
        Vrvc_decoder_tb___024root___act_sequent__TOP__0(vlSelf);
    }
}

VL_ATTR_COLD void Vrvc_decoder_tb___024root___eval_triggers__stl(Vrvc_decoder_tb___024root* vlSelf);

VL_ATTR_COLD bool Vrvc_decoder_tb___024root___eval_phase__stl(Vrvc_decoder_tb___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vrvc_decoder_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vrvc_decoder_tb___024root___eval_phase__stl\n"); );
    // Init
    CData/*0:0*/ __VstlExecute;
    // Body
    Vrvc_decoder_tb___024root___eval_triggers__stl(vlSelf);
    __VstlExecute = vlSelf->__VstlTriggered.any();
    if (__VstlExecute) {
        Vrvc_decoder_tb___024root___eval_stl(vlSelf);
    }
    return (__VstlExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vrvc_decoder_tb___024root___dump_triggers__act(Vrvc_decoder_tb___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vrvc_decoder_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vrvc_decoder_tb___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VactTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 0 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Vrvc_decoder_tb___024root___dump_triggers__nba(Vrvc_decoder_tb___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vrvc_decoder_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vrvc_decoder_tb___024root___dump_triggers__nba\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VnbaTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 0 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vrvc_decoder_tb___024root___ctor_var_reset(Vrvc_decoder_tb___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vrvc_decoder_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vrvc_decoder_tb___024root___ctor_var_reset\n"); );
    // Body
    vlSelf->rvc_decoder_tb__DOT__compressed_instr = VL_RAND_RESET_I(16);
    vlSelf->rvc_decoder_tb__DOT__program_cnt = VL_RAND_RESET_I(32);
    vlSelf->rvc_decoder_tb__DOT__test_count = 0;
    vlSelf->rvc_decoder_tb__DOT__pass_count = 0;
    vlSelf->rvc_decoder_tb__DOT__fail_count = 0;
    vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm6 = VL_RAND_RESET_I(6);
    vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm9 = VL_RAND_RESET_I(9);
    vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12 = VL_RAND_RESET_I(12);
    vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm18 = VL_RAND_RESET_I(18);
    vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr = VL_RAND_RESET_I(32);
    vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid = VL_RAND_RESET_I(1);
    vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__sign_ext_imm_addi16sp__Vstatic__imm12_val = VL_RAND_RESET_I(12);
    vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__sign_ext_imm_j__Vstatic__imm21 = VL_RAND_RESET_I(21);
    vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__sign_ext_imm_b__Vstatic__imm13 = VL_RAND_RESET_I(13);
    for (int __Vi0 = 0; __Vi0 < 3; ++__Vi0) {
        vlSelf->__Vm_traceActivity[__Vi0] = 0;
    }
}
