// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_apb_extra.h for the primary calling header

#include "Vtb_apb_extra__pch.h"

void Vtb_apb_extra___024root___timing_ready(Vtb_apb_extra___024root* vlSelf);

VL_ATTR_COLD void Vtb_apb_extra___024root___eval_static(Vtb_apb_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root___eval_static\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    {
        // Inlined CFunc: _eval_static__TOP
        vlSelfRef.tb_apb_extra__DOT__clk = 0U;
        vlSelfRef.tb_apb_extra__DOT__reset_n = 0U;
        vlSelfRef.tb_apb_extra__DOT__master_addr = 0U;
        vlSelfRef.tb_apb_extra__DOT__master_wdata = 0ULL;
        vlSelfRef.tb_apb_extra__DOT__master_write = 0U;
        vlSelfRef.tb_apb_extra__DOT__master_valid = 0U;
    }
    vlSelfRef.__Vtrigprevexpr___TOP__tb_apb_extra__DOT__clk__0 = 0U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_apb_extra__DOT__reset_n__0 = 0U;
    Vtb_apb_extra___024root___timing_ready(vlSelf);
    do {
        vlSelfRef.__VactTriggeredAcc[vlSelfRef.__Vi] 
            = vlSelfRef.__VactTriggered[vlSelfRef.__Vi];
        vlSelfRef.__Vi = ((IData)(1U) + vlSelfRef.__Vi);
    } while ((0U >= vlSelfRef.__Vi));
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_apb_extra___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vtb_apb_extra___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in);
void Vtb_apb_extra___024root___act_comb__TOP__0(Vtb_apb_extra___024root* vlSelf);

VL_ATTR_COLD bool Vtb_apb_extra___024root___eval_stl(Vtb_apb_extra___024root* vlSelf, CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root___eval_stl\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VstlExecute;
    // Body
    vlSelfRef.__VstlTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VstlTriggered[0U]) 
                                     | (IData)((IData)(firstIteration)));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_apb_extra___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
    }
#endif
    __VstlExecute = Vtb_apb_extra___024root___trigger_anySet__stl(vlSelfRef.__VstlTriggered);
    if (__VstlExecute) {
        {
            // Inlined CFunc: _eval_body__stl
            if ((1ULL & vlSelfRef.__VstlTriggered[0U])) {
                Vtb_apb_extra___024root___act_comb__TOP__0(vlSelf);
                {
                    // Inlined CFunc: __Vm_traceActivitySetAll
                    vlSelfRef.__Vm_traceActivity[0U] = 1U;
                    vlSelfRef.__Vm_traceActivity[1U] = 1U;
                    vlSelfRef.__Vm_traceActivity[2U] = 1U;
                }
            }
        }
    }
    return (__VstlExecute);
}

VL_ATTR_COLD void Vtb_apb_extra___024root___eval_dump_triggers__stl(Vtb_apb_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root___eval_dump_triggers__stl\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_apb_extra___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_apb_extra___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_apb_extra___024root___eval_dump_triggers__ico(Vtb_apb_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root___eval_dump_triggers__ico\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_apb_extra___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_apb_extra___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_apb_extra___024root___eval_dump_triggers__act(Vtb_apb_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root___eval_dump_triggers__act\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_apb_extra___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
#endif
}

VL_ATTR_COLD void Vtb_apb_extra___024root___eval_dump_triggers__nba(Vtb_apb_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root___eval_dump_triggers__nba\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_apb_extra___024root___dump_triggers__act(vlSelfRef.__VnbaTriggered, "nba"s);
#endif
}

VL_ATTR_COLD void Vtb_apb_extra___024root___eval_dump_triggers__obs(Vtb_apb_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root___eval_dump_triggers__obs\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vtb_apb_extra___024root___eval_dump_triggers__react(Vtb_apb_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root___eval_dump_triggers__react\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vtb_apb_extra___024root___eval_final(Vtb_apb_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root___eval_final\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_apb_extra___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_apb_extra___024root___trigger_anySet__stl(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD bool Vtb_apb_extra___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root___trigger_anySet__stl\n"); );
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

bool Vtb_apb_extra___024root___trigger_anySet__ico(const VlUnpacked<QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_apb_extra___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root___dump_triggers__ico\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_apb_extra___024root___trigger_anySet__ico(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'ico' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

bool Vtb_apb_extra___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_apb_extra___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_apb_extra___024root___trigger_anySet__act(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: @(posedge tb_apb_extra.clk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 1U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 1 is active: @(negedge tb_apb_extra.reset_n)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 2U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 2 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_apb_extra___024root___ctor_var_reset(Vtb_apb_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root___ctor_var_reset\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    const uint64_t __VscopeHash = VL_MURMUR64_HASH(vlSelf->vlNamep);
    VL_SCOPED_RAND_RESET_W(128, vlSelf->tb_apb_extra__DOT__u_apb__DOT__pwdata_s, __VscopeHash, 14905234033987048914ull);
    vlSelf->tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__master_grant_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10733353915811586849ull);
    vlSelf->tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17576571022194197845ull);
    vlSelf->tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__slave_addr_offset = VL_SCOPED_RAND_RESET_I(12, __VscopeHash, 14070349334684014243ull);
    for (int __Vi0 = 0; __Vi0 < 2; ++__Vi0) {
        vlSelf->tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__priority_p_i[__Vi0] = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 18090111919568562547ull);
    }
    vlSelf->tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__rr_ptr_d = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2599340655926412172ull);
    vlSelf->tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__rr_ptr_q = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8672402503075766583ull);
    vlSelf->tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__arbiter_grant = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 14707787442383221439ull);
    vlSelf->tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__gen_round_robin__DOT__rotated_req = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 11750850939868817594ull);
    vlSelf->tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__gen_round_robin__DOT__rotated_grant = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 4987564431145853821ull);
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
    vlSelf->__Vtrigprevexpr___TOP__tb_apb_extra__DOT__clk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_apb_extra__DOT__reset_n__0 = 0;
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VnbaTriggered[__Vi0] = 0;
    }
    vlSelf->__Vi = 0;
    for (int __Vi0 = 0; __Vi0 < 3; ++__Vi0) {
        vlSelf->__Vm_traceActivity[__Vi0] = 0;
    }
}
