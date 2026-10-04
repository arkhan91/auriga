// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_arbiter_extra.h for the primary calling header

#include "Vtb_arbiter_extra__pch.h"

VlCoroutine Vtb_arbiter_extra___024root___eval_initial__TOP__Vtiming__0(Vtb_arbiter_extra___024root* vlSelf);
VlCoroutine Vtb_arbiter_extra___024root___eval_initial__TOP__Vtiming__1(Vtb_arbiter_extra___024root* vlSelf);

void Vtb_arbiter_extra___024root___eval_initial(Vtb_arbiter_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_arbiter_extra___024root___eval_initial\n"); );
    Vtb_arbiter_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_arbiter_extra___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    Vtb_arbiter_extra___024root___eval_initial__TOP__Vtiming__1(vlSelf);
}

void Vtb_arbiter_extra___024root___eval_sample(Vtb_arbiter_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_arbiter_extra___024root___eval_sample\n"); );
    Vtb_arbiter_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_arbiter_extra___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

bool Vtb_arbiter_extra___024root___eval_ico(Vtb_arbiter_extra___024root* vlSelf, CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_arbiter_extra___024root___eval_ico\n"); );
    Vtb_arbiter_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VicoTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VicoTriggered[0U]) 
                                     | (IData)((IData)(firstIteration)));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_arbiter_extra___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
    }
#endif
    return (0U);
}

void Vtb_arbiter_extra___024root___timing_ready(Vtb_arbiter_extra___024root* vlSelf);
void Vtb_arbiter_extra___024root___trigger_orInto__act_vec_vec(VlUnpacked<QData/*63:0*/, 1> &out, const VlUnpacked<QData/*63:0*/, 1> &in);
#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_arbiter_extra___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG
bool Vtb_arbiter_extra___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in);
void Vtb_arbiter_extra___024root___timing_resume(Vtb_arbiter_extra___024root* vlSelf);
void Vtb_arbiter_extra___024root___act_comb__TOP__0(Vtb_arbiter_extra___024root* vlSelf);

bool Vtb_arbiter_extra___024root___eval_act(Vtb_arbiter_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_arbiter_extra___024root___eval_act\n"); );
    Vtb_arbiter_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VactExecute;
    // Body
    {
        // Inlined CFunc: _eval_triggers_vec__act
        vlSelfRef.__VactTriggered[0U] = (QData)((IData)(
                                                        ((vlSelfRef.__VdlySched.awaitingCurrentTime() 
                                                          << 2U) 
                                                         | ((((IData)(vlSelfRef.tb_arbiter_extra__DOT__clk) 
                                                              & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_arbiter_extra__DOT__clk__0))) 
                                                             << 1U) 
                                                            | ((~ (IData)(vlSelfRef.tb_arbiter_extra__DOT__arst_n)) 
                                                               & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_arbiter_extra__DOT__arst_n__0))))));
        vlSelfRef.__Vtrigprevexpr___TOP__tb_arbiter_extra__DOT__arst_n__0 
            = vlSelfRef.tb_arbiter_extra__DOT__arst_n;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_arbiter_extra__DOT__clk__0 
            = vlSelfRef.tb_arbiter_extra__DOT__clk;
    }
    Vtb_arbiter_extra___024root___timing_ready(vlSelf);
    Vtb_arbiter_extra___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VactTriggered, vlSelfRef.__VactTriggeredAcc);
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_arbiter_extra___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
    }
#endif
    Vtb_arbiter_extra___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VnbaTriggered, vlSelfRef.__VactTriggered);
    __VactExecute = Vtb_arbiter_extra___024root___trigger_anySet__act(vlSelfRef.__VactTriggered);
    if (__VactExecute) {
        vlSelfRef.__VactTriggeredAcc.fill(0ULL);
        Vtb_arbiter_extra___024root___timing_resume(vlSelf);
        {
            // Inlined CFunc: _eval_body__act
            if ((6ULL & vlSelfRef.__VactTriggered[0U])) {
                Vtb_arbiter_extra___024root___act_comb__TOP__0(vlSelf);
                vlSelfRef.__Vm_traceActivity[1U] = 1U;
            }
        }
    }
    return (__VactExecute);
}

bool Vtb_arbiter_extra___024root___eval_inact(Vtb_arbiter_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_arbiter_extra___024root___eval_inact\n"); );
    Vtb_arbiter_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VinactExecute;
    // Body
    __VinactExecute = vlSelfRef.__VdlySched.awaitingZeroDelay();
    if (__VinactExecute) {
        VL_FATAL_MT("tb_arbiter_extra.sv", 3, "", "ZERODLY: Design Verilated with '--no-sched-zero-delay', but #0 delay executed at runtime");
    }
    return (__VinactExecute);
}

void Vtb_arbiter_extra___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 1> &out);

bool Vtb_arbiter_extra___024root___eval_nba(Vtb_arbiter_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_arbiter_extra___024root___eval_nba\n"); );
    Vtb_arbiter_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = Vtb_arbiter_extra___024root___trigger_anySet__act(vlSelfRef.__VnbaTriggered);
    if (__VnbaExecute) {
        {
            // Inlined CFunc: _eval_body__nba
            if ((6ULL & vlSelfRef.__VnbaTriggered[0U])) {
                {
                    // Inlined CFunc: _nba_comb__TOP__0
                    vlSelfRef.tb_arbiter_extra__DOT____Vcellinp__u_arbiter__priority_p_i[3U] 
                        = vlSelfRef.tb_arbiter_extra__DOT__weights[3U];
                    vlSelfRef.tb_arbiter_extra__DOT____Vcellinp__u_arbiter__priority_p_i[2U] 
                        = vlSelfRef.tb_arbiter_extra__DOT__weights[2U];
                    vlSelfRef.tb_arbiter_extra__DOT____Vcellinp__u_arbiter__priority_p_i[1U] 
                        = vlSelfRef.tb_arbiter_extra__DOT__weights[1U];
                    vlSelfRef.tb_arbiter_extra__DOT____Vcellinp__u_arbiter__priority_p_i[0U] 
                        = vlSelfRef.tb_arbiter_extra__DOT__weights[0U];
                    vlSelfRef.tb_arbiter_extra__DOT__u_arbiter__DOT__arbiter_grant = 0U;
                    vlSelfRef.tb_arbiter_extra__DOT__grant_valid = 0U;
                    if ((1U & (IData)(vlSelfRef.tb_arbiter_extra__DOT__requests))) {
                        vlSelfRef.tb_arbiter_extra__DOT__u_arbiter__DOT__arbiter_grant 
                            = (1U | (IData)(vlSelfRef.tb_arbiter_extra__DOT__u_arbiter__DOT__arbiter_grant));
                        vlSelfRef.tb_arbiter_extra__DOT__grant_valid = 1U;
                    }
                    if ((1U & (((IData)(vlSelfRef.tb_arbiter_extra__DOT__requests) 
                                >> 1U) & (~ (IData)(vlSelfRef.tb_arbiter_extra__DOT__grant_valid))))) {
                        vlSelfRef.tb_arbiter_extra__DOT__u_arbiter__DOT__arbiter_grant 
                            = (2U | (IData)(vlSelfRef.tb_arbiter_extra__DOT__u_arbiter__DOT__arbiter_grant));
                        vlSelfRef.tb_arbiter_extra__DOT__grant_valid = 1U;
                    }
                    if ((1U & (((IData)(vlSelfRef.tb_arbiter_extra__DOT__requests) 
                                >> 2U) & (~ (IData)(vlSelfRef.tb_arbiter_extra__DOT__grant_valid))))) {
                        vlSelfRef.tb_arbiter_extra__DOT__u_arbiter__DOT__arbiter_grant 
                            = (4U | (IData)(vlSelfRef.tb_arbiter_extra__DOT__u_arbiter__DOT__arbiter_grant));
                        vlSelfRef.tb_arbiter_extra__DOT__grant_valid = 1U;
                    }
                    if ((IData)((((IData)(vlSelfRef.tb_arbiter_extra__DOT__requests) 
                                  >> 3U) & (~ (IData)(vlSelfRef.tb_arbiter_extra__DOT__grant_valid))))) {
                        vlSelfRef.tb_arbiter_extra__DOT__u_arbiter__DOT__arbiter_grant 
                            = (8U | (IData)(vlSelfRef.tb_arbiter_extra__DOT__u_arbiter__DOT__arbiter_grant));
                        vlSelfRef.tb_arbiter_extra__DOT__grant_valid = 1U;
                    }
                }
                vlSelfRef.__Vm_traceActivity[2U] = 1U;
            }
            if ((3ULL & vlSelfRef.__VnbaTriggered[0U])) {
                {
                    // Inlined CFunc: _nba_sequent__TOP__0
                    vlSelfRef.tb_arbiter_extra__DOT__u_counter__DOT__cnt_q 
                        = ((IData)(vlSelfRef.tb_arbiter_extra__DOT__arst_n)
                            ? (IData)(vlSelfRef.tb_arbiter_extra__DOT__u_counter__DOT__cnt_d)
                            : 0U);
                }
                vlSelfRef.__Vm_traceActivity[3U] = 1U;
            }
            if ((7ULL & vlSelfRef.__VnbaTriggered[0U])) {
                {
                    // Inlined CFunc: _nba_comb__TOP__1
                    vlSelfRef.tb_arbiter_extra__DOT__u_counter__DOT__cnt_d 
                        = (0x0000001fU & ((IData)(vlSelfRef.tb_arbiter_extra__DOT__load)
                                           ? (IData)(vlSelfRef.tb_arbiter_extra__DOT__load_data)
                                           : ((IData)(vlSelfRef.tb_arbiter_extra__DOT__count_up)
                                               ? ((IData)(1U) 
                                                  + (IData)(vlSelfRef.tb_arbiter_extra__DOT__u_counter__DOT__cnt_q))
                                               : ((IData)(vlSelfRef.tb_arbiter_extra__DOT__u_counter__DOT__cnt_q) 
                                                  - (IData)(1U)))));
                }
            }
        }
        Vtb_arbiter_extra___024root___trigger_clear__act(vlSelfRef.__VnbaTriggered);
    }
    return (__VnbaExecute);
}

bool Vtb_arbiter_extra___024root___eval_obs(Vtb_arbiter_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_arbiter_extra___024root___eval_obs\n"); );
    Vtb_arbiter_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vtb_arbiter_extra___024root___eval_react(Vtb_arbiter_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_arbiter_extra___024root___eval_react\n"); );
    Vtb_arbiter_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

void Vtb_arbiter_extra___024root___eval_postponed(Vtb_arbiter_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_arbiter_extra___024root___eval_postponed\n"); );
    Vtb_arbiter_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

void Vtb_arbiter_extra___024root____VbeforeTrig_hc1b4503f__0(Vtb_arbiter_extra___024root* vlSelf, const char* __VeventDescription);

VlCoroutine Vtb_arbiter_extra___024root___eval_initial__TOP__Vtiming__0(Vtb_arbiter_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_arbiter_extra___024root___eval_initial__TOP__Vtiming__0\n"); );
    Vtb_arbiter_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSymsp->_vm_contextp__->dumpfile("wave.vcd"s);
    vlSymsp->_traceDumpOpen();
    vlSelfRef.tb_arbiter_extra__DOT__weights[0U] = 1U;
    vlSelfRef.tb_arbiter_extra__DOT__weights[1U] = 1U;
    vlSelfRef.tb_arbiter_extra__DOT__weights[2U] = 1U;
    vlSelfRef.tb_arbiter_extra__DOT__weights[3U] = 1U;
    Vtb_arbiter_extra___024root____VbeforeTrig_hc1b4503f__0(vlSelf, 
                                                            "@(posedge tb_arbiter_extra.clk)");
    co_await vlSelfRef.__VtrigSched_hc1b4503f__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_arbiter_extra.clk)", 
                                                         "tb_arbiter_extra.sv", 
                                                         39);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_arbiter_extra.sv", 
                                         40);
    vlSelfRef.tb_arbiter_extra__DOT__arst_n = 1U;
    vlSelfRef.tb_arbiter_extra__DOT__requests = 0U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_arbiter_extra.sv", 
                                         53);
    if (VL_UNLIKELY((((IData)(vlSelfRef.tb_arbiter_extra__DOT__grant_valid) 
                      | (0U != (IData)(vlSelfRef.tb_arbiter_extra__DOT__u_arbiter__DOT__arbiter_grant)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_arbiter_extra.sv:55: Assertion failed in %m: Arbiter granted with no active requests\n",3, 'M',vlSymsp->name(),"tb_arbiter_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_arbiter_extra.sv", 55, "", false);
    }
    vlSelfRef.tb_arbiter_extra__DOT__requests = 0x0aU;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_arbiter_extra.sv", 
                                         58);
    if (VL_UNLIKELY(((1U & ((~ (IData)(vlSelfRef.tb_arbiter_extra__DOT__grant_valid)) 
                            | (2U != (IData)(vlSelfRef.tb_arbiter_extra__DOT__u_arbiter__DOT__arbiter_grant))))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_arbiter_extra.sv:60: Assertion failed in %m: Fixed-priority arbiter selected wrong requester: %b\n",4, 'M',vlSymsp->name(),"tb_arbiter_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000)
                     , '#',4,(IData)(vlSelfRef.tb_arbiter_extra__DOT__u_arbiter__DOT__arbiter_grant));
        VL_STOP_MT("tb_arbiter_extra.sv", 60, "", false);
    }
    vlSelfRef.tb_arbiter_extra__DOT__requests = 4U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_arbiter_extra.sv", 
                                         63);
    if (VL_UNLIKELY(((4U != (IData)(vlSelfRef.tb_arbiter_extra__DOT__u_arbiter__DOT__arbiter_grant))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_arbiter_extra.sv:65: Assertion failed in %m: Arbiter failed to select the sole requester\n",3, 'M',vlSymsp->name(),"tb_arbiter_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_arbiter_extra.sv", 65, "", false);
    }
    Vtb_arbiter_extra___024root____VbeforeTrig_hc1b4503f__0(vlSelf, 
                                                            "@(posedge tb_arbiter_extra.clk)");
    co_await vlSelfRef.__VtrigSched_hc1b4503f__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_arbiter_extra.clk)", 
                                                         "tb_arbiter_extra.sv", 
                                                         39);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_arbiter_extra.sv", 
                                         40);
    if (VL_UNLIKELY(((1U != (0x0000000fU & (IData)(vlSelfRef.tb_arbiter_extra__DOT__u_counter__DOT__cnt_q)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_arbiter_extra.sv:69: Assertion failed in %m: Counter failed to count up\n",3, 'M',vlSymsp->name(),"tb_arbiter_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_arbiter_extra.sv", 69, "", false);
    }
    vlSelfRef.tb_arbiter_extra__DOT__load = 1U;
    vlSelfRef.tb_arbiter_extra__DOT__load_data = 0x0eU;
    Vtb_arbiter_extra___024root____VbeforeTrig_hc1b4503f__0(vlSelf, 
                                                            "@(posedge tb_arbiter_extra.clk)");
    co_await vlSelfRef.__VtrigSched_hc1b4503f__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_arbiter_extra.clk)", 
                                                         "tb_arbiter_extra.sv", 
                                                         39);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_arbiter_extra.sv", 
                                         40);
    vlSelfRef.tb_arbiter_extra__DOT__load = 0U;
    if (VL_UNLIKELY(((0x0eU != (0x0000000fU & (IData)(vlSelfRef.tb_arbiter_extra__DOT__u_counter__DOT__cnt_q)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_arbiter_extra.sv:76: Assertion failed in %m: Counter load mismatch\n",3, 'M',vlSymsp->name(),"tb_arbiter_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_arbiter_extra.sv", 76, "", false);
    }
    vlSelfRef.tb_arbiter_extra__DOT__count_up = 0U;
    Vtb_arbiter_extra___024root____VbeforeTrig_hc1b4503f__0(vlSelf, 
                                                            "@(posedge tb_arbiter_extra.clk)");
    co_await vlSelfRef.__VtrigSched_hc1b4503f__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_arbiter_extra.clk)", 
                                                         "tb_arbiter_extra.sv", 
                                                         39);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_arbiter_extra.sv", 
                                         40);
    if (VL_UNLIKELY(((0x0dU != (0x0000000fU & (IData)(vlSelfRef.tb_arbiter_extra__DOT__u_counter__DOT__cnt_q)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_arbiter_extra.sv:81: Assertion failed in %m: Counter failed to count down\n",3, 'M',vlSymsp->name(),"tb_arbiter_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_arbiter_extra.sv", 81, "", false);
    }
    vlSelfRef.tb_arbiter_extra__DOT__load = 1U;
    vlSelfRef.tb_arbiter_extra__DOT__load_data = 0x0fU;
    Vtb_arbiter_extra___024root____VbeforeTrig_hc1b4503f__0(vlSelf, 
                                                            "@(posedge tb_arbiter_extra.clk)");
    co_await vlSelfRef.__VtrigSched_hc1b4503f__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_arbiter_extra.clk)", 
                                                         "tb_arbiter_extra.sv", 
                                                         39);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_arbiter_extra.sv", 
                                         40);
    vlSelfRef.tb_arbiter_extra__DOT__load = 0U;
    vlSelfRef.tb_arbiter_extra__DOT__count_up = 1U;
    Vtb_arbiter_extra___024root____VbeforeTrig_hc1b4503f__0(vlSelf, 
                                                            "@(posedge tb_arbiter_extra.clk)");
    co_await vlSelfRef.__VtrigSched_hc1b4503f__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_arbiter_extra.clk)", 
                                                         "tb_arbiter_extra.sv", 
                                                         39);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_arbiter_extra.sv", 
                                         40);
    if (VL_UNLIKELY(((IData)((0x10U != (IData)(vlSelfRef.tb_arbiter_extra__DOT__u_counter__DOT__cnt_q)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_arbiter_extra.sv:90: Assertion failed in %m: Counter overflow flag or wrap value mismatch\n",3, 'M',vlSymsp->name(),"tb_arbiter_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_arbiter_extra.sv", 90, "", false);
    }
    VL_WRITEF_NX("PASS: tb_arbiter_extra (counter up/down/load/overflow, fixed-priority arbiter)\n",0);
    VL_FINISH_MT("tb_arbiter_extra.sv", 93, "");
    co_return;
}

VlCoroutine Vtb_arbiter_extra___024root___eval_initial__TOP__Vtiming__1(Vtb_arbiter_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_arbiter_extra___024root___eval_initial__TOP__Vtiming__1\n"); );
    Vtb_arbiter_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (VL_LIKELY(!vlSymsp->_vm_contextp__->gotFinish())) {
        co_await vlSelfRef.__VdlySched.delay(0x0000000000001388ULL, 
                                             nullptr, 
                                             "tb_arbiter_extra.sv", 
                                             16);
        vlSelfRef.tb_arbiter_extra__DOT__clk = (1U 
                                                & (~ (IData)(vlSelfRef.tb_arbiter_extra__DOT__clk)));
    }
    co_return;
}

bool Vtb_arbiter_extra___024root___trigger_anySet__ico(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_arbiter_extra___024root___trigger_anySet__ico\n"); );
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

bool Vtb_arbiter_extra___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_arbiter_extra___024root___trigger_anySet__act\n"); );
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

void Vtb_arbiter_extra___024root___act_comb__TOP__0(Vtb_arbiter_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_arbiter_extra___024root___act_comb__TOP__0\n"); );
    Vtb_arbiter_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_arbiter_extra__DOT____Vcellinp__u_arbiter__priority_p_i[3U] 
        = vlSelfRef.tb_arbiter_extra__DOT__weights[3U];
    vlSelfRef.tb_arbiter_extra__DOT____Vcellinp__u_arbiter__priority_p_i[2U] 
        = vlSelfRef.tb_arbiter_extra__DOT__weights[2U];
    vlSelfRef.tb_arbiter_extra__DOT____Vcellinp__u_arbiter__priority_p_i[1U] 
        = vlSelfRef.tb_arbiter_extra__DOT__weights[1U];
    vlSelfRef.tb_arbiter_extra__DOT____Vcellinp__u_arbiter__priority_p_i[0U] 
        = vlSelfRef.tb_arbiter_extra__DOT__weights[0U];
    vlSelfRef.tb_arbiter_extra__DOT__u_arbiter__DOT__arbiter_grant = 0U;
    vlSelfRef.tb_arbiter_extra__DOT__grant_valid = 0U;
    if ((1U & (IData)(vlSelfRef.tb_arbiter_extra__DOT__requests))) {
        vlSelfRef.tb_arbiter_extra__DOT__u_arbiter__DOT__arbiter_grant 
            = (1U | (IData)(vlSelfRef.tb_arbiter_extra__DOT__u_arbiter__DOT__arbiter_grant));
        vlSelfRef.tb_arbiter_extra__DOT__grant_valid = 1U;
    }
    if ((1U & (((IData)(vlSelfRef.tb_arbiter_extra__DOT__requests) 
                >> 1U) & (~ (IData)(vlSelfRef.tb_arbiter_extra__DOT__grant_valid))))) {
        vlSelfRef.tb_arbiter_extra__DOT__u_arbiter__DOT__arbiter_grant 
            = (2U | (IData)(vlSelfRef.tb_arbiter_extra__DOT__u_arbiter__DOT__arbiter_grant));
        vlSelfRef.tb_arbiter_extra__DOT__grant_valid = 1U;
    }
    if ((1U & (((IData)(vlSelfRef.tb_arbiter_extra__DOT__requests) 
                >> 2U) & (~ (IData)(vlSelfRef.tb_arbiter_extra__DOT__grant_valid))))) {
        vlSelfRef.tb_arbiter_extra__DOT__u_arbiter__DOT__arbiter_grant 
            = (4U | (IData)(vlSelfRef.tb_arbiter_extra__DOT__u_arbiter__DOT__arbiter_grant));
        vlSelfRef.tb_arbiter_extra__DOT__grant_valid = 1U;
    }
    if ((IData)((((IData)(vlSelfRef.tb_arbiter_extra__DOT__requests) 
                  >> 3U) & (~ (IData)(vlSelfRef.tb_arbiter_extra__DOT__grant_valid))))) {
        vlSelfRef.tb_arbiter_extra__DOT__u_arbiter__DOT__arbiter_grant 
            = (8U | (IData)(vlSelfRef.tb_arbiter_extra__DOT__u_arbiter__DOT__arbiter_grant));
        vlSelfRef.tb_arbiter_extra__DOT__grant_valid = 1U;
    }
    vlSelfRef.tb_arbiter_extra__DOT__u_counter__DOT__cnt_d 
        = (0x0000001fU & ((IData)(vlSelfRef.tb_arbiter_extra__DOT__load)
                           ? (IData)(vlSelfRef.tb_arbiter_extra__DOT__load_data)
                           : ((IData)(vlSelfRef.tb_arbiter_extra__DOT__count_up)
                               ? ((IData)(1U) + (IData)(vlSelfRef.tb_arbiter_extra__DOT__u_counter__DOT__cnt_q))
                               : ((IData)(vlSelfRef.tb_arbiter_extra__DOT__u_counter__DOT__cnt_q) 
                                  - (IData)(1U)))));
}

void Vtb_arbiter_extra___024root___timing_ready(Vtb_arbiter_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_arbiter_extra___024root___timing_ready\n"); );
    Vtb_arbiter_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((2ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VtrigSched_hc1b4503f__0.ready("@(posedge tb_arbiter_extra.clk)");
    }
}

void Vtb_arbiter_extra___024root___timing_resume(Vtb_arbiter_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_arbiter_extra___024root___timing_resume\n"); );
    Vtb_arbiter_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VtrigSched_hc1b4503f__0.moveToResumeQueue(
                                                          "@(posedge tb_arbiter_extra.clk)");
    vlSelfRef.__VtrigSched_hc1b4503f__0.resume("@(posedge tb_arbiter_extra.clk)");
    if ((4ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VdlySched.resume();
    }
}

void Vtb_arbiter_extra___024root___trigger_orInto__act_vec_vec(VlUnpacked<QData/*63:0*/, 1> &out, const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_arbiter_extra___024root___trigger_orInto__act_vec_vec\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = (out[n] | in[n]);
        n = ((IData)(1U) + n);
    } while ((0U >= n));
}

void Vtb_arbiter_extra___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 1> &out) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_arbiter_extra___024root___trigger_clear__act\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = 0ULL;
        n = ((IData)(1U) + n);
    } while ((1U > n));
}

void Vtb_arbiter_extra___024root____VbeforeTrig_hc1b4503f__0(Vtb_arbiter_extra___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_arbiter_extra___024root____VbeforeTrig_hc1b4503f__0\n"); );
    Vtb_arbiter_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 1> __VTmp;
    // Body
    __VTmp[0U] = (QData)((IData)((((IData)(vlSelfRef.tb_arbiter_extra__DOT__clk) 
                                   & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_arbiter_extra__DOT__clk__0))) 
                                  << 1U)));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_arbiter_extra__DOT__clk__0 
        = vlSelfRef.tb_arbiter_extra__DOT__clk;
    if ((2ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_hc1b4503f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_hc1b4503f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_hc1b4503f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_hc1b4503f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_hc1b4503f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_hc1b4503f__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
}

#ifdef VL_DEBUG
void Vtb_arbiter_extra___024root___eval_debug_assertions(Vtb_arbiter_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_arbiter_extra___024root___eval_debug_assertions\n"); );
    Vtb_arbiter_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
