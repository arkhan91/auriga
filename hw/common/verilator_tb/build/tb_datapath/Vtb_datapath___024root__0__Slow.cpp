// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_datapath.h for the primary calling header

#include "Vtb_datapath__pch.h"

VL_ATTR_COLD void Vtb_datapath___024root___eval_static(Vtb_datapath___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root___eval_static\n"); );
    Vtb_datapath__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    do {
        vlSelfRef.__VactTriggeredAcc[vlSelfRef.__Vi] 
            = vlSelfRef.__VactTriggered[vlSelfRef.__Vi];
        vlSelfRef.__Vi = ((IData)(1U) + vlSelfRef.__Vi);
    } while ((0U >= vlSelfRef.__Vi));
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_datapath___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vtb_datapath___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in);

VL_ATTR_COLD bool Vtb_datapath___024root___eval_stl(Vtb_datapath___024root* vlSelf, CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root___eval_stl\n"); );
    Vtb_datapath__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VstlExecute;
    // Body
    vlSelfRef.__VstlTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VstlTriggered[0U]) 
                                     | (IData)((IData)(firstIteration)));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_datapath___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
    }
#endif
    __VstlExecute = Vtb_datapath___024root___trigger_anySet__stl(vlSelfRef.__VstlTriggered);
    if (__VstlExecute) {
        {
            // Inlined CFunc: _eval_body__stl
            if ((1ULL & vlSelfRef.__VstlTriggered[0U])) {
                {
                    // Inlined CFunc: _act_sequent__TOP__0
                    vlSelfRef.tb_datapath__DOT__demux_valid = 0U;
                    vlSelfRef.tb_datapath__DOT__demux_valid 
                        = ((IData)(vlSelfRef.tb_datapath__DOT__demux_valid) 
                           | (0x0fU & ((IData)(1U) 
                                       << (IData)(vlSelfRef.tb_datapath__DOT__select))));
                    vlSelfRef.tb_datapath__DOT__u_bin_to_gray__DOT__gray_data_o 
                        = ((IData)(vlSelfRef.tb_datapath__DOT__bin_data) 
                           ^ ((IData)(vlSelfRef.tb_datapath__DOT__bin_data) 
                              >> 1U));
                    vlSelfRef.tb_datapath__DOT____Vcellout__u_demux__data_o = 0U;
                    vlSelfRef.tb_datapath__DOT____Vcellout__u_demux__data_o 
                        = (((~ ((IData)(0x000000ffU) 
                                << (0x0000001fU & ((IData)(vlSelfRef.tb_datapath__DOT__select) 
                                                   << 3U)))) 
                            & vlSelfRef.tb_datapath__DOT____Vcellout__u_demux__data_o) 
                           | (0x00000000ffffffffULL 
                              & ((0x000000ffU & (vlSelfRef.tb_datapath__DOT__mux_data 
                                                 >> 
                                                 ((IData)(vlSelfRef.tb_datapath__DOT__select) 
                                                  << 3U))) 
                                 << (0x0000001fU & 
                                     ((IData)(vlSelfRef.tb_datapath__DOT__select) 
                                      << 3U)))));
                    vlSelfRef.tb_datapath__DOT__u_mux__DOT__data_o 
                        = (0x000000ffU & (vlSelfRef.tb_datapath__DOT__mux_data 
                                          >> ((IData)(vlSelfRef.tb_datapath__DOT__select) 
                                              << 3U)));
                }
            }
        }
    }
    return (__VstlExecute);
}

VL_ATTR_COLD void Vtb_datapath___024root___eval_dump_triggers__stl(Vtb_datapath___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root___eval_dump_triggers__stl\n"); );
    Vtb_datapath__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_datapath___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_datapath___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_datapath___024root___eval_dump_triggers__ico(Vtb_datapath___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root___eval_dump_triggers__ico\n"); );
    Vtb_datapath__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_datapath___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_datapath___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_datapath___024root___eval_dump_triggers__act(Vtb_datapath___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root___eval_dump_triggers__act\n"); );
    Vtb_datapath__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_datapath___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
#endif
}

VL_ATTR_COLD void Vtb_datapath___024root___eval_dump_triggers__nba(Vtb_datapath___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root___eval_dump_triggers__nba\n"); );
    Vtb_datapath__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_datapath___024root___dump_triggers__act(vlSelfRef.__VnbaTriggered, "nba"s);
#endif
}

VL_ATTR_COLD void Vtb_datapath___024root___eval_dump_triggers__obs(Vtb_datapath___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root___eval_dump_triggers__obs\n"); );
    Vtb_datapath__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vtb_datapath___024root___eval_dump_triggers__react(Vtb_datapath___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root___eval_dump_triggers__react\n"); );
    Vtb_datapath__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vtb_datapath___024root___eval_final(Vtb_datapath___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root___eval_final\n"); );
    Vtb_datapath__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_datapath___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_datapath___024root___trigger_anySet__stl(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD bool Vtb_datapath___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root___trigger_anySet__stl\n"); );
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

bool Vtb_datapath___024root___trigger_anySet__ico(const VlUnpacked<QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_datapath___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root___dump_triggers__ico\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_datapath___024root___trigger_anySet__ico(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'ico' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

bool Vtb_datapath___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_datapath___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_datapath___024root___trigger_anySet__act(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_datapath___024root___ctor_var_reset(Vtb_datapath___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root___ctor_var_reset\n"); );
    Vtb_datapath__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    const uint64_t __VscopeHash = VL_MURMUR64_HASH(vlSelf->vlNamep);
    vlSelf->tb_datapath__DOT__bin_data = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 7776125979296650895ull);
    vlSelf->tb_datapath__DOT__mux_data = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 4583300921805559194ull);
    vlSelf->tb_datapath__DOT__select = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 16493730842837374399ull);
    vlSelf->tb_datapath__DOT__demux_valid = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 15832086602328791350ull);
    vlSelf->tb_datapath__DOT____Vcellout__u_demux__data_o = 0;
    vlSelf->tb_datapath__DOT__u_mux__DOT__data_o = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 9794811060299963834ull);
    vlSelf->tb_datapath__DOT__u_bin_to_gray__DOT__gray_data_o = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 15128289946769737223ull);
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
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VnbaTriggered[__Vi0] = 0;
    }
    vlSelf->__Vi = 0;
}
