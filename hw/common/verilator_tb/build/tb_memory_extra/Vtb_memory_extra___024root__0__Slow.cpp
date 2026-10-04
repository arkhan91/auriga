// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_memory_extra.h for the primary calling header

#include "Vtb_memory_extra__pch.h"

void Vtb_memory_extra___024root___timing_ready(Vtb_memory_extra___024root* vlSelf);

VL_ATTR_COLD void Vtb_memory_extra___024root___eval_static(Vtb_memory_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root___eval_static\n"); );
    Vtb_memory_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    {
        // Inlined CFunc: _eval_static__TOP
        vlSelfRef.tb_memory_extra__DOT__wclk = 0U;
        vlSelfRef.tb_memory_extra__DOT__rclk = 0U;
        vlSelfRef.tb_memory_extra__DOT__rst_n = 0U;
        vlSelfRef.tb_memory_extra__DOT__write_enable = 0U;
        vlSelfRef.tb_memory_extra__DOT__read_enable = 0U;
        vlSelfRef.tb_memory_extra__DOT__write_data = 0U;
        vlSelfRef.tb_memory_extra__DOT__memory_clk = 0U;
        vlSelfRef.tb_memory_extra__DOT__memory_write_enable = 0U;
        vlSelfRef.tb_memory_extra__DOT__memory_read_enable = 0U;
        vlSelfRef.tb_memory_extra__DOT__memory_address = 0U;
        vlSelfRef.tb_memory_extra__DOT__memory_write_data = 0U;
        vlSelfRef.tb_memory_extra__DOT__fifo_write_enable = 0U;
        vlSelfRef.tb_memory_extra__DOT__fifo_write_data = 0U;
        const uint64_t __VscopeHash = VL_MURMUR64_HASH(vlSelf->vlNamep);
        vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__gray_to_bin__Vstatic__i = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 1252273971373749787ull);
    }
    vlSelfRef.__Vm_traceActivity[1U] = 1U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_memory_extra__DOT__memory_clk__0 = 0U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_memory_extra__DOT__rst_n__0 = 0U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_memory_extra__DOT__wclk__0 = 0U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_memory_extra__DOT__rclk__0 = 0U;
    Vtb_memory_extra___024root___timing_ready(vlSelf);
    do {
        vlSelfRef.__VactTriggeredAcc[vlSelfRef.__Vi] 
            = vlSelfRef.__VactTriggered[vlSelfRef.__Vi];
        vlSelfRef.__Vi = ((IData)(1U) + vlSelfRef.__Vi);
    } while ((0U >= vlSelfRef.__Vi));
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_memory_extra___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vtb_memory_extra___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in);

VL_ATTR_COLD bool Vtb_memory_extra___024root___eval_stl(Vtb_memory_extra___024root* vlSelf, CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root___eval_stl\n"); );
    Vtb_memory_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VstlExecute;
    // Body
    vlSelfRef.__VstlTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VstlTriggered[0U]) 
                                     | (IData)((IData)(firstIteration)));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_memory_extra___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
    }
#endif
    __VstlExecute = Vtb_memory_extra___024root___trigger_anySet__stl(vlSelfRef.__VstlTriggered);
    if (__VstlExecute) {
        {
            // Inlined CFunc: _eval_body__stl
            if ((1ULL & vlSelfRef.__VstlTriggered[0U])) {
                {
                    // Inlined CFunc: _stl_sequent__TOP__0
                    if ((0U == (IData)(vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__cstate))) {
                        if (vlSelfRef.tb_memory_extra__DOT__fifo_write_enable) {
                            vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__wptr_en = 1U;
                            vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__nstate = 2U;
                        } else {
                            vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__wptr_en = 0U;
                            vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__nstate 
                                = vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__cstate;
                        }
                    } else if ((2U == (IData)(vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__cstate))) {
                        vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__wptr_en 
                            = vlSelfRef.tb_memory_extra__DOT__fifo_write_enable;
                        vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__nstate 
                            = ((3U == (IData)(vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__wptr))
                                ? 1U : ((IData)(vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__cstate) 
                                        & (- (IData)(
                                                     (3U 
                                                      != (IData)(vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__rptr))))));
                    } else {
                        vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__wptr_en = 0U;
                        vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__nstate 
                            = vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__cstate;
                    }
                    vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__empty 
                        = ((IData)(vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__rd_ptr_gray) 
                           == (IData)(vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__wr_ptr_gray_sync));
                    vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__full 
                        = ((IData)(vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__wr_ptr_gray) 
                           == ((6U & ((~ ((IData)(vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__rd_ptr_gray_sync) 
                                          >> 1U)) << 1U)) 
                               | (1U & (IData)(vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__rd_ptr_gray_sync))));
                }
                {
                    // Inlined CFunc: __Vm_traceActivitySetAll
                    vlSelfRef.__Vm_traceActivity[0U] = 1U;
                    vlSelfRef.__Vm_traceActivity[1U] = 1U;
                    vlSelfRef.__Vm_traceActivity[2U] = 1U;
                    vlSelfRef.__Vm_traceActivity[3U] = 1U;
                    vlSelfRef.__Vm_traceActivity[4U] = 1U;
                    vlSelfRef.__Vm_traceActivity[5U] = 1U;
                    vlSelfRef.__Vm_traceActivity[6U] = 1U;
                    vlSelfRef.__Vm_traceActivity[7U] = 1U;
                }
            }
        }
    }
    return (__VstlExecute);
}

VL_ATTR_COLD void Vtb_memory_extra___024root___eval_dump_triggers__stl(Vtb_memory_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root___eval_dump_triggers__stl\n"); );
    Vtb_memory_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_memory_extra___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_memory_extra___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_memory_extra___024root___eval_dump_triggers__ico(Vtb_memory_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root___eval_dump_triggers__ico\n"); );
    Vtb_memory_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_memory_extra___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_memory_extra___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_memory_extra___024root___eval_dump_triggers__act(Vtb_memory_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root___eval_dump_triggers__act\n"); );
    Vtb_memory_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_memory_extra___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
#endif
}

VL_ATTR_COLD void Vtb_memory_extra___024root___eval_dump_triggers__nba(Vtb_memory_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root___eval_dump_triggers__nba\n"); );
    Vtb_memory_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_memory_extra___024root___dump_triggers__act(vlSelfRef.__VnbaTriggered, "nba"s);
#endif
}

VL_ATTR_COLD void Vtb_memory_extra___024root___eval_dump_triggers__obs(Vtb_memory_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root___eval_dump_triggers__obs\n"); );
    Vtb_memory_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vtb_memory_extra___024root___eval_dump_triggers__react(Vtb_memory_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root___eval_dump_triggers__react\n"); );
    Vtb_memory_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vtb_memory_extra___024root___eval_final(Vtb_memory_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root___eval_final\n"); );
    Vtb_memory_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_memory_extra___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_memory_extra___024root___trigger_anySet__stl(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD bool Vtb_memory_extra___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root___trigger_anySet__stl\n"); );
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

bool Vtb_memory_extra___024root___trigger_anySet__ico(const VlUnpacked<QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_memory_extra___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root___dump_triggers__ico\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_memory_extra___024root___trigger_anySet__ico(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'ico' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

bool Vtb_memory_extra___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_memory_extra___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_memory_extra___024root___trigger_anySet__act(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: @(posedge tb_memory_extra.memory_clk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 1U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 1 is active: @(negedge tb_memory_extra.rst_n)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 2U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 2 is active: @(posedge tb_memory_extra.wclk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 3U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 3 is active: @(posedge tb_memory_extra.rclk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 4U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 4 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_memory_extra___024root___ctor_var_reset(Vtb_memory_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root___ctor_var_reset\n"); );
    Vtb_memory_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    const uint64_t __VscopeHash = VL_MURMUR64_HASH(vlSelf->vlNamep);
    vlSelf->tb_memory_extra__DOT__read_data = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 1772181059875147483ull);
    vlSelf->tb_memory_extra__DOT__dp_read_data = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 13580481050783879852ull);
    vlSelf->tb_memory_extra__DOT__u_fifo_scd__DOT__fifo_almost_full_o = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1646663756710293056ull);
    vlSelf->tb_memory_extra__DOT__u_fifo_scd__DOT__overflow_o = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8515192086724911199ull);
    vlSelf->tb_memory_extra__DOT__u_fifo_scd__DOT__rdata_o = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 4736873467624320546ull);
    vlSelf->tb_memory_extra__DOT__u_fifo_scd__DOT__fifo_almost_empty_o = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15767977899274065232ull);
    vlSelf->tb_memory_extra__DOT__u_fifo_scd__DOT__underflow_o = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4191822568063683506ull);
    vlSelf->tb_memory_extra__DOT__u_fifo_scd__DOT__rptr = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 14246695398124607859ull);
    vlSelf->tb_memory_extra__DOT__u_fifo_scd__DOT__wptr = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 6244959484999369351ull);
    vlSelf->tb_memory_extra__DOT__u_fifo_scd__DOT__cstate = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 9234663430070292861ull);
    vlSelf->tb_memory_extra__DOT__u_fifo_scd__DOT__nstate = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 14943621039641161561ull);
    vlSelf->tb_memory_extra__DOT__u_fifo_scd__DOT__wptr_en = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2917764795127981494ull);
    for (int __Vi0 = 0; __Vi0 < 2; ++__Vi0) {
        vlSelf->tb_memory_extra__DOT__u_dp_memory__DOT__dp_ram[__Vi0] = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 2767719343427175176ull);
    }
    for (int __Vi0 = 0; __Vi0 < 2; ++__Vi0) {
        vlSelf->tb_memory_extra__DOT__u_sram__DOT__ram[__Vi0] = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 116990610813441224ull);
    }
    vlSelf->tb_memory_extra__DOT__u_sram__DOT__raddr_q = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 12112497619531901834ull);
    vlSelf->tb_memory_extra__DOT__u_async_fifo__DOT__full = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2337853581972992550ull);
    vlSelf->tb_memory_extra__DOT__u_async_fifo__DOT__empty = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5900416119307884350ull);
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->tb_memory_extra__DOT__u_async_fifo__DOT__fifo_mem[__Vi0] = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 13553422456011120424ull);
    }
    vlSelf->tb_memory_extra__DOT__u_async_fifo__DOT__wr_ptr = VL_SCOPED_RAND_RESET_I(3, __VscopeHash, 17244047714201459388ull);
    vlSelf->tb_memory_extra__DOT__u_async_fifo__DOT__wr_ptr_gray = VL_SCOPED_RAND_RESET_I(3, __VscopeHash, 7285310024207513163ull);
    vlSelf->tb_memory_extra__DOT__u_async_fifo__DOT__wr_ptr_gray_sync = VL_SCOPED_RAND_RESET_I(3, __VscopeHash, 3180115255809658565ull);
    vlSelf->tb_memory_extra__DOT__u_async_fifo__DOT__rd_ptr = VL_SCOPED_RAND_RESET_I(3, __VscopeHash, 4093608874450651131ull);
    vlSelf->tb_memory_extra__DOT__u_async_fifo__DOT__rd_ptr_gray = VL_SCOPED_RAND_RESET_I(3, __VscopeHash, 6695978193077760312ull);
    vlSelf->tb_memory_extra__DOT__u_async_fifo__DOT__rd_ptr_gray_sync = VL_SCOPED_RAND_RESET_I(3, __VscopeHash, 11453308579256198188ull);
    vlSelf->__Vdly__tb_memory_extra__DOT__u_async_fifo__DOT__wr_ptr = 0;
    vlSelf->__VdlyVal__tb_memory_extra__DOT__u_async_fifo__DOT__fifo_mem__v0 = 0;
    vlSelf->__VdlyDim0__tb_memory_extra__DOT__u_async_fifo__DOT__fifo_mem__v0 = 0;
    vlSelf->__VdlySet__tb_memory_extra__DOT__u_async_fifo__DOT__fifo_mem__v0 = 0;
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
    vlSelf->__Vtrigprevexpr___TOP__tb_memory_extra__DOT__memory_clk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_memory_extra__DOT__rst_n__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_memory_extra__DOT__wclk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_memory_extra__DOT__rclk__0 = 0;
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VnbaTriggered[__Vi0] = 0;
    }
    vlSelf->__Vi = 0;
    for (int __Vi0 = 0; __Vi0 < 8; ++__Vi0) {
        vlSelf->__Vm_traceActivity[__Vi0] = 0;
    }
}
