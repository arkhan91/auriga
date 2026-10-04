// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_async_ff.h for the primary calling header

#include "Vtb_async_ff__pch.h"

void Vtb_async_ff___024root___timing_ready(Vtb_async_ff___024root* vlSelf);

VL_ATTR_COLD void Vtb_async_ff___024root___eval_static(Vtb_async_ff___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_async_ff___024root___eval_static\n"); );
    Vtb_async_ff__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    {
        // Inlined CFunc: _eval_static__TOP
        vlSelfRef.tb_async_ff__DOT__wclk = 0U;
        vlSelfRef.tb_async_ff__DOT__rclk = 0U;
        vlSelfRef.tb_async_ff__DOT__warst_n = 0U;
        vlSelfRef.tb_async_ff__DOT__rarst_n = 0U;
        vlSelfRef.tb_async_ff__DOT__stream_in = 0U;
    }
    vlSelfRef.__Vtrigprevexpr___TOP__tb_async_ff__DOT__warst_n__0 = 0U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_async_ff__DOT__wclk__0 = 0U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_async_ff__DOT__rarst_n__0 = 0U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_async_ff__DOT__rclk__0 = 0U;
    Vtb_async_ff___024root___timing_ready(vlSelf);
    do {
        vlSelfRef.__VactTriggeredAcc[vlSelfRef.__Vi] 
            = vlSelfRef.__VactTriggered[vlSelfRef.__Vi];
        vlSelfRef.__Vi = ((IData)(1U) + vlSelfRef.__Vi);
    } while ((0U >= vlSelfRef.__Vi));
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_async_ff___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD bool Vtb_async_ff___024root___eval_stl(Vtb_async_ff___024root* vlSelf, CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_async_ff___024root___eval_stl\n"); );
    Vtb_async_ff__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VstlTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VstlTriggered[0U]) 
                                     | (IData)((IData)(firstIteration)));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_async_ff___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
    }
#endif
    return (0U);
}

VL_ATTR_COLD void Vtb_async_ff___024root___eval_dump_triggers__stl(Vtb_async_ff___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_async_ff___024root___eval_dump_triggers__stl\n"); );
    Vtb_async_ff__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_async_ff___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_async_ff___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_async_ff___024root___eval_dump_triggers__ico(Vtb_async_ff___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_async_ff___024root___eval_dump_triggers__ico\n"); );
    Vtb_async_ff__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_async_ff___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_async_ff___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_async_ff___024root___eval_dump_triggers__act(Vtb_async_ff___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_async_ff___024root___eval_dump_triggers__act\n"); );
    Vtb_async_ff__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_async_ff___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
#endif
}

VL_ATTR_COLD void Vtb_async_ff___024root___eval_dump_triggers__nba(Vtb_async_ff___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_async_ff___024root___eval_dump_triggers__nba\n"); );
    Vtb_async_ff__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_async_ff___024root___dump_triggers__act(vlSelfRef.__VnbaTriggered, "nba"s);
#endif
}

VL_ATTR_COLD void Vtb_async_ff___024root___eval_dump_triggers__obs(Vtb_async_ff___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_async_ff___024root___eval_dump_triggers__obs\n"); );
    Vtb_async_ff__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vtb_async_ff___024root___eval_dump_triggers__react(Vtb_async_ff___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_async_ff___024root___eval_dump_triggers__react\n"); );
    Vtb_async_ff__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vtb_async_ff___024root___eval_final(Vtb_async_ff___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_async_ff___024root___eval_final\n"); );
    Vtb_async_ff__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD bool Vtb_async_ff___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_async_ff___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_async_ff___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_async_ff___024root___trigger_anySet__stl(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD bool Vtb_async_ff___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_async_ff___024root___trigger_anySet__stl\n"); );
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

bool Vtb_async_ff___024root___trigger_anySet__ico(const VlUnpacked<QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_async_ff___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_async_ff___024root___dump_triggers__ico\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_async_ff___024root___trigger_anySet__ico(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'ico' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

bool Vtb_async_ff___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_async_ff___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_async_ff___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_async_ff___024root___trigger_anySet__act(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: @(negedge tb_async_ff.warst_n)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 1U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 1 is active: @(posedge tb_async_ff.wclk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 2U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 2 is active: @(negedge tb_async_ff.rarst_n)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 3U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 3 is active: @(posedge tb_async_ff.rclk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 4U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 4 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_async_ff___024root___ctor_var_reset(Vtb_async_ff___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_async_ff___024root___ctor_var_reset\n"); );
    Vtb_async_ff__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    const uint64_t __VscopeHash = VL_MURMUR64_HASH(vlSelf->vlNamep);
    vlSelf->tb_async_ff__DOT__u_async_ff__DOT__sync_w = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 16895261049607726227ull);
    vlSelf->tb_async_ff__DOT__u_async_ff__DOT__sync_q = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 11449705051477299677ull);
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
    vlSelf->__Vtrigprevexpr___TOP__tb_async_ff__DOT__warst_n__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_async_ff__DOT__wclk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_async_ff__DOT__rarst_n__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_async_ff__DOT__rclk__0 = 0;
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VnbaTriggered[__Vi0] = 0;
    }
    vlSelf->__Vi = 0;
}
