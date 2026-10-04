// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_crc_parity_pipeline.h for the primary calling header

#include "Vtb_crc_parity_pipeline__pch.h"

void Vtb_crc_parity_pipeline___024root___timing_ready(Vtb_crc_parity_pipeline___024root* vlSelf);

VL_ATTR_COLD void Vtb_crc_parity_pipeline___024root___eval_static(Vtb_crc_parity_pipeline___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root___eval_static\n"); );
    Vtb_crc_parity_pipeline__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    {
        // Inlined CFunc: _eval_static__TOP
        vlSelfRef.tb_crc_parity_pipeline__DOT__crc_data = 0U;
        vlSelfRef.tb_crc_parity_pipeline__DOT__crc_state = 0U;
        vlSelfRef.tb_crc_parity_pipeline__DOT__even_parity_in = 0U;
        vlSelfRef.tb_crc_parity_pipeline__DOT__odd_parity_in = 1U;
        vlSelfRef.tb_crc_parity_pipeline__DOT__clk = 0U;
        vlSelfRef.tb_crc_parity_pipeline__DOT__arst_n = 0U;
        vlSelfRef.tb_crc_parity_pipeline__DOT__valid_in = 0U;
        vlSelfRef.tb_crc_parity_pipeline__DOT__pipeline_data_in = 0U;
        vlSelfRef.tb_crc_parity_pipeline__DOT__ready_out = 0U;
        vlSelfRef.tb_crc_parity_pipeline__DOT__message[0U] = 0x31U;
        vlSelfRef.tb_crc_parity_pipeline__DOT__message[1U] = 0x32U;
        vlSelfRef.tb_crc_parity_pipeline__DOT__message[2U] = 0x33U;
        vlSelfRef.tb_crc_parity_pipeline__DOT__message[3U] = 0x34U;
        vlSelfRef.tb_crc_parity_pipeline__DOT__message[4U] = 0x35U;
        vlSelfRef.tb_crc_parity_pipeline__DOT__message[5U] = 0x36U;
        vlSelfRef.tb_crc_parity_pipeline__DOT__message[6U] = 0x37U;
        vlSelfRef.tb_crc_parity_pipeline__DOT__message[7U] = 0x38U;
        vlSelfRef.tb_crc_parity_pipeline__DOT__message[8U] = 0x39U;
    }
    vlSelfRef.__Vm_traceActivity[1U] = 1U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_crc_parity_pipeline__DOT__arst_n__0 = 0U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_crc_parity_pipeline__DOT__clk__0 = 0U;
    Vtb_crc_parity_pipeline___024root___timing_ready(vlSelf);
    do {
        vlSelfRef.__VactTriggeredAcc[vlSelfRef.__Vi] 
            = vlSelfRef.__VactTriggered[vlSelfRef.__Vi];
        vlSelfRef.__Vi = ((IData)(1U) + vlSelfRef.__Vi);
    } while ((0U >= vlSelfRef.__Vi));
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_crc_parity_pipeline___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vtb_crc_parity_pipeline___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in);
void Vtb_crc_parity_pipeline___024root___act_comb__TOP__0(Vtb_crc_parity_pipeline___024root* vlSelf);

VL_ATTR_COLD bool Vtb_crc_parity_pipeline___024root___eval_stl(Vtb_crc_parity_pipeline___024root* vlSelf, CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root___eval_stl\n"); );
    Vtb_crc_parity_pipeline__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VstlExecute;
    // Body
    vlSelfRef.__VstlTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VstlTriggered[0U]) 
                                     | (IData)((IData)(firstIteration)));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_crc_parity_pipeline___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
    }
#endif
    __VstlExecute = Vtb_crc_parity_pipeline___024root___trigger_anySet__stl(vlSelfRef.__VstlTriggered);
    if (__VstlExecute) {
        {
            // Inlined CFunc: _eval_body__stl
            if ((1ULL & vlSelfRef.__VstlTriggered[0U])) {
                Vtb_crc_parity_pipeline___024root___act_comb__TOP__0(vlSelf);
            }
        }
    }
    return (__VstlExecute);
}

VL_ATTR_COLD void Vtb_crc_parity_pipeline___024root___eval_dump_triggers__stl(Vtb_crc_parity_pipeline___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root___eval_dump_triggers__stl\n"); );
    Vtb_crc_parity_pipeline__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_crc_parity_pipeline___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_crc_parity_pipeline___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_crc_parity_pipeline___024root___eval_dump_triggers__ico(Vtb_crc_parity_pipeline___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root___eval_dump_triggers__ico\n"); );
    Vtb_crc_parity_pipeline__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_crc_parity_pipeline___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_crc_parity_pipeline___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_crc_parity_pipeline___024root___eval_dump_triggers__act(Vtb_crc_parity_pipeline___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root___eval_dump_triggers__act\n"); );
    Vtb_crc_parity_pipeline__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_crc_parity_pipeline___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
#endif
}

VL_ATTR_COLD void Vtb_crc_parity_pipeline___024root___eval_dump_triggers__nba(Vtb_crc_parity_pipeline___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root___eval_dump_triggers__nba\n"); );
    Vtb_crc_parity_pipeline__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_crc_parity_pipeline___024root___dump_triggers__act(vlSelfRef.__VnbaTriggered, "nba"s);
#endif
}

VL_ATTR_COLD void Vtb_crc_parity_pipeline___024root___eval_dump_triggers__obs(Vtb_crc_parity_pipeline___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root___eval_dump_triggers__obs\n"); );
    Vtb_crc_parity_pipeline__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vtb_crc_parity_pipeline___024root___eval_dump_triggers__react(Vtb_crc_parity_pipeline___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root___eval_dump_triggers__react\n"); );
    Vtb_crc_parity_pipeline__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vtb_crc_parity_pipeline___024root___eval_final(Vtb_crc_parity_pipeline___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root___eval_final\n"); );
    Vtb_crc_parity_pipeline__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_crc_parity_pipeline___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_crc_parity_pipeline___024root___trigger_anySet__stl(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD bool Vtb_crc_parity_pipeline___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root___trigger_anySet__stl\n"); );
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

bool Vtb_crc_parity_pipeline___024root___trigger_anySet__ico(const VlUnpacked<QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_crc_parity_pipeline___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root___dump_triggers__ico\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_crc_parity_pipeline___024root___trigger_anySet__ico(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'ico' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

bool Vtb_crc_parity_pipeline___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_crc_parity_pipeline___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_crc_parity_pipeline___024root___trigger_anySet__act(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: @(negedge tb_crc_parity_pipeline.arst_n)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 1U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 1 is active: @(posedge tb_crc_parity_pipeline.clk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 2U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 2 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
    if ((1U & (IData)((triggers[0U] >> 3U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 3 is active: @(negedge tb_crc_parity_pipeline.clk)\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_crc_parity_pipeline___024root___ctor_var_reset(Vtb_crc_parity_pipeline___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root___ctor_var_reset\n"); );
    Vtb_crc_parity_pipeline__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    const uint64_t __VscopeHash = VL_MURMUR64_HASH(vlSelf->vlNamep);
    vlSelf->tb_crc_parity_pipeline__DOT__u_pipeline__DOT__valid_q = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 9214072641236146934ull);
    for (int __Vi0 = 0; __Vi0 < 2; ++__Vi0) {
        vlSelf->tb_crc_parity_pipeline__DOT__u_pipeline__DOT__data_q[__Vi0] = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 12881199532970611007ull);
    }
    vlSelf->tb_crc_parity_pipeline__DOT__u_pipeline__DOT__stage_ready = VL_SCOPED_RAND_RESET_I(3, __VscopeHash, 12615477778688865290ull);
    vlSelf->tb_crc_parity_pipeline__DOT__u_odd_parity__DOT__error_o = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6934289306085231583ull);
    vlSelf->tb_crc_parity_pipeline__DOT__u_even_parity__DOT__error_o = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13908604258138718863ull);
    vlSelf->tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 9821801769689310076ull);
    vlSelf->tb_crc_parity_pipeline__DOT__u_crc__DOT__feedback = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2755725883073762159ull);
    vlSelf->__VdfgRegularize_h6e95ff9d_0_30 = 0;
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
    vlSelf->__Vtrigprevexpr___TOP__tb_crc_parity_pipeline__DOT__arst_n__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_crc_parity_pipeline__DOT__clk__0 = 0;
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VnbaTriggered[__Vi0] = 0;
    }
    vlSelf->__Vi = 0;
    for (int __Vi0 = 0; __Vi0 < 5; ++__Vi0) {
        vlSelf->__Vm_traceActivity[__Vi0] = 0;
    }
}
