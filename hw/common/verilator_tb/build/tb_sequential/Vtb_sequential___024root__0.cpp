// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_sequential.h for the primary calling header

#include "Vtb_sequential__pch.h"

VlCoroutine Vtb_sequential___024root___eval_initial__TOP__Vtiming__0(Vtb_sequential___024root* vlSelf);
VlCoroutine Vtb_sequential___024root___eval_initial__TOP__Vtiming__1(Vtb_sequential___024root* vlSelf);

void Vtb_sequential___024root___eval_initial(Vtb_sequential___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sequential___024root___eval_initial\n"); );
    Vtb_sequential__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_sequential___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    Vtb_sequential___024root___eval_initial__TOP__Vtiming__1(vlSelf);
}

void Vtb_sequential___024root___eval_sample(Vtb_sequential___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sequential___024root___eval_sample\n"); );
    Vtb_sequential__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_sequential___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

bool Vtb_sequential___024root___eval_ico(Vtb_sequential___024root* vlSelf, CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sequential___024root___eval_ico\n"); );
    Vtb_sequential__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VicoTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VicoTriggered[0U]) 
                                     | (IData)((IData)(firstIteration)));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_sequential___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
    }
#endif
    return (0U);
}

void Vtb_sequential___024root___timing_ready(Vtb_sequential___024root* vlSelf);
void Vtb_sequential___024root___trigger_orInto__act_vec_vec(VlUnpacked<QData/*63:0*/, 1> &out, const VlUnpacked<QData/*63:0*/, 1> &in);
#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_sequential___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG
bool Vtb_sequential___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in);
void Vtb_sequential___024root___timing_resume(Vtb_sequential___024root* vlSelf);

bool Vtb_sequential___024root___eval_act(Vtb_sequential___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sequential___024root___eval_act\n"); );
    Vtb_sequential__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VactExecute;
    // Body
    {
        // Inlined CFunc: _eval_triggers_vec__act
        vlSelfRef.__VactTriggered[0U] = (QData)((IData)(
                                                        ((vlSelfRef.__VdlySched.awaitingCurrentTime() 
                                                          << 2U) 
                                                         | ((((IData)(vlSelfRef.tb_sequential__DOT__clk) 
                                                              & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_sequential__DOT__clk__0))) 
                                                             << 1U) 
                                                            | ((~ (IData)(vlSelfRef.tb_sequential__DOT__arst_n)) 
                                                               & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_sequential__DOT__arst_n__0))))));
        vlSelfRef.__Vtrigprevexpr___TOP__tb_sequential__DOT__arst_n__0 
            = vlSelfRef.tb_sequential__DOT__arst_n;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_sequential__DOT__clk__0 
            = vlSelfRef.tb_sequential__DOT__clk;
    }
    Vtb_sequential___024root___timing_ready(vlSelf);
    Vtb_sequential___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VactTriggered, vlSelfRef.__VactTriggeredAcc);
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_sequential___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
    }
#endif
    Vtb_sequential___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VnbaTriggered, vlSelfRef.__VactTriggered);
    __VactExecute = Vtb_sequential___024root___trigger_anySet__act(vlSelfRef.__VactTriggered);
    if (__VactExecute) {
        vlSelfRef.__VactTriggeredAcc.fill(0ULL);
        Vtb_sequential___024root___timing_resume(vlSelf);
        {
            // Inlined CFunc: _eval_body__act
            if ((6ULL & vlSelfRef.__VactTriggered[0U])) {
                {
                    // Inlined CFunc: _act_comb__TOP__0
                    vlSelfRef.tb_sequential__DOT__u_sync_ff__DOT__sync_d 
                        = ((6U & ((IData)(vlSelfRef.tb_sequential__DOT__u_sync_ff__DOT__sync_q) 
                                  << 1U)) | (IData)(vlSelfRef.tb_sequential__DOT__sync_input));
                }
            }
        }
    }
    return (__VactExecute);
}

bool Vtb_sequential___024root___eval_inact(Vtb_sequential___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sequential___024root___eval_inact\n"); );
    Vtb_sequential__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VinactExecute;
    // Body
    __VinactExecute = vlSelfRef.__VdlySched.awaitingZeroDelay();
    if (__VinactExecute) {
        VL_FATAL_MT("tb_sequential.sv", 3, "", "ZERODLY: Design Verilated with '--no-sched-zero-delay', but #0 delay executed at runtime");
    }
    return (__VinactExecute);
}

void Vtb_sequential___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 1> &out);

bool Vtb_sequential___024root___eval_nba(Vtb_sequential___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sequential___024root___eval_nba\n"); );
    Vtb_sequential__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = Vtb_sequential___024root___trigger_anySet__act(vlSelfRef.__VnbaTriggered);
    if (__VnbaExecute) {
        {
            // Inlined CFunc: _eval_body__nba
            if ((3ULL & vlSelfRef.__VnbaTriggered[0U])) {
                {
                    // Inlined CFunc: _nba_sequent__TOP__0
                    if (vlSelfRef.tb_sequential__DOT__arst_n) {
                        vlSelfRef.tb_sequential__DOT__u_counter__DOT__cnt_q 
                            = ((IData)(vlSelfRef.tb_sequential__DOT__counter_enable)
                                ? (IData)(vlSelfRef.tb_sequential__DOT__u_counter__DOT__cnt_d)
                                : (IData)(vlSelfRef.tb_sequential__DOT__u_counter__DOT__cnt_q));
                        vlSelfRef.tb_sequential__DOT__u_sync_ff__DOT__sync_q 
                            = vlSelfRef.tb_sequential__DOT__u_sync_ff__DOT__sync_d;
                    } else {
                        vlSelfRef.tb_sequential__DOT__u_counter__DOT__cnt_q = 0U;
                        vlSelfRef.tb_sequential__DOT__u_sync_ff__DOT__sync_q = 0U;
                    }
                    vlSelfRef.tb_sequential__DOT__u_counter__DOT__cnt_d 
                        = (0x0000000fU & (((IData)(1U) 
                                           + (IData)(vlSelfRef.tb_sequential__DOT__u_counter__DOT__cnt_q)) 
                                          & (- (IData)(
                                                       (5U 
                                                        != (IData)(vlSelfRef.tb_sequential__DOT__u_counter__DOT__cnt_q))))));
                }
                vlSelfRef.__Vm_traceActivity[1U] = 1U;
            }
            if ((7ULL & vlSelfRef.__VnbaTriggered[0U])) {
                {
                    // Inlined CFunc: _act_comb__TOP__0
                    vlSelfRef.tb_sequential__DOT__u_sync_ff__DOT__sync_d 
                        = ((6U & ((IData)(vlSelfRef.tb_sequential__DOT__u_sync_ff__DOT__sync_q) 
                                  << 1U)) | (IData)(vlSelfRef.tb_sequential__DOT__sync_input));
                }
            }
        }
        Vtb_sequential___024root___trigger_clear__act(vlSelfRef.__VnbaTriggered);
    }
    return (__VnbaExecute);
}

bool Vtb_sequential___024root___eval_obs(Vtb_sequential___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sequential___024root___eval_obs\n"); );
    Vtb_sequential__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vtb_sequential___024root___eval_react(Vtb_sequential___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sequential___024root___eval_react\n"); );
    Vtb_sequential__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

void Vtb_sequential___024root___eval_postponed(Vtb_sequential___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sequential___024root___eval_postponed\n"); );
    Vtb_sequential__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

void Vtb_sequential___024root____VbeforeTrig_haa3ee7d5__0(Vtb_sequential___024root* vlSelf, const char* __VeventDescription);

VlCoroutine Vtb_sequential___024root___eval_initial__TOP__Vtiming__0(Vtb_sequential___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sequential___024root___eval_initial__TOP__Vtiming__0\n"); );
    Vtb_sequential__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSymsp->_vm_contextp__->dumpfile("wave.vcd"s);
    vlSymsp->_traceDumpOpen();
    Vtb_sequential___024root____VbeforeTrig_haa3ee7d5__0(vlSelf, 
                                                         "@(posedge tb_sequential.clk)");
    co_await vlSelfRef.__VtrigSched_haa3ee7d5__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_sequential.clk)", 
                                                         "tb_sequential.sv", 
                                                         28);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_sequential.sv", 
                                         29);
    vlSelfRef.tb_sequential__DOT__arst_n = 1U;
    vlSelfRef.tb_sequential__DOT__counter_enable = 1U;
    if (VL_UNLIKELY(((IData)(((0U != (7U & (IData)(vlSelfRef.tb_sequential__DOT__u_counter__DOT__cnt_q))) 
                              | ((IData)(vlSelfRef.tb_sequential__DOT__u_sync_ff__DOT__sync_q) 
                                 >> 2U)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_sequential.sv:38: Assertion failed in %m: Asynchronous reset did not initialize outputs\n",3, 'M',vlSymsp->name(),"tb_sequential", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_sequential.sv", 38, "", false);
    }
    Vtb_sequential___024root____VbeforeTrig_haa3ee7d5__0(vlSelf, 
                                                         "@(posedge tb_sequential.clk)");
    co_await vlSelfRef.__VtrigSched_haa3ee7d5__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_sequential.clk)", 
                                                         "tb_sequential.sv", 
                                                         28);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_sequential.sv", 
                                         29);
    if (VL_UNLIKELY(((1U != (7U & (IData)(vlSelfRef.tb_sequential__DOT__u_counter__DOT__cnt_q)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_sequential.sv:44: Assertion failed in %m: Counter failed to increment from zero\n",3, 'M',vlSymsp->name(),"tb_sequential", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_sequential.sv", 44, "", false);
    }
    Vtb_sequential___024root____VbeforeTrig_haa3ee7d5__0(vlSelf, 
                                                         "@(posedge tb_sequential.clk)");
    co_await vlSelfRef.__VtrigSched_haa3ee7d5__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_sequential.clk)", 
                                                         "tb_sequential.sv", 
                                                         28);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_sequential.sv", 
                                         29);
    vlSelfRef.tb_sequential__DOT__counter_enable = 0U;
    if (VL_UNLIKELY(((2U != (7U & (IData)(vlSelfRef.tb_sequential__DOT__u_counter__DOT__cnt_q)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_sequential.sv:47: Assertion failed in %m: Counter failed to increment to two\n",3, 'M',vlSymsp->name(),"tb_sequential", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_sequential.sv", 47, "", false);
    }
    Vtb_sequential___024root____VbeforeTrig_haa3ee7d5__0(vlSelf, 
                                                         "@(posedge tb_sequential.clk)");
    co_await vlSelfRef.__VtrigSched_haa3ee7d5__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_sequential.clk)", 
                                                         "tb_sequential.sv", 
                                                         28);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_sequential.sv", 
                                         29);
    if (VL_UNLIKELY(((2U != (7U & (IData)(vlSelfRef.tb_sequential__DOT__u_counter__DOT__cnt_q)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_sequential.sv:52: Assertion failed in %m: Counter changed while disabled\n",3, 'M',vlSymsp->name(),"tb_sequential", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_sequential.sv", 52, "", false);
    }
    vlSelfRef.tb_sequential__DOT__counter_enable = 1U;
    Vtb_sequential___024root____VbeforeTrig_haa3ee7d5__0(vlSelf, 
                                                         "@(posedge tb_sequential.clk)");
    co_await vlSelfRef.__VtrigSched_haa3ee7d5__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_sequential.clk)", 
                                                         "tb_sequential.sv", 
                                                         28);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_sequential.sv", 
                                         29);
    if (VL_UNLIKELY(((3U != (7U & (IData)(vlSelfRef.tb_sequential__DOT__u_counter__DOT__cnt_q)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_sequential.sv:57: Assertion failed in %m: Counter failed to resume after enable\n",3, 'M',vlSymsp->name(),"tb_sequential", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_sequential.sv", 57, "", false);
    }
    Vtb_sequential___024root____VbeforeTrig_haa3ee7d5__0(vlSelf, 
                                                         "@(posedge tb_sequential.clk)");
    co_await vlSelfRef.__VtrigSched_haa3ee7d5__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_sequential.clk)", 
                                                         "tb_sequential.sv", 
                                                         28);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_sequential.sv", 
                                         29);
    if (VL_UNLIKELY(((4U != (7U & (IData)(vlSelfRef.tb_sequential__DOT__u_counter__DOT__cnt_q)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_sequential.sv:60: Assertion failed in %m: Counter failed to reach depth minus one\n",3, 'M',vlSymsp->name(),"tb_sequential", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_sequential.sv", 60, "", false);
    }
    Vtb_sequential___024root____VbeforeTrig_haa3ee7d5__0(vlSelf, 
                                                         "@(posedge tb_sequential.clk)");
    co_await vlSelfRef.__VtrigSched_haa3ee7d5__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_sequential.clk)", 
                                                         "tb_sequential.sv", 
                                                         28);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_sequential.sv", 
                                         29);
    if (VL_UNLIKELY(((5U != (7U & (IData)(vlSelfRef.tb_sequential__DOT__u_counter__DOT__cnt_q)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_sequential.sv:63: Assertion failed in %m: Counter failed to reach depth\n",3, 'M',vlSymsp->name(),"tb_sequential", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_sequential.sv", 63, "", false);
    }
    Vtb_sequential___024root____VbeforeTrig_haa3ee7d5__0(vlSelf, 
                                                         "@(posedge tb_sequential.clk)");
    co_await vlSelfRef.__VtrigSched_haa3ee7d5__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_sequential.clk)", 
                                                         "tb_sequential.sv", 
                                                         28);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_sequential.sv", 
                                         29);
    if (VL_UNLIKELY(((0U != (7U & (IData)(vlSelfRef.tb_sequential__DOT__u_counter__DOT__cnt_q)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_sequential.sv:66: Assertion failed in %m: Counter failed to wrap at depth\n",3, 'M',vlSymsp->name(),"tb_sequential", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_sequential.sv", 66, "", false);
    }
    vlSelfRef.tb_sequential__DOT__sync_input = 1U;
    Vtb_sequential___024root____VbeforeTrig_haa3ee7d5__0(vlSelf, 
                                                         "@(posedge tb_sequential.clk)");
    co_await vlSelfRef.__VtrigSched_haa3ee7d5__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_sequential.clk)", 
                                                         "tb_sequential.sv", 
                                                         28);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_sequential.sv", 
                                         29);
    if (VL_UNLIKELY(((4U & (IData)(vlSelfRef.tb_sequential__DOT__u_sync_ff__DOT__sync_q))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_sequential.sv:71: Assertion failed in %m: Synchronizer propagated input before all stages\n",3, 'M',vlSymsp->name(),"tb_sequential", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_sequential.sv", 71, "", false);
    }
    Vtb_sequential___024root____VbeforeTrig_haa3ee7d5__0(vlSelf, 
                                                         "@(posedge tb_sequential.clk)");
    co_await vlSelfRef.__VtrigSched_haa3ee7d5__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_sequential.clk)", 
                                                         "tb_sequential.sv", 
                                                         28);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_sequential.sv", 
                                         29);
    if (VL_UNLIKELY(((4U & (IData)(vlSelfRef.tb_sequential__DOT__u_sync_ff__DOT__sync_q))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_sequential.sv:74: Assertion failed in %m: Synchronizer propagated input before all stages\n",3, 'M',vlSymsp->name(),"tb_sequential", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_sequential.sv", 74, "", false);
    }
    Vtb_sequential___024root____VbeforeTrig_haa3ee7d5__0(vlSelf, 
                                                         "@(posedge tb_sequential.clk)");
    co_await vlSelfRef.__VtrigSched_haa3ee7d5__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_sequential.clk)", 
                                                         "tb_sequential.sv", 
                                                         28);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_sequential.sv", 
                                         29);
    if (VL_UNLIKELY(((1U & (~ ((IData)(vlSelfRef.tb_sequential__DOT__u_sync_ff__DOT__sync_q) 
                               >> 2U)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_sequential.sv:77: Assertion failed in %m: Synchronizer failed to propagate input through all stages\n",3, 'M',vlSymsp->name(),"tb_sequential", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_sequential.sv", 77, "", false);
    }
    vlSelfRef.tb_sequential__DOT__sync_input = 0U;
    Vtb_sequential___024root____VbeforeTrig_haa3ee7d5__0(vlSelf, 
                                                         "@(posedge tb_sequential.clk)");
    co_await vlSelfRef.__VtrigSched_haa3ee7d5__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_sequential.clk)", 
                                                         "tb_sequential.sv", 
                                                         28);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_sequential.sv", 
                                         29);
    Vtb_sequential___024root____VbeforeTrig_haa3ee7d5__0(vlSelf, 
                                                         "@(posedge tb_sequential.clk)");
    co_await vlSelfRef.__VtrigSched_haa3ee7d5__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_sequential.clk)", 
                                                         "tb_sequential.sv", 
                                                         28);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_sequential.sv", 
                                         29);
    Vtb_sequential___024root____VbeforeTrig_haa3ee7d5__0(vlSelf, 
                                                         "@(posedge tb_sequential.clk)");
    co_await vlSelfRef.__VtrigSched_haa3ee7d5__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_sequential.clk)", 
                                                         "tb_sequential.sv", 
                                                         28);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_sequential.sv", 
                                         29);
    if (VL_UNLIKELY(((4U & (IData)(vlSelfRef.tb_sequential__DOT__u_sync_ff__DOT__sync_q))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_sequential.sv:84: Assertion failed in %m: Synchronizer failed to propagate falling input\n",3, 'M',vlSymsp->name(),"tb_sequential", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_sequential.sv", 84, "", false);
    }
    vlSelfRef.tb_sequential__DOT__arst_n = 0U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_sequential.sv", 
                                         87);
    if (VL_UNLIKELY(((IData)(((0U != (7U & (IData)(vlSelfRef.tb_sequential__DOT__u_counter__DOT__cnt_q))) 
                              | ((IData)(vlSelfRef.tb_sequential__DOT__u_sync_ff__DOT__sync_q) 
                                 >> 2U)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_sequential.sv:89: Assertion failed in %m: Asynchronous reset did not clear outputs immediately\n",3, 'M',vlSymsp->name(),"tb_sequential", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_sequential.sv", 89, "", false);
    }
    VL_WRITEF_NX("PASS: tb_sequential (counter enable/wrap, 3-stage synchronizer, reset)\n",0);
    VL_FINISH_MT("tb_sequential.sv", 92, "");
    co_return;
}

VlCoroutine Vtb_sequential___024root___eval_initial__TOP__Vtiming__1(Vtb_sequential___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sequential___024root___eval_initial__TOP__Vtiming__1\n"); );
    Vtb_sequential__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (VL_LIKELY(!vlSymsp->_vm_contextp__->gotFinish())) {
        co_await vlSelfRef.__VdlySched.delay(0x0000000000001388ULL, 
                                             nullptr, 
                                             "tb_sequential.sv", 
                                             11);
        vlSelfRef.tb_sequential__DOT__clk = (1U & (~ (IData)(vlSelfRef.tb_sequential__DOT__clk)));
    }
    co_return;
}

bool Vtb_sequential___024root___trigger_anySet__ico(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sequential___024root___trigger_anySet__ico\n"); );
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

bool Vtb_sequential___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sequential___024root___trigger_anySet__act\n"); );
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

void Vtb_sequential___024root___timing_ready(Vtb_sequential___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sequential___024root___timing_ready\n"); );
    Vtb_sequential__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((2ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VtrigSched_haa3ee7d5__0.ready("@(posedge tb_sequential.clk)");
    }
}

void Vtb_sequential___024root___timing_resume(Vtb_sequential___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sequential___024root___timing_resume\n"); );
    Vtb_sequential__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VtrigSched_haa3ee7d5__0.moveToResumeQueue(
                                                          "@(posedge tb_sequential.clk)");
    vlSelfRef.__VtrigSched_haa3ee7d5__0.resume("@(posedge tb_sequential.clk)");
    if ((4ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VdlySched.resume();
    }
}

void Vtb_sequential___024root___trigger_orInto__act_vec_vec(VlUnpacked<QData/*63:0*/, 1> &out, const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sequential___024root___trigger_orInto__act_vec_vec\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = (out[n] | in[n]);
        n = ((IData)(1U) + n);
    } while ((0U >= n));
}

void Vtb_sequential___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 1> &out) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sequential___024root___trigger_clear__act\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = 0ULL;
        n = ((IData)(1U) + n);
    } while ((1U > n));
}

void Vtb_sequential___024root____VbeforeTrig_haa3ee7d5__0(Vtb_sequential___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sequential___024root____VbeforeTrig_haa3ee7d5__0\n"); );
    Vtb_sequential__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 1> __VTmp;
    // Body
    __VTmp[0U] = (QData)((IData)((((IData)(vlSelfRef.tb_sequential__DOT__clk) 
                                   & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_sequential__DOT__clk__0))) 
                                  << 1U)));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_sequential__DOT__clk__0 
        = vlSelfRef.tb_sequential__DOT__clk;
    if ((2ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_haa3ee7d5__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_haa3ee7d5__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_haa3ee7d5__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_haa3ee7d5__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_haa3ee7d5__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_haa3ee7d5__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_haa3ee7d5__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_haa3ee7d5__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_haa3ee7d5__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_haa3ee7d5__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_haa3ee7d5__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_haa3ee7d5__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_haa3ee7d5__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_haa3ee7d5__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
}

#ifdef VL_DEBUG
void Vtb_sequential___024root___eval_debug_assertions(Vtb_sequential___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sequential___024root___eval_debug_assertions\n"); );
    Vtb_sequential__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
