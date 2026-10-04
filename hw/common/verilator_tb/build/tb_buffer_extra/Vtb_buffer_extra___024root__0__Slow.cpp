// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_buffer_extra.h for the primary calling header

#include "Vtb_buffer_extra__pch.h"

void Vtb_buffer_extra___024root___timing_ready(Vtb_buffer_extra___024root* vlSelf);

VL_ATTR_COLD void Vtb_buffer_extra___024root___eval_static(Vtb_buffer_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root___eval_static\n"); );
    Vtb_buffer_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    {
        // Inlined CFunc: _eval_static__TOP
        vlSelfRef.tb_buffer_extra__DOT__clk = 0U;
        vlSelfRef.tb_buffer_extra__DOT__arst_n = 0U;
        vlSelfRef.tb_buffer_extra__DOT__mux_select = 0U;
        vlSelfRef.tb_buffer_extra__DOT__mux_inputs = 0U;
        vlSelfRef.tb_buffer_extra__DOT__demux_input = 0U;
        vlSelfRef.tb_buffer_extra__DOT__demux_select = 0U;
        vlSelfRef.tb_buffer_extra__DOT__input_valid = 0U;
        vlSelfRef.tb_buffer_extra__DOT__input_data = 0U;
        vlSelfRef.tb_buffer_extra__DOT__output_ready = 0U;
        vlSelfRef.tb_buffer_extra__DOT__write_enable = 0U;
        vlSelfRef.tb_buffer_extra__DOT__write_address = 0U;
        vlSelfRef.tb_buffer_extra__DOT__write_data = 0U;
        vlSelfRef.tb_buffer_extra__DOT__read_address = 0U;
    }
    vlSelfRef.__Vm_traceActivity[1U] = 1U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_buffer_extra__DOT__arst_n__0 = 0U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_buffer_extra__DOT__clk__0 = 0U;
    Vtb_buffer_extra___024root___timing_ready(vlSelf);
    do {
        vlSelfRef.__VactTriggeredAcc[vlSelfRef.__Vi] 
            = vlSelfRef.__VactTriggered[vlSelfRef.__Vi];
        vlSelfRef.__Vi = ((IData)(1U) + vlSelfRef.__Vi);
    } while ((0U >= vlSelfRef.__Vi));
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_buffer_extra___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vtb_buffer_extra___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in);
void Vtb_buffer_extra___024root___act_comb__TOP__0(Vtb_buffer_extra___024root* vlSelf);

VL_ATTR_COLD bool Vtb_buffer_extra___024root___eval_stl(Vtb_buffer_extra___024root* vlSelf, CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root___eval_stl\n"); );
    Vtb_buffer_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VstlExecute;
    // Body
    vlSelfRef.__VstlTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VstlTriggered[0U]) 
                                     | (IData)((IData)(firstIteration)));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_buffer_extra___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
    }
#endif
    __VstlExecute = Vtb_buffer_extra___024root___trigger_anySet__stl(vlSelfRef.__VstlTriggered);
    if (__VstlExecute) {
        {
            // Inlined CFunc: _eval_body__stl
            if ((1ULL & vlSelfRef.__VstlTriggered[0U])) {
                Vtb_buffer_extra___024root___act_comb__TOP__0(vlSelf);
                {
                    // Inlined CFunc: __Vm_traceActivitySetAll
                    vlSelfRef.__Vm_traceActivity[0U] = 1U;
                    vlSelfRef.__Vm_traceActivity[1U] = 1U;
                    vlSelfRef.__Vm_traceActivity[2U] = 1U;
                    vlSelfRef.__Vm_traceActivity[3U] = 1U;
                    vlSelfRef.__Vm_traceActivity[4U] = 1U;
                    vlSelfRef.__Vm_traceActivity[5U] = 1U;
                    vlSelfRef.__Vm_traceActivity[6U] = 1U;
                }
            }
        }
    }
    return (__VstlExecute);
}

VL_ATTR_COLD void Vtb_buffer_extra___024root___eval_dump_triggers__stl(Vtb_buffer_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root___eval_dump_triggers__stl\n"); );
    Vtb_buffer_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_buffer_extra___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_buffer_extra___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_buffer_extra___024root___eval_dump_triggers__ico(Vtb_buffer_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root___eval_dump_triggers__ico\n"); );
    Vtb_buffer_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_buffer_extra___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_buffer_extra___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_buffer_extra___024root___eval_dump_triggers__act(Vtb_buffer_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root___eval_dump_triggers__act\n"); );
    Vtb_buffer_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_buffer_extra___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
#endif
}

VL_ATTR_COLD void Vtb_buffer_extra___024root___eval_dump_triggers__nba(Vtb_buffer_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root___eval_dump_triggers__nba\n"); );
    Vtb_buffer_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_buffer_extra___024root___dump_triggers__act(vlSelfRef.__VnbaTriggered, "nba"s);
#endif
}

VL_ATTR_COLD void Vtb_buffer_extra___024root___eval_dump_triggers__obs(Vtb_buffer_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root___eval_dump_triggers__obs\n"); );
    Vtb_buffer_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vtb_buffer_extra___024root___eval_dump_triggers__react(Vtb_buffer_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root___eval_dump_triggers__react\n"); );
    Vtb_buffer_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vtb_buffer_extra___024root___eval_final(Vtb_buffer_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root___eval_final\n"); );
    Vtb_buffer_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_buffer_extra___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_buffer_extra___024root___trigger_anySet__stl(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD bool Vtb_buffer_extra___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root___trigger_anySet__stl\n"); );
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

bool Vtb_buffer_extra___024root___trigger_anySet__ico(const VlUnpacked<QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_buffer_extra___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root___dump_triggers__ico\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_buffer_extra___024root___trigger_anySet__ico(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'ico' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

bool Vtb_buffer_extra___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_buffer_extra___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_buffer_extra___024root___trigger_anySet__act(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: @(negedge tb_buffer_extra.arst_n)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 1U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 1 is active: @(posedge tb_buffer_extra.clk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 2U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 2 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_buffer_extra___024root___ctor_var_reset(Vtb_buffer_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root___ctor_var_reset\n"); );
    Vtb_buffer_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    const uint64_t __VscopeHash = VL_MURMUR64_HASH(vlSelf->vlNamep);
    vlSelf->tb_buffer_extra__DOT__output_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10580526309165971211ull);
    vlSelf->tb_buffer_extra__DOT__u_mux_controller__DOT__ready_o = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 11012340301862124891ull);
    vlSelf->tb_buffer_extra__DOT__u_mux_controller__DOT__data_o = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 10694559655884645856ull);
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__priority_p_i[__Vi0] = VL_SCOPED_RAND_RESET_I(3, __VscopeHash, 1809881846151777484ull);
    }
    vlSelf->tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__rr_ptr_d = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 8756528432856606891ull);
    vlSelf->tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__rr_ptr_q = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 14464522217361394007ull);
    vlSelf->tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__arbiter_grant = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 5957092258524593554ull);
    vlSelf->tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_req = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 3012626926289680047ull);
    vlSelf->tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_grant = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 450938721248173043ull);
    vlSelf->tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__demux_out = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 14095230165151443549ull);
    vlSelf->tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__demux_valid = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 3294415939027855562ull);
    for (int __Vi0 = 0; __Vi0 < 2; ++__Vi0) {
        vlSelf->tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_data_q[__Vi0] = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 16537351121167085694ull);
    }
    for (int __Vi0 = 0; __Vi0 < 2; ++__Vi0) {
        vlSelf->tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_valid_q[__Vi0] = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 2696918256954164365ull);
    }
    for (int __Vi0 = 0; __Vi0 < 2; ++__Vi0) {
        vlSelf->tb_buffer_extra__DOT__u_mux_pipe__DOT__gen_pipe__DOT__pipe_q[__Vi0] = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 3871799484271671716ull);
    }
    for (int __Vi0 = 0; __Vi0 < 16; ++__Vi0) {
        vlSelf->tb_buffer_extra__DOT__u_instruction_buffer__DOT__ram_q[__Vi0] = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 5541124095497167827ull);
    }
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
    vlSelf->__Vtrigprevexpr___TOP__tb_buffer_extra__DOT__arst_n__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_buffer_extra__DOT__clk__0 = 0;
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VnbaTriggered[__Vi0] = 0;
    }
    vlSelf->__Vi = 0;
    for (int __Vi0 = 0; __Vi0 < 7; ++__Vi0) {
        vlSelf->__Vm_traceActivity[__Vi0] = 0;
    }
}
