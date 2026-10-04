// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_control_extra.h for the primary calling header

#include "Vtb_control_extra__pch.h"

void Vtb_control_extra___024root___timing_ready(Vtb_control_extra___024root* vlSelf);

VL_ATTR_COLD void Vtb_control_extra___024root___eval_static(Vtb_control_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root___eval_static\n"); );
    Vtb_control_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    {
        // Inlined CFunc: _eval_static__TOP
        vlSelfRef.tb_control_extra__DOT__clk_a = 0U;
        vlSelfRef.tb_control_extra__DOT__clk_b = 0U;
        vlSelfRef.tb_control_extra__DOT__clk = 0U;
        vlSelfRef.tb_control_extra__DOT__sel_i = 0U;
        vlSelfRef.tb_control_extra__DOT__rst_n = 0U;
        vlSelfRef.tb_control_extra__DOT__counter_rst_n = 0U;
        vlSelfRef.tb_control_extra__DOT__enable = 0U;
        vlSelfRef.tb_control_extra__DOT__load = 0U;
        vlSelfRef.tb_control_extra__DOT__load_value = 0U;
        vlSelfRef.tb_control_extra__DOT__src_pulse = 0U;
        vlSelfRef.tb_control_extra__DOT__saw_switched_clock = 0U;
    }
    vlSelfRef.__Vm_traceActivity[1U] = 1U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_control_extra__DOT__clk_b__0 = 0U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_control_extra__DOT__clk_a__0 = 0U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_control_extra__DOT__rst_n__0 = 0U;
    vlSelfRef.__Vtrigprevexpr_h37e2e0c6__0 = (1U & (IData)(vlSelfRef.tb_control_extra__DOT__u_reset_sync__DOT__clk_i));
    vlSelfRef.__Vtrigprevexpr_h37e2ddaa__0 = (1U & 
                                              ((IData)(vlSelfRef.tb_control_extra__DOT__u_reset_sync__DOT__clk_i) 
                                               >> 1U));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_control_extra__DOT__clk__0 = 0U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_control_extra__DOT__counter_rst_n__0 = 0U;
    Vtb_control_extra___024root___timing_ready(vlSelf);
    do {
        vlSelfRef.__VactTriggeredAcc[vlSelfRef.__Vi] 
            = vlSelfRef.__VactTriggered[vlSelfRef.__Vi];
        vlSelfRef.__Vi = ((IData)(1U) + vlSelfRef.__Vi);
    } while ((0U >= vlSelfRef.__Vi));
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_control_extra___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vtb_control_extra___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in);

VL_ATTR_COLD bool Vtb_control_extra___024root___eval_stl(Vtb_control_extra___024root* vlSelf, CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root___eval_stl\n"); );
    Vtb_control_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VstlExecute;
    // Body
    vlSelfRef.__VstlTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VstlTriggered[0U]) 
                                     | (IData)((IData)(firstIteration)));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_control_extra___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
    }
#endif
    __VstlExecute = Vtb_control_extra___024root___trigger_anySet__stl(vlSelfRef.__VstlTriggered);
    if (__VstlExecute) {
        {
            // Inlined CFunc: _eval_body__stl
            if ((1ULL & vlSelfRef.__VstlTriggered[0U])) {
                {
                    // Inlined CFunc: _stl_sequent__TOP__0
                    vlSelfRef.tb_control_extra__DOT__u_reset_sync__DOT__clk_i 
                        = (((IData)(vlSelfRef.tb_control_extra__DOT__clk_b) 
                            << 1U) | (IData)(vlSelfRef.tb_control_extra__DOT__clk_a));
                    vlSelfRef.tb_control_extra__DOT__u_pulse_sync__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_d 
                        = ((2U & ((IData)(vlSelfRef.tb_control_extra__DOT__u_pulse_sync__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                  << 1U)) | (IData)(vlSelfRef.tb_control_extra__DOT__u_pulse_sync__DOT__wpulse_q));
                    if ((1U & (~ (0U != (IData)(vlSelfRef.tb_control_extra__DOT__selected_clock))))) {
                        vlSelfRef.tb_control_extra__DOT__u_clock_mux__DOT__active_sel 
                            = (3U & ((IData)(1U) << (IData)(vlSelfRef.tb_control_extra__DOT__sel_i)));
                    }
                    vlSelfRef.tb_control_extra__DOT__u_clock_mux__DOT__gated_clocks 
                        = ((IData)(vlSelfRef.tb_control_extra__DOT__selected_clock) 
                           & (IData)(vlSelfRef.tb_control_extra__DOT__u_clock_mux__DOT__active_sel));
                }
            }
        }
    }
    return (__VstlExecute);
}

VL_ATTR_COLD void Vtb_control_extra___024root___eval_dump_triggers__stl(Vtb_control_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root___eval_dump_triggers__stl\n"); );
    Vtb_control_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_control_extra___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_control_extra___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_control_extra___024root___eval_dump_triggers__ico(Vtb_control_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root___eval_dump_triggers__ico\n"); );
    Vtb_control_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_control_extra___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_control_extra___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_control_extra___024root___eval_dump_triggers__act(Vtb_control_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root___eval_dump_triggers__act\n"); );
    Vtb_control_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_control_extra___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
#endif
}

VL_ATTR_COLD void Vtb_control_extra___024root___eval_dump_triggers__nba(Vtb_control_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root___eval_dump_triggers__nba\n"); );
    Vtb_control_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_control_extra___024root___dump_triggers__act(vlSelfRef.__VnbaTriggered, "nba"s);
#endif
}

VL_ATTR_COLD void Vtb_control_extra___024root___eval_dump_triggers__obs(Vtb_control_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root___eval_dump_triggers__obs\n"); );
    Vtb_control_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vtb_control_extra___024root___eval_dump_triggers__react(Vtb_control_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root___eval_dump_triggers__react\n"); );
    Vtb_control_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vtb_control_extra___024root___eval_final(Vtb_control_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root___eval_final\n"); );
    Vtb_control_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_control_extra___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_control_extra___024root___trigger_anySet__stl(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD bool Vtb_control_extra___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root___trigger_anySet__stl\n"); );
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

bool Vtb_control_extra___024root___trigger_anySet__ico(const VlUnpacked<QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_control_extra___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root___dump_triggers__ico\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_control_extra___024root___trigger_anySet__ico(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'ico' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

bool Vtb_control_extra___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_control_extra___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_control_extra___024root___trigger_anySet__act(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: @(posedge tb_control_extra.clk_b)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 1U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 1 is active: @(posedge tb_control_extra.clk_a)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 2U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 2 is active: @(negedge tb_control_extra.rst_n)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 3U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 3 is active: @(posedge tb_control_extra.u_reset_sync.clk_i[0])\n");
    }
    if ((1U & (IData)((triggers[0U] >> 4U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 4 is active: @(posedge tb_control_extra.u_reset_sync.clk_i[1])\n");
    }
    if ((1U & (IData)((triggers[0U] >> 5U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 5 is active: @(posedge tb_control_extra.clk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 6U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 6 is active: @(negedge tb_control_extra.counter_rst_n)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 7U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 7 is active: @(negedge tb_control_extra.clk_a)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 8U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 8 is active: @(negedge tb_control_extra.clk_b)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 9U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 9 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_control_extra___024root___ctor_var_reset(Vtb_control_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root___ctor_var_reset\n"); );
    Vtb_control_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    const uint64_t __VscopeHash = VL_MURMUR64_HASH(vlSelf->vlNamep);
    vlSelf->tb_control_extra__DOT__selected_clock = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 16401382964091671733ull);
    vlSelf->tb_control_extra__DOT__u_pulse_sync__DOT__wpulse_q = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6069087708968721610ull);
    vlSelf->tb_control_extra__DOT__u_pulse_sync__DOT__rpulse_sync = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7416315764902847159ull);
    vlSelf->tb_control_extra__DOT__u_pulse_sync__DOT__u_edge_detector__DOT__data_stream_q = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12186270733621497305ull);
    vlSelf->tb_control_extra__DOT__u_pulse_sync__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 5852249089100367794ull);
    vlSelf->tb_control_extra__DOT__u_pulse_sync__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_d = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 3690639305414339885ull);
    vlSelf->tb_control_extra__DOT__u_reset_sync__DOT__clk_i = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 16385625482372465941ull);
    vlSelf->tb_control_extra__DOT__u_reset_sync__DOT__gen_reset_sync__BRA__0__KET____DOT__sync_chain_q = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 13053099746422538744ull);
    vlSelf->tb_control_extra__DOT__u_reset_sync__DOT__gen_reset_sync__BRA__1__KET____DOT__sync_chain_q = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 5776323161892586765ull);
    vlSelf->tb_control_extra__DOT__u_counter_val__DOT__cnt_q = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 13923385803817460223ull);
    vlSelf->tb_control_extra__DOT__u_clk_switch__DOT__en_a_q = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4398501050256453959ull);
    vlSelf->tb_control_extra__DOT__u_clk_switch__DOT__en_b_q = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7739998984403732281ull);
    vlSelf->tb_control_extra__DOT__u_clock_mux__DOT__active_sel = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 8414845682244222243ull);
    vlSelf->tb_control_extra__DOT__u_clock_mux__DOT__gated_clocks = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 14832748938223929092ull);
    vlSelf->__Vdly__tb_control_extra__DOT__u_clk_switch__DOT__en_b_q = 0;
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
    vlSelf->__Vtrigprevexpr___TOP__tb_control_extra__DOT__clk_b__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_control_extra__DOT__clk_a__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_control_extra__DOT__rst_n__0 = 0;
    vlSelf->__Vtrigprevexpr_h37e2e0c6__0 = 0;
    vlSelf->__Vtrigprevexpr_h37e2ddaa__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_control_extra__DOT__clk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_control_extra__DOT__counter_rst_n__0 = 0;
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VnbaTriggered[__Vi0] = 0;
    }
    vlSelf->__Vi = 0;
    for (int __Vi0 = 0; __Vi0 < 6; ++__Vi0) {
        vlSelf->__Vm_traceActivity[__Vi0] = 0;
    }
}
