// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_cdc_extra.h for the primary calling header

#include "Vtb_cdc_extra__pch.h"

void Vtb_cdc_extra___024root___timing_ready(Vtb_cdc_extra___024root* vlSelf);

VL_ATTR_COLD void Vtb_cdc_extra___024root___eval_static(Vtb_cdc_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root___eval_static\n"); );
    Vtb_cdc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    {
        // Inlined CFunc: _eval_static__TOP
        vlSelfRef.tb_cdc_extra__DOT__wclk = 0U;
        vlSelfRef.tb_cdc_extra__DOT__rclk = 0U;
        vlSelfRef.tb_cdc_extra__DOT__warst_n = 0U;
        vlSelfRef.tb_cdc_extra__DOT__rarst_n = 0U;
        vlSelfRef.tb_cdc_extra__DOT__stream_in = 0U;
        vlSelfRef.tb_cdc_extra__DOT__enable_in = 0U;
        vlSelfRef.tb_cdc_extra__DOT__bus_in = 0U;
        vlSelfRef.tb_cdc_extra__DOT__write_pulse = 0U;
        vlSelfRef.tb_cdc_extra__DOT__saw_read_pulse = 0U;
    }
    vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_extra__DOT__rclk__0 = 0U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_extra__DOT__warst_n__0 = 0U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_extra__DOT__wclk__0 = 0U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_extra__DOT__rarst_n__0 = 0U;
    Vtb_cdc_extra___024root___timing_ready(vlSelf);
    do {
        vlSelfRef.__VactTriggeredAcc[vlSelfRef.__Vi] 
            = vlSelfRef.__VactTriggered[vlSelfRef.__Vi];
        vlSelfRef.__Vi = ((IData)(1U) + vlSelfRef.__Vi);
    } while ((0U >= vlSelfRef.__Vi));
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cdc_extra___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vtb_cdc_extra___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in);

VL_ATTR_COLD bool Vtb_cdc_extra___024root___eval_stl(Vtb_cdc_extra___024root* vlSelf, CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root___eval_stl\n"); );
    Vtb_cdc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VstlExecute;
    // Body
    vlSelfRef.__VstlTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VstlTriggered[0U]) 
                                     | (IData)((IData)(firstIteration)));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_cdc_extra___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
    }
#endif
    __VstlExecute = Vtb_cdc_extra___024root___trigger_anySet__stl(vlSelfRef.__VstlTriggered);
    if (__VstlExecute) {
        {
            // Inlined CFunc: _eval_body__stl
            if ((1ULL & vlSelfRef.__VstlTriggered[0U])) {
                {
                    // Inlined CFunc: _stl_sequent__TOP__0
                    vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_data_d 
                        = ((0x0000ff00U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_data_q) 
                                           << 8U)) 
                           | (IData)(vlSelfRef.tb_cdc_extra__DOT__stream_in));
                    vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_data_d 
                        = ((0x0000ff00U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_data_q) 
                                           << 8U)) 
                           | (IData)(vlSelfRef.tb_cdc_extra__DOT__stream_in));
                    vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_en_d 
                        = ((0x0000ff00U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_en_q) 
                                           << 8U)) 
                           | (IData)(vlSelfRef.tb_cdc_extra__DOT__enable_in));
                    vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_d 
                        = ((2U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                  << 1U)) | (IData)(vlSelfRef.tb_cdc_extra__DOT__enable_in));
                    vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_en_d 
                        = ((2U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_en_q) 
                                  << 1U)) | (IData)(vlSelfRef.tb_cdc_extra__DOT__enable_in));
                    vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_d 
                        = ((2U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                  << 1U)) | (IData)(vlSelfRef.tb_cdc_extra__DOT__enable_in));
                    vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__rising_edge 
                        = ((~ (IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__u_edge_detector__DOT__data_stream_q)) 
                           & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                              >> 1U));
                    vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__rising_edge 
                        = ((~ (IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__u_edge_detector__DOT__data_stream_q)) 
                           & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                              >> 1U));
                    vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__u_acknowledge_sync__DOT__sync_d 
                        = ((2U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__u_acknowledge_sync__DOT__sync_q) 
                                  << 1U)) | (IData)(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__acknowledge_toggle_q));
                    vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__u_request_sync__DOT__sync_d 
                        = ((2U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__u_request_sync__DOT__sync_q) 
                                  << 1U)) | (IData)(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__request_toggle_q));
                    vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__wack_o 
                        = ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__request_toggle_q) 
                           == (1U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__u_acknowledge_sync__DOT__sync_q) 
                                     >> 1U)));
                }
            }
        }
    }
    return (__VstlExecute);
}

VL_ATTR_COLD void Vtb_cdc_extra___024root___eval_dump_triggers__stl(Vtb_cdc_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root___eval_dump_triggers__stl\n"); );
    Vtb_cdc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_cdc_extra___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cdc_extra___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_cdc_extra___024root___eval_dump_triggers__ico(Vtb_cdc_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root___eval_dump_triggers__ico\n"); );
    Vtb_cdc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_cdc_extra___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cdc_extra___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_cdc_extra___024root___eval_dump_triggers__act(Vtb_cdc_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root___eval_dump_triggers__act\n"); );
    Vtb_cdc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_cdc_extra___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
#endif
}

VL_ATTR_COLD void Vtb_cdc_extra___024root___eval_dump_triggers__nba(Vtb_cdc_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root___eval_dump_triggers__nba\n"); );
    Vtb_cdc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_cdc_extra___024root___dump_triggers__act(vlSelfRef.__VnbaTriggered, "nba"s);
#endif
}

VL_ATTR_COLD void Vtb_cdc_extra___024root___eval_dump_triggers__obs(Vtb_cdc_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root___eval_dump_triggers__obs\n"); );
    Vtb_cdc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vtb_cdc_extra___024root___eval_dump_triggers__react(Vtb_cdc_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root___eval_dump_triggers__react\n"); );
    Vtb_cdc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vtb_cdc_extra___024root___eval_final(Vtb_cdc_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root___eval_final\n"); );
    Vtb_cdc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cdc_extra___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_cdc_extra___024root___trigger_anySet__stl(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD bool Vtb_cdc_extra___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root___trigger_anySet__stl\n"); );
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

bool Vtb_cdc_extra___024root___trigger_anySet__ico(const VlUnpacked<QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cdc_extra___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root___dump_triggers__ico\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_cdc_extra___024root___trigger_anySet__ico(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'ico' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

bool Vtb_cdc_extra___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cdc_extra___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_cdc_extra___024root___trigger_anySet__act(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: @(posedge tb_cdc_extra.rclk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 1U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 1 is active: @(negedge tb_cdc_extra.warst_n)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 2U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 2 is active: @(posedge tb_cdc_extra.wclk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 3U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 3 is active: @(negedge tb_cdc_extra.rarst_n)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 4U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 4 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_cdc_extra___024root___ctor_var_reset(Vtb_cdc_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root___ctor_var_reset\n"); );
    Vtb_cdc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    const uint64_t __VscopeHash = VL_MURMUR64_HASH(vlSelf->vlNamep);
    vlSelf->tb_cdc_extra__DOT__u_bus_sync__DOT__wack_o = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8505277519637804873ull);
    vlSelf->tb_cdc_extra__DOT__u_bus_sync__DOT__request_toggle_q = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15781411106535417987ull);
    vlSelf->tb_cdc_extra__DOT__u_bus_sync__DOT__request_seen_q = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5997785865142038527ull);
    vlSelf->tb_cdc_extra__DOT__u_bus_sync__DOT__acknowledge_toggle_q = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10550399486707544345ull);
    vlSelf->tb_cdc_extra__DOT__u_bus_sync__DOT__write_data_q = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 16467157868278131564ull);
    vlSelf->tb_cdc_extra__DOT__u_bus_sync__DOT__read_data_q = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 18364761102215655018ull);
    vlSelf->tb_cdc_extra__DOT__u_bus_sync__DOT__pulse_q = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1741082755326281277ull);
    vlSelf->tb_cdc_extra__DOT__u_bus_sync__DOT__u_acknowledge_sync__DOT__sync_q = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 13484802516404623589ull);
    vlSelf->tb_cdc_extra__DOT__u_bus_sync__DOT__u_acknowledge_sync__DOT__sync_d = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 12213857270735861098ull);
    vlSelf->tb_cdc_extra__DOT__u_bus_sync__DOT__u_request_sync__DOT__sync_q = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 8631638785226756430ull);
    vlSelf->tb_cdc_extra__DOT__u_bus_sync__DOT__u_request_sync__DOT__sync_d = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 9720906818341169762ull);
    vlSelf->tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_data_q = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 10927283566192011238ull);
    vlSelf->tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_data_d = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 12375747741381285312ull);
    vlSelf->tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_en_q = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 13599069735140099063ull);
    vlSelf->tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_en_d = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 13394821598964681379ull);
    vlSelf->tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__rising_edge = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1818480752225404994ull);
    vlSelf->tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__feed_back_q = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 15392536419665825017ull);
    vlSelf->tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__u_edge_detector__DOT__data_stream_q = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12272301442368848817ull);
    vlSelf->tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 3926548909250791793ull);
    vlSelf->tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_d = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 5342371443486357848ull);
    vlSelf->tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_data_q = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 5073907923177919538ull);
    vlSelf->tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_data_d = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 10782167972852239083ull);
    vlSelf->tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_en_q = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 9787134435284799113ull);
    vlSelf->tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_en_d = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 190674202087414710ull);
    vlSelf->tb_cdc_extra__DOT__u_async_ff_en__DOT__rising_edge = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4911332608338219867ull);
    vlSelf->tb_cdc_extra__DOT__u_async_ff_en__DOT__u_edge_detector__DOT__data_stream_q = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6902279423020603053ull);
    vlSelf->tb_cdc_extra__DOT__u_async_ff_en__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 2185804361789126870ull);
    vlSelf->tb_cdc_extra__DOT__u_async_ff_en__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_d = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 16088143417967339863ull);
    vlSelf->__Vdly__tb_cdc_extra__DOT__u_bus_sync__DOT__request_seen_q = 0;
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
    vlSelf->__Vtrigprevexpr___TOP__tb_cdc_extra__DOT__rclk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_cdc_extra__DOT__warst_n__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_cdc_extra__DOT__wclk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_cdc_extra__DOT__rarst_n__0 = 0;
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VnbaTriggered[__Vi0] = 0;
    }
    vlSelf->__Vi = 0;
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->__Vm_traceActivity[__Vi0] = 0;
    }
}
