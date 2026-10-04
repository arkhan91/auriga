// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_utility_extra.h for the primary calling header

#include "Vtb_utility_extra__pch.h"

VlCoroutine Vtb_utility_extra___024root___eval_initial__TOP__Vtiming__0(Vtb_utility_extra___024root* vlSelf);
VlCoroutine Vtb_utility_extra___024root___eval_initial__TOP__Vtiming__1(Vtb_utility_extra___024root* vlSelf);
VlCoroutine Vtb_utility_extra___024root___eval_initial__TOP__Vtiming__2(Vtb_utility_extra___024root* vlSelf);

void Vtb_utility_extra___024root___eval_initial(Vtb_utility_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_utility_extra___024root___eval_initial\n"); );
    Vtb_utility_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_utility_extra___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    Vtb_utility_extra___024root___eval_initial__TOP__Vtiming__1(vlSelf);
    Vtb_utility_extra___024root___eval_initial__TOP__Vtiming__2(vlSelf);
}

void Vtb_utility_extra___024root___eval_sample(Vtb_utility_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_utility_extra___024root___eval_sample\n"); );
    Vtb_utility_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_utility_extra___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

bool Vtb_utility_extra___024root___eval_ico(Vtb_utility_extra___024root* vlSelf, CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_utility_extra___024root___eval_ico\n"); );
    Vtb_utility_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VicoTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VicoTriggered[0U]) 
                                     | (IData)((IData)(firstIteration)));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_utility_extra___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
    }
#endif
    return (0U);
}

void Vtb_utility_extra___024root___timing_ready(Vtb_utility_extra___024root* vlSelf);
void Vtb_utility_extra___024root___trigger_orInto__act_vec_vec(VlUnpacked<QData/*63:0*/, 1> &out, const VlUnpacked<QData/*63:0*/, 1> &in);
#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_utility_extra___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG
bool Vtb_utility_extra___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in);
void Vtb_utility_extra___024root___timing_resume(Vtb_utility_extra___024root* vlSelf);

bool Vtb_utility_extra___024root___eval_act(Vtb_utility_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_utility_extra___024root___eval_act\n"); );
    Vtb_utility_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VactExecute;
    // Body
    {
        // Inlined CFunc: _eval_triggers_vec__act
        vlSelfRef.__VactTriggered[0U] = (QData)((IData)(
                                                        ((vlSelfRef.__VdlySched.awaitingCurrentTime() 
                                                          << 2U) 
                                                         | ((((IData)(vlSelfRef.tb_utility_extra__DOT__clk) 
                                                              & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_utility_extra__DOT__clk__0))) 
                                                             << 1U) 
                                                            | ((~ (IData)(vlSelfRef.tb_utility_extra__DOT__arst_n)) 
                                                               & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_utility_extra__DOT__arst_n__0))))));
        vlSelfRef.__Vtrigprevexpr___TOP__tb_utility_extra__DOT__arst_n__0 
            = vlSelfRef.tb_utility_extra__DOT__arst_n;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_utility_extra__DOT__clk__0 
            = vlSelfRef.tb_utility_extra__DOT__clk;
    }
    Vtb_utility_extra___024root___timing_ready(vlSelf);
    Vtb_utility_extra___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VactTriggered, vlSelfRef.__VactTriggeredAcc);
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_utility_extra___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
    }
#endif
    Vtb_utility_extra___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VnbaTriggered, vlSelfRef.__VactTriggered);
    __VactExecute = Vtb_utility_extra___024root___trigger_anySet__act(vlSelfRef.__VactTriggered);
    if (__VactExecute) {
        vlSelfRef.__VactTriggeredAcc.fill(0ULL);
        Vtb_utility_extra___024root___timing_resume(vlSelf);
    }
    return (__VactExecute);
}

bool Vtb_utility_extra___024root___eval_inact(Vtb_utility_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_utility_extra___024root___eval_inact\n"); );
    Vtb_utility_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VinactExecute;
    // Body
    __VinactExecute = vlSelfRef.__VdlySched.awaitingZeroDelay();
    if (__VinactExecute) {
        VL_FATAL_MT("tb_utility_extra.sv", 3, "", "ZERODLY: Design Verilated with '--no-sched-zero-delay', but #0 delay executed at runtime");
    }
    return (__VinactExecute);
}

void Vtb_utility_extra___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 1> &out);

bool Vtb_utility_extra___024root___eval_nba(Vtb_utility_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_utility_extra___024root___eval_nba\n"); );
    Vtb_utility_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = Vtb_utility_extra___024root___trigger_anySet__act(vlSelfRef.__VnbaTriggered);
    if (__VnbaExecute) {
        {
            // Inlined CFunc: _eval_body__nba
            if ((3ULL & vlSelfRef.__VnbaTriggered[0U])) {
                {
                    // Inlined CFunc: _nba_sequent__TOP__0
                    if (vlSelfRef.tb_utility_extra__DOT__arst_n) {
                        if (vlSelfRef.tb_utility_extra__DOT__enable) {
                            vlSelfRef.tb_utility_extra__DOT__u_lfsr_poly_07__DOT__state_q 
                                = ((0x000000feU & ((IData)(vlSelfRef.tb_utility_extra__DOT__u_lfsr_poly_07__DOT__state_q) 
                                                   << 1U)) 
                                   | (IData)(vlSelfRef.tb_utility_extra__DOT__u_lfsr_poly_07__DOT__feedback));
                            vlSelfRef.tb_utility_extra__DOT__u_lfsr_poly_1d__DOT__state_q 
                                = ((0x000000feU & ((IData)(vlSelfRef.tb_utility_extra__DOT__u_lfsr_poly_1d__DOT__state_q) 
                                                   << 1U)) 
                                   | (IData)(vlSelfRef.tb_utility_extra__DOT__u_lfsr_poly_1d__DOT__feedback));
                        }
                    } else {
                        vlSelfRef.tb_utility_extra__DOT__u_lfsr_poly_07__DOT__state_q = 0xdeU;
                        vlSelfRef.tb_utility_extra__DOT__u_lfsr_poly_1d__DOT__state_q = 0xdeU;
                    }
                    vlSelfRef.tb_utility_extra__DOT__u_lfsr_poly_07__DOT__feedback 
                        = (1U & VL_REDXOR_32((7U & (IData)(vlSelfRef.tb_utility_extra__DOT__u_lfsr_poly_07__DOT__state_q))));
                    vlSelfRef.tb_utility_extra__DOT__u_lfsr_poly_1d__DOT__feedback 
                        = (1U & VL_REDXOR_32((0x1dU 
                                              & (IData)(vlSelfRef.tb_utility_extra__DOT__u_lfsr_poly_1d__DOT__state_q))));
                }
                vlSelfRef.__Vm_traceActivity[1U] = 1U;
            }
        }
        Vtb_utility_extra___024root___trigger_clear__act(vlSelfRef.__VnbaTriggered);
    }
    return (__VnbaExecute);
}

bool Vtb_utility_extra___024root___eval_obs(Vtb_utility_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_utility_extra___024root___eval_obs\n"); );
    Vtb_utility_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vtb_utility_extra___024root___eval_react(Vtb_utility_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_utility_extra___024root___eval_react\n"); );
    Vtb_utility_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

void Vtb_utility_extra___024root___eval_postponed(Vtb_utility_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_utility_extra___024root___eval_postponed\n"); );
    Vtb_utility_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

void Vtb_utility_extra___024root____VbeforeTrig_h669775aa__0(Vtb_utility_extra___024root* vlSelf, const char* __VeventDescription);

VlCoroutine Vtb_utility_extra___024root___eval_initial__TOP__Vtiming__0(Vtb_utility_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_utility_extra___024root___eval_initial__TOP__Vtiming__0\n"); );
    Vtb_utility_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ tb_utility_extra__DOT__unnamedblk1_1__DOT____Vrepeat0;
    tb_utility_extra__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    // Body
    vlSymsp->_vm_contextp__->dumpfile("wave.vcd"s);
    vlSymsp->_traceDumpOpen();
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_utility_extra.sv", 
                                         40);
    vlSelfRef.tb_utility_extra__DOT__arst_n = 0U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_utility_extra.sv", 
                                         42);
    vlSelfRef.tb_utility_extra__DOT__arst_n = 1U;
    tb_utility_extra__DOT__unnamedblk1_1__DOT____Vrepeat0 = 2U;
    if (VL_UNLIKELY((((0xdeU != (IData)(vlSelfRef.tb_utility_extra__DOT__u_lfsr_poly_1d__DOT__state_q)) 
                      | (0xdeU != (IData)(vlSelfRef.tb_utility_extra__DOT__u_lfsr_poly_07__DOT__state_q)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_utility_extra.sv:44: Assertion failed in %m: LFSR reset seed mismatch: poly1d=%h poly07=%h\n",5, 'M',vlSymsp->name(),"tb_utility_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000)
                     , '#',8,(IData)(vlSelfRef.tb_utility_extra__DOT__u_lfsr_poly_1d__DOT__state_q)
                     , '#',8,vlSelfRef.tb_utility_extra__DOT__u_lfsr_poly_07__DOT__state_q);
        VL_STOP_MT("tb_utility_extra.sv", 44, "", false);
    }
    while (VL_LTS_III(32, 0U, tb_utility_extra__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_utility_extra___024root____VbeforeTrig_h669775aa__0(vlSelf, 
                                                                "@(posedge tb_utility_extra.clk)");
        co_await vlSelfRef.__VtrigSched_h669775aa__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_utility_extra.clk)", 
                                                             "tb_utility_extra.sv", 
                                                             48);
        tb_utility_extra__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (tb_utility_extra__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_utility_extra.sv", 
                                         49);
    vlSelfRef.tb_utility_extra__DOT__enable = 1U;
    if (VL_UNLIKELY((((0xdeU != (IData)(vlSelfRef.tb_utility_extra__DOT__u_lfsr_poly_1d__DOT__state_q)) 
                      | (0xdeU != (IData)(vlSelfRef.tb_utility_extra__DOT__u_lfsr_poly_07__DOT__state_q)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_utility_extra.sv:51: Assertion failed in %m: LFSR advanced while disabled\n",3, 'M',vlSymsp->name(),"tb_utility_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_utility_extra.sv", 51, "", false);
    }
    Vtb_utility_extra___024root____VbeforeTrig_h669775aa__0(vlSelf, 
                                                            "@(posedge tb_utility_extra.clk)");
    co_await vlSelfRef.__VtrigSched_h669775aa__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_utility_extra.clk)", 
                                                         "tb_utility_extra.sv", 
                                                         54);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_utility_extra.sv", 
                                         55);
    if (VL_UNLIKELY((((0xbdU != (IData)(vlSelfRef.tb_utility_extra__DOT__u_lfsr_poly_1d__DOT__state_q)) 
                      | (0xbcU != (IData)(vlSelfRef.tb_utility_extra__DOT__u_lfsr_poly_07__DOT__state_q)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_utility_extra.sv:57: Assertion failed in %m: Polynomial-dependent LFSR step mismatch: poly1d=%h poly07=%h\n",5, 'M',vlSymsp->name(),"tb_utility_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000)
                     , '#',8,(IData)(vlSelfRef.tb_utility_extra__DOT__u_lfsr_poly_1d__DOT__state_q)
                     , '#',8,vlSelfRef.tb_utility_extra__DOT__u_lfsr_poly_07__DOT__state_q);
        VL_STOP_MT("tb_utility_extra.sv", 57, "", false);
    }
    vlSelfRef.tb_utility_extra__DOT__arst_n = 0U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_utility_extra.sv", 
                                         61);
    if (VL_UNLIKELY((((0xdeU != (IData)(vlSelfRef.tb_utility_extra__DOT__u_lfsr_poly_1d__DOT__state_q)) 
                      | (0xdeU != (IData)(vlSelfRef.tb_utility_extra__DOT__u_lfsr_poly_07__DOT__state_q)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_utility_extra.sv:63: Assertion failed in %m: Asynchronous LFSR reset did not reload its parameterized seed\n",3, 'M',vlSymsp->name(),"tb_utility_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_utility_extra.sv", 63, "", false);
    }
    VL_WRITEF_NX("PASS: tb_utility_extra (LFSR seed, enable, taps, and asynchronous reset)\n",0);
    VL_FINISH_MT("tb_utility_extra.sv", 66, "");
    co_return;
}

VlCoroutine Vtb_utility_extra___024root___eval_initial__TOP__Vtiming__1(Vtb_utility_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_utility_extra___024root___eval_initial__TOP__Vtiming__1\n"); );
    Vtb_utility_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    co_await vlSelfRef.__VdlySched.delay(0x0000000000030d40ULL, 
                                         nullptr, "tb_utility_extra.sv", 
                                         70);
    VL_WRITEF_NX("[%0t] %%Fatal: tb_utility_extra.sv:71: Assertion failed in %m: LFSR testbench timed out\n",3, 'M',vlSymsp->name(),"tb_utility_extra", 'T',-9
                 , '#',64,VL_TIME_UNITED_Q(1000));
    VL_STOP_MT("tb_utility_extra.sv", 71, "", false);
    co_return;
}

VlCoroutine Vtb_utility_extra___024root___eval_initial__TOP__Vtiming__2(Vtb_utility_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_utility_extra___024root___eval_initial__TOP__Vtiming__2\n"); );
    Vtb_utility_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (VL_LIKELY(!vlSymsp->_vm_contextp__->gotFinish())) {
        co_await vlSelfRef.__VdlySched.delay(0x0000000000001388ULL, 
                                             nullptr, 
                                             "tb_utility_extra.sv", 
                                             10);
        vlSelfRef.tb_utility_extra__DOT__clk = (1U 
                                                & (~ (IData)(vlSelfRef.tb_utility_extra__DOT__clk)));
    }
    co_return;
}

bool Vtb_utility_extra___024root___trigger_anySet__ico(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_utility_extra___024root___trigger_anySet__ico\n"); );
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

bool Vtb_utility_extra___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_utility_extra___024root___trigger_anySet__act\n"); );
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

void Vtb_utility_extra___024root___timing_ready(Vtb_utility_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_utility_extra___024root___timing_ready\n"); );
    Vtb_utility_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((2ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VtrigSched_h669775aa__0.ready("@(posedge tb_utility_extra.clk)");
    }
}

void Vtb_utility_extra___024root___timing_resume(Vtb_utility_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_utility_extra___024root___timing_resume\n"); );
    Vtb_utility_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VtrigSched_h669775aa__0.moveToResumeQueue(
                                                          "@(posedge tb_utility_extra.clk)");
    vlSelfRef.__VtrigSched_h669775aa__0.resume("@(posedge tb_utility_extra.clk)");
    if ((4ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VdlySched.resume();
    }
}

void Vtb_utility_extra___024root___trigger_orInto__act_vec_vec(VlUnpacked<QData/*63:0*/, 1> &out, const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_utility_extra___024root___trigger_orInto__act_vec_vec\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = (out[n] | in[n]);
        n = ((IData)(1U) + n);
    } while ((0U >= n));
}

void Vtb_utility_extra___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 1> &out) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_utility_extra___024root___trigger_clear__act\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = 0ULL;
        n = ((IData)(1U) + n);
    } while ((1U > n));
}

void Vtb_utility_extra___024root____VbeforeTrig_h669775aa__0(Vtb_utility_extra___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_utility_extra___024root____VbeforeTrig_h669775aa__0\n"); );
    Vtb_utility_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 1> __VTmp;
    // Body
    __VTmp[0U] = (QData)((IData)((((IData)(vlSelfRef.tb_utility_extra__DOT__clk) 
                                   & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_utility_extra__DOT__clk__0))) 
                                  << 1U)));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_utility_extra__DOT__clk__0 
        = vlSelfRef.tb_utility_extra__DOT__clk;
    if ((2ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_h669775aa__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h669775aa__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
}

#ifdef VL_DEBUG
void Vtb_utility_extra___024root___eval_debug_assertions(Vtb_utility_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_utility_extra___024root___eval_debug_assertions\n"); );
    Vtb_utility_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
