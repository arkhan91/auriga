// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_async_ff.h for the primary calling header

#include "Vtb_async_ff__pch.h"

VlCoroutine Vtb_async_ff___024root___eval_initial__TOP__Vtiming__0(Vtb_async_ff___024root* vlSelf);
VlCoroutine Vtb_async_ff___024root___eval_initial__TOP__Vtiming__1(Vtb_async_ff___024root* vlSelf);
VlCoroutine Vtb_async_ff___024root___eval_initial__TOP__Vtiming__2(Vtb_async_ff___024root* vlSelf);

void Vtb_async_ff___024root___eval_initial(Vtb_async_ff___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_async_ff___024root___eval_initial\n"); );
    Vtb_async_ff__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_async_ff___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    Vtb_async_ff___024root___eval_initial__TOP__Vtiming__1(vlSelf);
    Vtb_async_ff___024root___eval_initial__TOP__Vtiming__2(vlSelf);
}

void Vtb_async_ff___024root___eval_sample(Vtb_async_ff___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_async_ff___024root___eval_sample\n"); );
    Vtb_async_ff__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_async_ff___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

bool Vtb_async_ff___024root___eval_ico(Vtb_async_ff___024root* vlSelf, CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_async_ff___024root___eval_ico\n"); );
    Vtb_async_ff__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VicoTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VicoTriggered[0U]) 
                                     | (IData)((IData)(firstIteration)));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_async_ff___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
    }
#endif
    return (0U);
}

void Vtb_async_ff___024root___timing_ready(Vtb_async_ff___024root* vlSelf);
void Vtb_async_ff___024root___trigger_orInto__act_vec_vec(VlUnpacked<QData/*63:0*/, 1> &out, const VlUnpacked<QData/*63:0*/, 1> &in);
#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_async_ff___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG
bool Vtb_async_ff___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in);
void Vtb_async_ff___024root___timing_resume(Vtb_async_ff___024root* vlSelf);

bool Vtb_async_ff___024root___eval_act(Vtb_async_ff___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_async_ff___024root___eval_act\n"); );
    Vtb_async_ff__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VactExecute;
    // Body
    {
        // Inlined CFunc: _eval_triggers_vec__act
        vlSelfRef.__VactTriggered[0U] = (QData)((IData)(
                                                        ((vlSelfRef.__VdlySched.awaitingCurrentTime() 
                                                          << 4U) 
                                                         | (((((IData)(vlSelfRef.tb_async_ff__DOT__rclk) 
                                                               & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_async_ff__DOT__rclk__0))) 
                                                              << 3U) 
                                                             | (((~ (IData)(vlSelfRef.tb_async_ff__DOT__rarst_n)) 
                                                                 & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_async_ff__DOT__rarst_n__0)) 
                                                                << 2U)) 
                                                            | ((((IData)(vlSelfRef.tb_async_ff__DOT__wclk) 
                                                                 & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_async_ff__DOT__wclk__0))) 
                                                                << 1U) 
                                                               | ((~ (IData)(vlSelfRef.tb_async_ff__DOT__warst_n)) 
                                                                  & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_async_ff__DOT__warst_n__0)))))));
        vlSelfRef.__Vtrigprevexpr___TOP__tb_async_ff__DOT__warst_n__0 
            = vlSelfRef.tb_async_ff__DOT__warst_n;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_async_ff__DOT__wclk__0 
            = vlSelfRef.tb_async_ff__DOT__wclk;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_async_ff__DOT__rarst_n__0 
            = vlSelfRef.tb_async_ff__DOT__rarst_n;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_async_ff__DOT__rclk__0 
            = vlSelfRef.tb_async_ff__DOT__rclk;
    }
    Vtb_async_ff___024root___timing_ready(vlSelf);
    Vtb_async_ff___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VactTriggered, vlSelfRef.__VactTriggeredAcc);
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_async_ff___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
    }
#endif
    Vtb_async_ff___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VnbaTriggered, vlSelfRef.__VactTriggered);
    __VactExecute = Vtb_async_ff___024root___trigger_anySet__act(vlSelfRef.__VactTriggered);
    if (__VactExecute) {
        vlSelfRef.__VactTriggeredAcc.fill(0ULL);
        Vtb_async_ff___024root___timing_resume(vlSelf);
    }
    return (__VactExecute);
}

bool Vtb_async_ff___024root___eval_inact(Vtb_async_ff___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_async_ff___024root___eval_inact\n"); );
    Vtb_async_ff__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VinactExecute;
    // Body
    __VinactExecute = vlSelfRef.__VdlySched.awaitingZeroDelay();
    if (__VinactExecute) {
        VL_FATAL_MT("tb_async_ff.sv", 3, "", "ZERODLY: Design Verilated with '--no-sched-zero-delay', but #0 delay executed at runtime");
    }
    return (__VinactExecute);
}

void Vtb_async_ff___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 1> &out);

bool Vtb_async_ff___024root___eval_nba(Vtb_async_ff___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_async_ff___024root___eval_nba\n"); );
    Vtb_async_ff__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = Vtb_async_ff___024root___trigger_anySet__act(vlSelfRef.__VnbaTriggered);
    if (__VnbaExecute) {
        {
            // Inlined CFunc: _eval_body__nba
            if ((0x000000000000000cULL & vlSelfRef.__VnbaTriggered[0U])) {
                {
                    // Inlined CFunc: _nba_sequent__TOP__0
                    vlSelfRef.tb_async_ff__DOT__u_async_ff__DOT__sync_q 
                        = ((IData)(vlSelfRef.tb_async_ff__DOT__rarst_n)
                            ? ((0x0000ff00U & ((IData)(vlSelfRef.tb_async_ff__DOT__u_async_ff__DOT__sync_q) 
                                               << 8U)) 
                               | (IData)(vlSelfRef.tb_async_ff__DOT__u_async_ff__DOT__sync_w))
                            : 0U);
                }
            }
            if ((3ULL & vlSelfRef.__VnbaTriggered[0U])) {
                {
                    // Inlined CFunc: _nba_sequent__TOP__1
                    vlSelfRef.tb_async_ff__DOT__u_async_ff__DOT__sync_w 
                        = ((IData)(vlSelfRef.tb_async_ff__DOT__warst_n)
                            ? (IData)(vlSelfRef.tb_async_ff__DOT__stream_in)
                            : 0U);
                }
            }
        }
        Vtb_async_ff___024root___trigger_clear__act(vlSelfRef.__VnbaTriggered);
    }
    return (__VnbaExecute);
}

bool Vtb_async_ff___024root___eval_obs(Vtb_async_ff___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_async_ff___024root___eval_obs\n"); );
    Vtb_async_ff__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vtb_async_ff___024root___eval_react(Vtb_async_ff___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_async_ff___024root___eval_react\n"); );
    Vtb_async_ff__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

void Vtb_async_ff___024root___eval_postponed(Vtb_async_ff___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_async_ff___024root___eval_postponed\n"); );
    Vtb_async_ff__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

void Vtb_async_ff___024root____VbeforeTrig_h9dd53966__0(Vtb_async_ff___024root* vlSelf, const char* __VeventDescription);

VlCoroutine Vtb_async_ff___024root___eval_initial__TOP__Vtiming__0(Vtb_async_ff___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_async_ff___024root___eval_initial__TOP__Vtiming__0\n"); );
    Vtb_async_ff__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ tb_async_ff__DOT__unnamedblk1_1__DOT____Vrepeat0;
    tb_async_ff__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ tb_async_ff__DOT__unnamedblk1_2__DOT____Vrepeat1;
    tb_async_ff__DOT__unnamedblk1_2__DOT____Vrepeat1 = 0;
    // Body
    vlSymsp->_vm_contextp__->dumpfile("wave.vcd"s);
    vlSymsp->_traceDumpOpen();
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_async_ff.sv", 
                                         27);
    vlSelfRef.tb_async_ff__DOT__warst_n = 1U;
    vlSelfRef.tb_async_ff__DOT__rarst_n = 1U;
    vlSelfRef.tb_async_ff__DOT__stream_in = 0xa5U;
    tb_async_ff__DOT__unnamedblk1_1__DOT____Vrepeat0 = 6U;
    if (VL_UNLIKELY(((0U != (0x000000ffU & ((IData)(vlSelfRef.tb_async_ff__DOT__u_async_ff__DOT__sync_q) 
                                            >> 8U)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_async_ff.sv:29: Assertion failed in %m: Read-domain reset failed to clear output\n",3, 'M',vlSymsp->name(),"tb_async_ff", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_async_ff.sv", 29, "", false);
    }
    while (VL_LTS_III(32, 0U, tb_async_ff__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_async_ff___024root____VbeforeTrig_h9dd53966__0(vlSelf, 
                                                           "@(posedge tb_async_ff.rclk)");
        co_await vlSelfRef.__VtrigSched_h9dd53966__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_async_ff.rclk)", 
                                                             "tb_async_ff.sv", 
                                                             34);
        tb_async_ff__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (tb_async_ff__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_async_ff.sv", 
                                         35);
    if (VL_UNLIKELY(((0xa5U != (0x000000ffU & ((IData)(vlSelfRef.tb_async_ff__DOT__u_async_ff__DOT__sync_q) 
                                               >> 8U)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_async_ff.sv:37: Assertion failed in %m: First CDC transfer mismatch: expected A5, got %h\n",4, 'M',vlSymsp->name(),"tb_async_ff", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000)
                     , '#',8,(0x000000ffU & ((IData)(vlSelfRef.tb_async_ff__DOT__u_async_ff__DOT__sync_q) 
                                             >> 8U)));
        VL_STOP_MT("tb_async_ff.sv", 37, "", false);
    }
    vlSelfRef.tb_async_ff__DOT__stream_in = 0x3cU;
    tb_async_ff__DOT__unnamedblk1_2__DOT____Vrepeat1 = 6U;
    while (VL_LTS_III(32, 0U, tb_async_ff__DOT__unnamedblk1_2__DOT____Vrepeat1)) {
        Vtb_async_ff___024root____VbeforeTrig_h9dd53966__0(vlSelf, 
                                                           "@(posedge tb_async_ff.rclk)");
        co_await vlSelfRef.__VtrigSched_h9dd53966__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_async_ff.rclk)", 
                                                             "tb_async_ff.sv", 
                                                             40);
        tb_async_ff__DOT__unnamedblk1_2__DOT____Vrepeat1 
            = (tb_async_ff__DOT__unnamedblk1_2__DOT____Vrepeat1 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_async_ff.sv", 
                                         41);
    if (VL_UNLIKELY(((0x3cU != (0x000000ffU & ((IData)(vlSelfRef.tb_async_ff__DOT__u_async_ff__DOT__sync_q) 
                                               >> 8U)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_async_ff.sv:43: Assertion failed in %m: Second CDC transfer mismatch: expected 3C, got %h\n",4, 'M',vlSymsp->name(),"tb_async_ff", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000)
                     , '#',8,(0x000000ffU & ((IData)(vlSelfRef.tb_async_ff__DOT__u_async_ff__DOT__sync_q) 
                                             >> 8U)));
        VL_STOP_MT("tb_async_ff.sv", 43, "", false);
    }
    vlSelfRef.tb_async_ff__DOT__rarst_n = 0U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_async_ff.sv", 
                                         46);
    if (VL_UNLIKELY(((0U != (0x000000ffU & ((IData)(vlSelfRef.tb_async_ff__DOT__u_async_ff__DOT__sync_q) 
                                            >> 8U)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_async_ff.sv:48: Assertion failed in %m: Asynchronous read reset failed to clear output\n",3, 'M',vlSymsp->name(),"tb_async_ff", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_async_ff.sv", 48, "", false);
    }
    VL_WRITEF_NX("PASS: tb_async_ff (different clocks, data transfer, read reset)\n",0);
    VL_FINISH_MT("tb_async_ff.sv", 51, "");
    co_return;
}

VlCoroutine Vtb_async_ff___024root___eval_initial__TOP__Vtiming__1(Vtb_async_ff___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_async_ff___024root___eval_initial__TOP__Vtiming__1\n"); );
    Vtb_async_ff__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (VL_LIKELY(!vlSymsp->_vm_contextp__->gotFinish())) {
        co_await vlSelfRef.__VdlySched.delay(0x0000000000001b58ULL, 
                                             nullptr, 
                                             "tb_async_ff.sv", 
                                             12);
        vlSelfRef.tb_async_ff__DOT__rclk = (1U & (~ (IData)(vlSelfRef.tb_async_ff__DOT__rclk)));
    }
    co_return;
}

VlCoroutine Vtb_async_ff___024root___eval_initial__TOP__Vtiming__2(Vtb_async_ff___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_async_ff___024root___eval_initial__TOP__Vtiming__2\n"); );
    Vtb_async_ff__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (VL_LIKELY(!vlSymsp->_vm_contextp__->gotFinish())) {
        co_await vlSelfRef.__VdlySched.delay(0x0000000000001388ULL, 
                                             nullptr, 
                                             "tb_async_ff.sv", 
                                             11);
        vlSelfRef.tb_async_ff__DOT__wclk = (1U & (~ (IData)(vlSelfRef.tb_async_ff__DOT__wclk)));
    }
    co_return;
}

bool Vtb_async_ff___024root___trigger_anySet__ico(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_async_ff___024root___trigger_anySet__ico\n"); );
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

bool Vtb_async_ff___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_async_ff___024root___trigger_anySet__act\n"); );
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

void Vtb_async_ff___024root___timing_ready(Vtb_async_ff___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_async_ff___024root___timing_ready\n"); );
    Vtb_async_ff__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((8ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VtrigSched_h9dd53966__0.ready("@(posedge tb_async_ff.rclk)");
    }
}

void Vtb_async_ff___024root___timing_resume(Vtb_async_ff___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_async_ff___024root___timing_resume\n"); );
    Vtb_async_ff__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VtrigSched_h9dd53966__0.moveToResumeQueue(
                                                          "@(posedge tb_async_ff.rclk)");
    vlSelfRef.__VtrigSched_h9dd53966__0.resume("@(posedge tb_async_ff.rclk)");
    if ((0x0000000000000010ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VdlySched.resume();
    }
}

void Vtb_async_ff___024root___trigger_orInto__act_vec_vec(VlUnpacked<QData/*63:0*/, 1> &out, const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_async_ff___024root___trigger_orInto__act_vec_vec\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = (out[n] | in[n]);
        n = ((IData)(1U) + n);
    } while ((0U >= n));
}

void Vtb_async_ff___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 1> &out) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_async_ff___024root___trigger_clear__act\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = 0ULL;
        n = ((IData)(1U) + n);
    } while ((1U > n));
}

void Vtb_async_ff___024root____VbeforeTrig_h9dd53966__0(Vtb_async_ff___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_async_ff___024root____VbeforeTrig_h9dd53966__0\n"); );
    Vtb_async_ff__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 1> __VTmp;
    // Body
    __VTmp[0U] = (QData)((IData)((((IData)(vlSelfRef.tb_async_ff__DOT__rclk) 
                                   & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_async_ff__DOT__rclk__0))) 
                                  << 3U)));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_async_ff__DOT__rclk__0 
        = vlSelfRef.tb_async_ff__DOT__rclk;
    if ((8ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_h9dd53966__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h9dd53966__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
}

#ifdef VL_DEBUG
void Vtb_async_ff___024root___eval_debug_assertions(Vtb_async_ff___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_async_ff___024root___eval_debug_assertions\n"); );
    Vtb_async_ff__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
