// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_sync_modules.h for the primary calling header

#include "Vtb_sync_modules__pch.h"

void Vtb_sync_modules___024root___timing_ready(Vtb_sync_modules___024root* vlSelf);

VL_ATTR_COLD void Vtb_sync_modules___024root___eval_static(Vtb_sync_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root___eval_static\n"); );
    Vtb_sync_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    {
        // Inlined CFunc: _eval_static__TOP
        vlSelfRef.tb_sync_modules__DOT__wclk = 0U;
        vlSelfRef.tb_sync_modules__DOT__rclk = 0U;
        vlSelfRef.tb_sync_modules__DOT__sync_clk = 0U;
        vlSelfRef.tb_sync_modules__DOT__edge_clk = 0U;
        vlSelfRef.tb_sync_modules__DOT__warst_n = 0U;
        vlSelfRef.tb_sync_modules__DOT__rarst_n = 0U;
        vlSelfRef.tb_sync_modules__DOT__sync_arst_n = 0U;
        vlSelfRef.tb_sync_modules__DOT__edge_arst_n = 0U;
        vlSelfRef.tb_sync_modules__DOT__async_data_in = 0U;
        vlSelfRef.tb_sync_modules__DOT__sync_data_in = 0U;
        vlSelfRef.tb_sync_modules__DOT__edge_data_in = 0U;
    }
    vlSelfRef.__Vm_traceActivity[1U] = 1U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__edge_arst_n__0 = 0U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__edge_clk__0 = 0U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__sync_arst_n__0 = 0U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__sync_clk__0 = 0U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__warst_n__0 = 0U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__wclk__0 = 0U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__rarst_n__0 = 0U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__rclk__0 = 0U;
    Vtb_sync_modules___024root___timing_ready(vlSelf);
    do {
        vlSelfRef.__VactTriggeredAcc[vlSelfRef.__Vi] 
            = vlSelfRef.__VactTriggered[vlSelfRef.__Vi];
        vlSelfRef.__Vi = ((IData)(1U) + vlSelfRef.__Vi);
    } while ((0U >= vlSelfRef.__Vi));
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_sync_modules___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vtb_sync_modules___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in);

VL_ATTR_COLD bool Vtb_sync_modules___024root___eval_stl(Vtb_sync_modules___024root* vlSelf, CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root___eval_stl\n"); );
    Vtb_sync_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VstlExecute;
    // Body
    vlSelfRef.__VstlTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VstlTriggered[0U]) 
                                     | (IData)((IData)(firstIteration)));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_sync_modules___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
    }
#endif
    __VstlExecute = Vtb_sync_modules___024root___trigger_anySet__stl(vlSelfRef.__VstlTriggered);
    if (__VstlExecute) {
        {
            // Inlined CFunc: _eval_body__stl
            if ((1ULL & vlSelfRef.__VstlTriggered[0U])) {
                {
                    // Inlined CFunc: _act_comb__TOP__0
                    vlSelfRef.tb_sync_modules__DOT__u_sync_ff__DOT__sync_d 
                        = ((2U & ((IData)(vlSelfRef.tb_sync_modules__DOT__u_sync_ff__DOT__sync_q) 
                                  << 1U)) | (IData)(vlSelfRef.tb_sync_modules__DOT__sync_data_in));
                    vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_d 
                        = ((2U & ((IData)(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                  << 1U)) | (IData)(vlSelfRef.tb_sync_modules__DOT__edge_data_in));
                }
            }
        }
    }
    return (__VstlExecute);
}

VL_ATTR_COLD void Vtb_sync_modules___024root___eval_dump_triggers__stl(Vtb_sync_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root___eval_dump_triggers__stl\n"); );
    Vtb_sync_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_sync_modules___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_sync_modules___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_sync_modules___024root___eval_dump_triggers__ico(Vtb_sync_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root___eval_dump_triggers__ico\n"); );
    Vtb_sync_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_sync_modules___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_sync_modules___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_sync_modules___024root___eval_dump_triggers__act(Vtb_sync_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root___eval_dump_triggers__act\n"); );
    Vtb_sync_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_sync_modules___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
#endif
}

VL_ATTR_COLD void Vtb_sync_modules___024root___eval_dump_triggers__nba(Vtb_sync_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root___eval_dump_triggers__nba\n"); );
    Vtb_sync_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_sync_modules___024root___dump_triggers__act(vlSelfRef.__VnbaTriggered, "nba"s);
#endif
}

VL_ATTR_COLD void Vtb_sync_modules___024root___eval_dump_triggers__obs(Vtb_sync_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root___eval_dump_triggers__obs\n"); );
    Vtb_sync_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vtb_sync_modules___024root___eval_dump_triggers__react(Vtb_sync_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root___eval_dump_triggers__react\n"); );
    Vtb_sync_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vtb_sync_modules___024root___eval_final(Vtb_sync_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root___eval_final\n"); );
    Vtb_sync_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_sync_modules___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_sync_modules___024root___trigger_anySet__stl(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD bool Vtb_sync_modules___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root___trigger_anySet__stl\n"); );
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

bool Vtb_sync_modules___024root___trigger_anySet__ico(const VlUnpacked<QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_sync_modules___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root___dump_triggers__ico\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_sync_modules___024root___trigger_anySet__ico(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'ico' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

bool Vtb_sync_modules___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_sync_modules___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_sync_modules___024root___trigger_anySet__act(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: @(negedge tb_sync_modules.edge_arst_n)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 1U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 1 is active: @(posedge tb_sync_modules.edge_clk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 2U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 2 is active: @(negedge tb_sync_modules.sync_arst_n)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 3U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 3 is active: @(posedge tb_sync_modules.sync_clk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 4U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 4 is active: @(negedge tb_sync_modules.warst_n)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 5U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 5 is active: @(posedge tb_sync_modules.wclk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 6U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 6 is active: @(negedge tb_sync_modules.rarst_n)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 7U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 7 is active: @(posedge tb_sync_modules.rclk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 8U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 8 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
    if ((1U & (IData)((triggers[0U] >> 9U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 9 is active: @(negedge tb_sync_modules.sync_clk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 0x0000000aU)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 10 is active: @(negedge tb_sync_modules.edge_clk)\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_sync_modules___024root___ctor_var_reset(Vtb_sync_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root___ctor_var_reset\n"); );
    Vtb_sync_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    const uint64_t __VscopeHash = VL_MURMUR64_HASH(vlSelf->vlNamep);
    vlSelf->tb_sync_modules__DOT__u_edge_detector__DOT__data_stream_q = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6568091449085218960ull);
    vlSelf->tb_sync_modules__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 18141420538500183735ull);
    vlSelf->tb_sync_modules__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_d = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 17722975530421072991ull);
    vlSelf->tb_sync_modules__DOT__u_sync_ff__DOT__sync_q = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 17912813745515527739ull);
    vlSelf->tb_sync_modules__DOT__u_sync_ff__DOT__sync_d = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 2508123920803224039ull);
    vlSelf->tb_sync_modules__DOT__u_async_ff__DOT__sync_w = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 6964885338168003982ull);
    vlSelf->tb_sync_modules__DOT__u_async_ff__DOT__sync_q = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 947158202500854046ull);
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
    vlSelf->__Vtrigprevexpr___TOP__tb_sync_modules__DOT__edge_arst_n__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_sync_modules__DOT__edge_clk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_sync_modules__DOT__sync_arst_n__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_sync_modules__DOT__sync_clk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_sync_modules__DOT__warst_n__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_sync_modules__DOT__wclk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_sync_modules__DOT__rarst_n__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_sync_modules__DOT__rclk__0 = 0;
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VnbaTriggered[__Vi0] = 0;
    }
    vlSelf->__Vi = 0;
    for (int __Vi0 = 0; __Vi0 < 5; ++__Vi0) {
        vlSelf->__Vm_traceActivity[__Vi0] = 0;
    }
}
