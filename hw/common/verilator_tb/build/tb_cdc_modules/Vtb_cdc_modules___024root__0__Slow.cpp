// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_cdc_modules.h for the primary calling header

#include "Vtb_cdc_modules__pch.h"

void Vtb_cdc_modules___024root___timing_ready(Vtb_cdc_modules___024root* vlSelf);

VL_ATTR_COLD void Vtb_cdc_modules___024root___eval_static(Vtb_cdc_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root___eval_static\n"); );
    Vtb_cdc_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    {
        // Inlined CFunc: _eval_static__TOP
        vlSelfRef.tb_cdc_modules__DOT__wclk = 0U;
        vlSelfRef.tb_cdc_modules__DOT__rclk = 0U;
        vlSelfRef.tb_cdc_modules__DOT__warst_n = 0U;
        vlSelfRef.tb_cdc_modules__DOT__rarst_n = 0U;
        vlSelfRef.tb_cdc_modules__DOT__write_pointer = 0U;
        vlSelfRef.tb_cdc_modules__DOT__pulse_src = 0U;
        vlSelfRef.tb_cdc_modules__DOT__pulse_count = 0U;
        vlSelfRef.tb_cdc_modules__DOT__req_src = 0U;
        vlSelfRef.tb_cdc_modules__DOT__data_src = 0U;
        vlSelfRef.tb_cdc_modules__DOT__resp_dst = 0U;
        vlSelfRef.tb_cdc_modules__DOT__data_valid_src = 0U;
        vlSelfRef.tb_cdc_modules__DOT__stable_data_src = 0U;
        vlSelfRef.tb_cdc_modules__DOT__stable_data_seen = 0U;
        vlSelfRef.tb_cdc_modules__DOT__stable_data_observed = 0U;
    }
    vlSelfRef.__Vm_traceActivity[1U] = 1U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_modules__DOT__rclk__0 = 0U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_modules__DOT__wclk__0 = 0U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_modules__DOT__rarst_n__0 = 0U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_modules__DOT__warst_n__0 = 0U;
    Vtb_cdc_modules___024root___timing_ready(vlSelf);
    do {
        vlSelfRef.__VactTriggeredAcc[vlSelfRef.__Vi] 
            = vlSelfRef.__VactTriggered[vlSelfRef.__Vi];
        vlSelfRef.__Vi = ((IData)(1U) + vlSelfRef.__Vi);
    } while ((0U >= vlSelfRef.__Vi));
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cdc_modules___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD bool Vtb_cdc_modules___024root___eval_stl(Vtb_cdc_modules___024root* vlSelf, CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root___eval_stl\n"); );
    Vtb_cdc_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VstlTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VstlTriggered[0U]) 
                                     | (IData)((IData)(firstIteration)));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_cdc_modules___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
    }
#endif
    return (0U);
}

VL_ATTR_COLD void Vtb_cdc_modules___024root___eval_dump_triggers__stl(Vtb_cdc_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root___eval_dump_triggers__stl\n"); );
    Vtb_cdc_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_cdc_modules___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cdc_modules___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_cdc_modules___024root___eval_dump_triggers__ico(Vtb_cdc_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root___eval_dump_triggers__ico\n"); );
    Vtb_cdc_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_cdc_modules___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cdc_modules___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_cdc_modules___024root___eval_dump_triggers__act(Vtb_cdc_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root___eval_dump_triggers__act\n"); );
    Vtb_cdc_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_cdc_modules___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
#endif
}

VL_ATTR_COLD void Vtb_cdc_modules___024root___eval_dump_triggers__nba(Vtb_cdc_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root___eval_dump_triggers__nba\n"); );
    Vtb_cdc_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_cdc_modules___024root___dump_triggers__act(vlSelfRef.__VnbaTriggered, "nba"s);
#endif
}

VL_ATTR_COLD void Vtb_cdc_modules___024root___eval_dump_triggers__obs(Vtb_cdc_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root___eval_dump_triggers__obs\n"); );
    Vtb_cdc_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vtb_cdc_modules___024root___eval_dump_triggers__react(Vtb_cdc_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root___eval_dump_triggers__react\n"); );
    Vtb_cdc_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vtb_cdc_modules___024root___eval_final(Vtb_cdc_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root___eval_final\n"); );
    Vtb_cdc_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD bool Vtb_cdc_modules___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cdc_modules___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_cdc_modules___024root___trigger_anySet__stl(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD bool Vtb_cdc_modules___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root___trigger_anySet__stl\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        if (in[n]) {
            return (1U);
        }
        n = ((IData)(1U) + n);
    } while ((1U > n));
    return (0U);
}

bool Vtb_cdc_modules___024root___trigger_anySet__ico(const VlUnpacked<QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cdc_modules___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root___dump_triggers__ico\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_cdc_modules___024root___trigger_anySet__ico(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'ico' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

bool Vtb_cdc_modules___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cdc_modules___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_cdc_modules___024root___trigger_anySet__act(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: @(posedge tb_cdc_modules.rclk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 1U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 1 is active: @(posedge tb_cdc_modules.wclk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 2U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 2 is active: @(negedge tb_cdc_modules.rarst_n)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 3U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 3 is active: @(negedge tb_cdc_modules.warst_n)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 4U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 4 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
    if ((1U & (IData)((triggers[0U] >> 5U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 5 is active: @(negedge tb_cdc_modules.wclk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 6U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 6 is active: @(negedge tb_cdc_modules.rclk)\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_cdc_modules___024root___ctor_var_reset(Vtb_cdc_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root___ctor_var_reset\n"); );
    Vtb_cdc_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    const uint64_t __VscopeHash = VL_MURMUR64_HASH(vlSelf->vlNamep);
    vlSelf->tb_cdc_modules__DOT__u_data_stable__DOT__data_captured_q = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 6977925198380481207ull);
    vlSelf->tb_cdc_modules__DOT__u_data_stable__DOT__data_valid_level_q = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11534481608105723522ull);
    vlSelf->tb_cdc_modules__DOT__u_data_stable__DOT__valid_sync_q = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 17104992246147416150ull);
    vlSelf->tb_cdc_modules__DOT__u_data_stable__DOT__data_stable_q = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 17776215356000228792ull);
    vlSelf->tb_cdc_modules__DOT__u_data_stable__DOT__stab_count_q = VL_SCOPED_RAND_RESET_I(3, __VscopeHash, 13691431981013976782ull);
    vlSelf->tb_cdc_modules__DOT__u_handshake__DOT__req_sync_q = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 9566225835857827718ull);
    vlSelf->tb_cdc_modules__DOT__u_handshake__DOT__resp_sync_q = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 16448819758189305189ull);
    vlSelf->tb_cdc_modules__DOT__u_handshake__DOT__data_stable_q = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 9083368009475166906ull);
    vlSelf->tb_cdc_modules__DOT__u_pulse_sync__DOT__pulse_level_q = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10868353584819661481ull);
    vlSelf->tb_cdc_modules__DOT__u_pulse_sync__DOT__pulse_hold_count_q = VL_SCOPED_RAND_RESET_I(3, __VscopeHash, 2614431273983851318ull);
    vlSelf->tb_cdc_modules__DOT__u_pulse_sync__DOT__sync_chain_q = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 2201294047277240431ull);
    vlSelf->tb_cdc_modules__DOT__u_pulse_sync__DOT__pulse_prev_q = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 40309517438062249ull);
    for (int __Vi0 = 0; __Vi0 < 2; ++__Vi0) {
        vlSelf->tb_cdc_modules__DOT__u_gray_ptr__DOT__wptr_gray_sync[__Vi0] = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 10309299009503927914ull);
    }
    vlSelf->tb_cdc_modules__DOT__u_gray_ptr__DOT__rptr_binary = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 8251690778859928313ull);
    vlSelf->tb_cdc_modules__DOT__u_gray_ptr__DOT__rptr_gray = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 9053509101423775894ull);
    for (int __Vi0 = 0; __Vi0 < 2; ++__Vi0) {
        vlSelf->tb_cdc_modules__DOT__u_gray_ptr__DOT__rptr_gray_sync[__Vi0] = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 11279377083554574084ull);
    }
    vlSelf->__Vdly__tb_cdc_modules__DOT__u_data_stable__DOT__valid_sync_q = 0;
    vlSelf->__Vdly__tb_cdc_modules__DOT__u_data_stable__DOT__stab_count_q = 0;
    vlSelf->__Vdly__tb_cdc_modules__DOT__u_pulse_sync__DOT__sync_chain_q = 0;
    vlSelf->__Vdly__tb_cdc_modules__DOT__u_handshake__DOT__resp_sync_q = 0;
    vlSelf->__Vdly__tb_cdc_modules__DOT__u_pulse_sync__DOT__pulse_level_q = 0;
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VstlTriggered[__Vi0] = 0;
    }
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VicoTriggered[__Vi0] = 0;
    }
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VactTriggered[__Vi0] = 0;
    }
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VactTriggeredAcc[__Vi0] = 0;
    }
    vlSelf->__Vtrigprevexpr___TOP__tb_cdc_modules__DOT__rclk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_cdc_modules__DOT__wclk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_cdc_modules__DOT__rarst_n__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_cdc_modules__DOT__warst_n__0 = 0;
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VnbaTriggered[__Vi0] = 0;
    }
    vlSelf->__Vi = 0;
    for (int __Vi0 = 0; __Vi0 < 8; ++__Vi0) {
        vlSelf->__Vm_traceActivity[__Vi0] = 0;
    }
}
