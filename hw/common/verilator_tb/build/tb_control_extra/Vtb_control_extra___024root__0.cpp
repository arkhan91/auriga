// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_control_extra.h for the primary calling header

#include "Vtb_control_extra__pch.h"

VlCoroutine Vtb_control_extra___024root___eval_initial__TOP__Vtiming__0(Vtb_control_extra___024root* vlSelf);
VlCoroutine Vtb_control_extra___024root___eval_initial__TOP__Vtiming__1(Vtb_control_extra___024root* vlSelf);
VlCoroutine Vtb_control_extra___024root___eval_initial__TOP__Vtiming__2(Vtb_control_extra___024root* vlSelf);
VlCoroutine Vtb_control_extra___024root___eval_initial__TOP__Vtiming__3(Vtb_control_extra___024root* vlSelf);

void Vtb_control_extra___024root___eval_initial(Vtb_control_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root___eval_initial\n"); );
    Vtb_control_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_control_extra___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    vlSelfRef.__Vm_traceActivity[2U] = 1U;
    Vtb_control_extra___024root___eval_initial__TOP__Vtiming__1(vlSelf);
    Vtb_control_extra___024root___eval_initial__TOP__Vtiming__2(vlSelf);
    Vtb_control_extra___024root___eval_initial__TOP__Vtiming__3(vlSelf);
}

void Vtb_control_extra___024root___eval_sample(Vtb_control_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root___eval_sample\n"); );
    Vtb_control_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_control_extra___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

bool Vtb_control_extra___024root___eval_ico(Vtb_control_extra___024root* vlSelf, CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root___eval_ico\n"); );
    Vtb_control_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VicoTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VicoTriggered[0U]) 
                                     | (IData)((IData)(firstIteration)));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_control_extra___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
    }
#endif
    return (0U);
}

void Vtb_control_extra___024root___timing_ready(Vtb_control_extra___024root* vlSelf);
void Vtb_control_extra___024root___trigger_orInto__act_vec_vec(VlUnpacked<QData/*63:0*/, 1> &out, const VlUnpacked<QData/*63:0*/, 1> &in);
#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_control_extra___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG
bool Vtb_control_extra___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in);
void Vtb_control_extra___024root___timing_resume(Vtb_control_extra___024root* vlSelf);

bool Vtb_control_extra___024root___eval_act(Vtb_control_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root___eval_act\n"); );
    Vtb_control_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VactExecute;
    // Body
    {
        // Inlined CFunc: _eval_triggers_vec__act
        vlSelfRef.__VactTriggered[0U] = (QData)((IData)(
                                                        (((vlSelfRef.__VdlySched.awaitingCurrentTime() 
                                                           << 9U) 
                                                          | (((~ (IData)(vlSelfRef.tb_control_extra__DOT__clk_b)) 
                                                              & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_control_extra__DOT__clk_b__0)) 
                                                             << 8U)) 
                                                         | (((((((~ (IData)(vlSelfRef.tb_control_extra__DOT__clk_a)) 
                                                                 & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_control_extra__DOT__clk_a__0)) 
                                                                << 3U) 
                                                               | (((~ (IData)(vlSelfRef.tb_control_extra__DOT__counter_rst_n)) 
                                                                   & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_control_extra__DOT__counter_rst_n__0)) 
                                                                  << 2U)) 
                                                              | ((((IData)(vlSelfRef.tb_control_extra__DOT__clk) 
                                                                   & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_control_extra__DOT__clk__0))) 
                                                                  << 1U) 
                                                                 | (IData)(
                                                                           (((IData)(vlSelfRef.tb_control_extra__DOT__u_reset_sync__DOT__clk_i) 
                                                                             >> 1U) 
                                                                            & (~ (IData)(vlSelfRef.__Vtrigprevexpr_h37e2ddaa__0)))))) 
                                                             << 4U) 
                                                            | ((((2U 
                                                                  & (((IData)(vlSelfRef.tb_control_extra__DOT__u_reset_sync__DOT__clk_i) 
                                                                      & (~ (IData)(vlSelfRef.__Vtrigprevexpr_h37e2e0c6__0))) 
                                                                     << 1U)) 
                                                                 | ((~ (IData)(vlSelfRef.tb_control_extra__DOT__rst_n)) 
                                                                    & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_control_extra__DOT__rst_n__0))) 
                                                                << 2U) 
                                                               | ((((IData)(vlSelfRef.tb_control_extra__DOT__clk_a) 
                                                                    & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_control_extra__DOT__clk_a__0))) 
                                                                   << 1U) 
                                                                  | ((IData)(vlSelfRef.tb_control_extra__DOT__clk_b) 
                                                                     & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_control_extra__DOT__clk_b__0)))))))));
        vlSelfRef.__Vtrigprevexpr___TOP__tb_control_extra__DOT__clk_b__0 
            = vlSelfRef.tb_control_extra__DOT__clk_b;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_control_extra__DOT__clk_a__0 
            = vlSelfRef.tb_control_extra__DOT__clk_a;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_control_extra__DOT__rst_n__0 
            = vlSelfRef.tb_control_extra__DOT__rst_n;
        vlSelfRef.__Vtrigprevexpr_h37e2e0c6__0 = (1U 
                                                  & (IData)(vlSelfRef.tb_control_extra__DOT__u_reset_sync__DOT__clk_i));
        vlSelfRef.__Vtrigprevexpr_h37e2ddaa__0 = (1U 
                                                  & ((IData)(vlSelfRef.tb_control_extra__DOT__u_reset_sync__DOT__clk_i) 
                                                     >> 1U));
        vlSelfRef.__Vtrigprevexpr___TOP__tb_control_extra__DOT__clk__0 
            = vlSelfRef.tb_control_extra__DOT__clk;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_control_extra__DOT__counter_rst_n__0 
            = vlSelfRef.tb_control_extra__DOT__counter_rst_n;
    }
    Vtb_control_extra___024root___timing_ready(vlSelf);
    Vtb_control_extra___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VactTriggered, vlSelfRef.__VactTriggeredAcc);
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_control_extra___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
    }
#endif
    Vtb_control_extra___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VnbaTriggered, vlSelfRef.__VactTriggered);
    __VactExecute = Vtb_control_extra___024root___trigger_anySet__act(vlSelfRef.__VactTriggered);
    if (__VactExecute) {
        vlSelfRef.__VactTriggeredAcc.fill(0ULL);
        Vtb_control_extra___024root___timing_resume(vlSelf);
        {
            // Inlined CFunc: _eval_body__act
            if ((0x0000000000000200ULL & vlSelfRef.__VactTriggered[0U])) {
                {
                    // Inlined CFunc: _act_sequent__TOP__0
                    vlSelfRef.tb_control_extra__DOT__u_reset_sync__DOT__clk_i 
                        = (((IData)(vlSelfRef.tb_control_extra__DOT__clk_b) 
                            << 1U) | (IData)(vlSelfRef.tb_control_extra__DOT__clk_a));
                }
            }
            if ((0x00000000000002a3ULL & vlSelfRef.__VactTriggered[0U])) {
                {
                    // Inlined CFunc: _act_comb__TOP__0
                    if ((1U & (~ (0U != (IData)(vlSelfRef.tb_control_extra__DOT__selected_clock))))) {
                        vlSelfRef.tb_control_extra__DOT__u_clock_mux__DOT__active_sel 
                            = (3U & ((IData)(1U) << (IData)(vlSelfRef.tb_control_extra__DOT__sel_i)));
                    }
                    vlSelfRef.tb_control_extra__DOT__u_clock_mux__DOT__gated_clocks 
                        = ((IData)(vlSelfRef.tb_control_extra__DOT__selected_clock) 
                           & (IData)(vlSelfRef.tb_control_extra__DOT__u_clock_mux__DOT__active_sel));
                }
            }
        }
    }
    return (__VactExecute);
}

bool Vtb_control_extra___024root___eval_inact(Vtb_control_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root___eval_inact\n"); );
    Vtb_control_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VinactExecute;
    // Body
    __VinactExecute = vlSelfRef.__VdlySched.awaitingZeroDelay();
    if (__VinactExecute) {
        VL_FATAL_MT("tb_control_extra.sv", 3, "", "ZERODLY: Design Verilated with '--no-sched-zero-delay', but #0 delay executed at runtime");
    }
    return (__VinactExecute);
}

void Vtb_control_extra___024root___eval_body__nba(Vtb_control_extra___024root* vlSelf);
void Vtb_control_extra___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 1> &out);

bool Vtb_control_extra___024root___eval_nba(Vtb_control_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root___eval_nba\n"); );
    Vtb_control_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = Vtb_control_extra___024root___trigger_anySet__act(vlSelfRef.__VnbaTriggered);
    if (__VnbaExecute) {
        Vtb_control_extra___024root___eval_body__nba(vlSelf);
        Vtb_control_extra___024root___trigger_clear__act(vlSelfRef.__VnbaTriggered);
    }
    return (__VnbaExecute);
}

bool Vtb_control_extra___024root___eval_obs(Vtb_control_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root___eval_obs\n"); );
    Vtb_control_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vtb_control_extra___024root___eval_react(Vtb_control_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root___eval_react\n"); );
    Vtb_control_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

void Vtb_control_extra___024root___eval_postponed(Vtb_control_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root___eval_postponed\n"); );
    Vtb_control_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

void Vtb_control_extra___024root____VbeforeTrig_h0e8b5336__0(Vtb_control_extra___024root* vlSelf, const char* __VeventDescription);
void Vtb_control_extra___024root____VbeforeTrig_h2d82cba1__0(Vtb_control_extra___024root* vlSelf, const char* __VeventDescription);
void Vtb_control_extra___024root____VbeforeTrig_ha8ccfaa9__0(Vtb_control_extra___024root* vlSelf, const char* __VeventDescription);
void Vtb_control_extra___024root____VbeforeTrig_h0e8b51eb__0(Vtb_control_extra___024root* vlSelf, const char* __VeventDescription);

VlCoroutine Vtb_control_extra___024root___eval_initial__TOP__Vtiming__0(Vtb_control_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root___eval_initial__TOP__Vtiming__0\n"); );
    Vtb_control_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ tb_control_extra__DOT__unnamedblk1_1__DOT____Vrepeat0;
    tb_control_extra__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ tb_control_extra__DOT__unnamedblk1_2__DOT____Vrepeat1;
    tb_control_extra__DOT__unnamedblk1_2__DOT____Vrepeat1 = 0;
    IData/*31:0*/ tb_control_extra__DOT__unnamedblk1_3__DOT____Vrepeat2;
    tb_control_extra__DOT__unnamedblk1_3__DOT____Vrepeat2 = 0;
    IData/*31:0*/ tb_control_extra__DOT__unnamedblk1_4__DOT____Vrepeat3;
    tb_control_extra__DOT__unnamedblk1_4__DOT____Vrepeat3 = 0;
    // Body
    vlSymsp->_vm_contextp__->dumpfile("wave.vcd"s);
    vlSymsp->_traceDumpOpen();
    vlSelfRef.tb_control_extra__DOT__selected_clock = 0U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_control_extra.sv", 
                                         84);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    if (VL_UNLIKELY(((0U != ((2U & (IData)(vlSelfRef.tb_control_extra__DOT__u_reset_sync__DOT__gen_reset_sync__BRA__1__KET____DOT__sync_chain_q)) 
                             | (1U & ((IData)(vlSelfRef.tb_control_extra__DOT__u_reset_sync__DOT__gen_reset_sync__BRA__0__KET____DOT__sync_chain_q) 
                                      >> 1U))))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_control_extra.sv:86: Assertion failed in %m: Reset synchronizer did not assert reset\n",3, 'M',vlSymsp->name(),"tb_control_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_control_extra.sv", 86, "", false);
    }
    vlSelfRef.tb_control_extra__DOT__rst_n = 1U;
    tb_control_extra__DOT__unnamedblk1_1__DOT____Vrepeat0 = 5U;
    while (VL_LTS_III(32, 0U, tb_control_extra__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_control_extra___024root____VbeforeTrig_h0e8b5336__0(vlSelf, 
                                                                "@(posedge tb_control_extra.clk_a)");
        co_await vlSelfRef.__VtrigSched_h0e8b5336__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_control_extra.clk_a)", 
                                                             "tb_control_extra.sv", 
                                                             89);
        vlSelfRef.__Vm_traceActivity[3U] = 1U;
        tb_control_extra__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (tb_control_extra__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    tb_control_extra__DOT__unnamedblk1_2__DOT____Vrepeat1 = 5U;
    while (VL_LTS_III(32, 0U, tb_control_extra__DOT__unnamedblk1_2__DOT____Vrepeat1)) {
        Vtb_control_extra___024root____VbeforeTrig_h2d82cba1__0(vlSelf, 
                                                                "@(posedge tb_control_extra.clk_b)");
        co_await vlSelfRef.__VtrigSched_h2d82cba1__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_control_extra.clk_b)", 
                                                             "tb_control_extra.sv", 
                                                             90);
        vlSelfRef.__Vm_traceActivity[3U] = 1U;
        tb_control_extra__DOT__unnamedblk1_2__DOT____Vrepeat1 
            = (tb_control_extra__DOT__unnamedblk1_2__DOT____Vrepeat1 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_control_extra.sv", 
                                         91);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    if (VL_UNLIKELY(((3U != ((2U & (IData)(vlSelfRef.tb_control_extra__DOT__u_reset_sync__DOT__gen_reset_sync__BRA__1__KET____DOT__sync_chain_q)) 
                             | (1U & ((IData)(vlSelfRef.tb_control_extra__DOT__u_reset_sync__DOT__gen_reset_sync__BRA__0__KET____DOT__sync_chain_q) 
                                      >> 1U))))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_control_extra.sv:93: Assertion failed in %m: Reset synchronizer failed to release both domains\n",3, 'M',vlSymsp->name(),"tb_control_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_control_extra.sv", 93, "", false);
    }
    vlSelfRef.tb_control_extra__DOT__counter_rst_n = 1U;
    vlSelfRef.tb_control_extra__DOT__enable = 1U;
    Vtb_control_extra___024root____VbeforeTrig_ha8ccfaa9__0(vlSelf, 
                                                            "@(posedge tb_control_extra.clk)");
    co_await vlSelfRef.__VtrigSched_ha8ccfaa9__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_control_extra.clk)", 
                                                         "tb_control_extra.sv", 
                                                         75);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_control_extra.sv", 
                                         76);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    if (VL_UNLIKELY(((1U != (7U & (IData)(vlSelfRef.tb_control_extra__DOT__u_counter_val__DOT__cnt_q)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_control_extra.sv:99: Assertion failed in %m: counter_val failed to increment\n",3, 'M',vlSymsp->name(),"tb_control_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_control_extra.sv", 99, "", false);
    }
    Vtb_control_extra___024root____VbeforeTrig_ha8ccfaa9__0(vlSelf, 
                                                            "@(posedge tb_control_extra.clk)");
    co_await vlSelfRef.__VtrigSched_ha8ccfaa9__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_control_extra.clk)", 
                                                         "tb_control_extra.sv", 
                                                         75);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_control_extra.sv", 
                                         76);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    Vtb_control_extra___024root____VbeforeTrig_ha8ccfaa9__0(vlSelf, 
                                                            "@(posedge tb_control_extra.clk)");
    co_await vlSelfRef.__VtrigSched_ha8ccfaa9__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_control_extra.clk)", 
                                                         "tb_control_extra.sv", 
                                                         75);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_control_extra.sv", 
                                         76);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    Vtb_control_extra___024root____VbeforeTrig_ha8ccfaa9__0(vlSelf, 
                                                            "@(posedge tb_control_extra.clk)");
    co_await vlSelfRef.__VtrigSched_ha8ccfaa9__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_control_extra.clk)", 
                                                         "tb_control_extra.sv", 
                                                         75);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_control_extra.sv", 
                                         76);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    Vtb_control_extra___024root____VbeforeTrig_ha8ccfaa9__0(vlSelf, 
                                                            "@(posedge tb_control_extra.clk)");
    co_await vlSelfRef.__VtrigSched_ha8ccfaa9__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_control_extra.clk)", 
                                                         "tb_control_extra.sv", 
                                                         75);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_control_extra.sv", 
                                         76);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    if (VL_UNLIKELY((((0U != (7U & (IData)(vlSelfRef.tb_control_extra__DOT__u_counter_val__DOT__cnt_q))) 
                      | (4U == (IData)(vlSelfRef.tb_control_extra__DOT__u_counter_val__DOT__cnt_q)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_control_extra.sv:105: Assertion failed in %m: counter_val failed to wrap at DEPTH\n",3, 'M',vlSymsp->name(),"tb_control_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_control_extra.sv", 105, "", false);
    }
    vlSelfRef.tb_control_extra__DOT__load = 1U;
    vlSelfRef.tb_control_extra__DOT__load_value = 2U;
    Vtb_control_extra___024root____VbeforeTrig_ha8ccfaa9__0(vlSelf, 
                                                            "@(posedge tb_control_extra.clk)");
    co_await vlSelfRef.__VtrigSched_ha8ccfaa9__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_control_extra.clk)", 
                                                         "tb_control_extra.sv", 
                                                         75);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_control_extra.sv", 
                                         76);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    vlSelfRef.tb_control_extra__DOT__load = 0U;
    if (VL_UNLIKELY(((2U != (7U & (IData)(vlSelfRef.tb_control_extra__DOT__u_counter_val__DOT__cnt_q)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_control_extra.sv:112: Assertion failed in %m: counter_val failed to load\n",3, 'M',vlSymsp->name(),"tb_control_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_control_extra.sv", 112, "", false);
    }
    vlSelfRef.tb_control_extra__DOT__selected_clock = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_control_extra.sv", 
                                         115);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    vlSelfRef.tb_control_extra__DOT__selected_clock = 0U;
    if (VL_UNLIKELY(((1U & (~ (0U != (IData)(vlSelfRef.tb_control_extra__DOT__u_clock_mux__DOT__gated_clocks))))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_control_extra.sv:117: Assertion failed in %m: clock_mux failed to select clock input zero\n",3, 'M',vlSymsp->name(),"tb_control_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_control_extra.sv", 117, "", false);
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_control_extra.sv", 
                                         119);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    vlSelfRef.tb_control_extra__DOT__sel_i = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_control_extra.sv", 
                                         121);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    vlSelfRef.tb_control_extra__DOT__selected_clock = 2U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_control_extra.sv", 
                                         123);
    if (VL_UNLIKELY(((1U & (~ (0U != (IData)(vlSelfRef.tb_control_extra__DOT__u_clock_mux__DOT__gated_clocks))))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_control_extra.sv:125: Assertion failed in %m: clock_mux failed to select clock input one\n",3, 'M',vlSymsp->name(),"tb_control_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_control_extra.sv", 125, "", false);
    }
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    vlSelfRef.tb_control_extra__DOT__selected_clock = 0U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_control_extra.sv", 
                                         127);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    vlSelfRef.tb_control_extra__DOT__sel_i = 0U;
    tb_control_extra__DOT__unnamedblk1_3__DOT____Vrepeat2 = 4U;
    while (VL_LTS_III(32, 0U, tb_control_extra__DOT__unnamedblk1_3__DOT____Vrepeat2)) {
        Vtb_control_extra___024root____VbeforeTrig_h0e8b51eb__0(vlSelf, 
                                                                "@(negedge tb_control_extra.clk_a)");
        co_await vlSelfRef.__VtrigSched_h0e8b51eb__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(negedge tb_control_extra.clk_a)", 
                                                             "tb_control_extra.sv", 
                                                             130);
        vlSelfRef.__Vm_traceActivity[3U] = 1U;
        tb_control_extra__DOT__unnamedblk1_3__DOT____Vrepeat2 
            = (tb_control_extra__DOT__unnamedblk1_3__DOT____Vrepeat2 
               - (IData)(1U));
    }
    if (VL_UNLIKELY(((1U & (~ (IData)(vlSelfRef.tb_control_extra__DOT__saw_switched_clock)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_control_extra.sv:132: Assertion failed in %m: clk_switch did not pass the selected source clock\n",3, 'M',vlSymsp->name(),"tb_control_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_control_extra.sv", 132, "", false);
    }
    vlSelfRef.tb_control_extra__DOT__src_pulse = 1U;
    Vtb_control_extra___024root____VbeforeTrig_h0e8b5336__0(vlSelf, 
                                                            "@(posedge tb_control_extra.clk_a)");
    co_await vlSelfRef.__VtrigSched_h0e8b5336__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_control_extra.clk_a)", 
                                                         "tb_control_extra.sv", 
                                                         135);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    vlSelfRef.tb_control_extra__DOT__src_pulse = 0U;
    tb_control_extra__DOT__unnamedblk1_4__DOT____Vrepeat3 = 5U;
    while (VL_LTS_III(32, 0U, tb_control_extra__DOT__unnamedblk1_4__DOT____Vrepeat3)) {
        Vtb_control_extra___024root____VbeforeTrig_h0e8b5336__0(vlSelf, 
                                                                "@(posedge tb_control_extra.clk_a)");
        co_await vlSelfRef.__VtrigSched_h0e8b5336__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_control_extra.clk_a)", 
                                                             "tb_control_extra.sv", 
                                                             137);
        vlSelfRef.__Vm_traceActivity[3U] = 1U;
        tb_control_extra__DOT__unnamedblk1_4__DOT____Vrepeat3 
            = (tb_control_extra__DOT__unnamedblk1_4__DOT____Vrepeat3 
               - (IData)(1U));
    }
    if (VL_UNLIKELY((((IData)(vlSelfRef.tb_control_extra__DOT__u_pulse_sync__DOT__u_edge_detector__DOT__data_stream_q) 
                      ^ ((IData)(vlSelfRef.tb_control_extra__DOT__u_pulse_sync__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                         >> 1U))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_control_extra.sv:139: Assertion failed in %m: pulse_sync output did not return low after its pulse\n",3, 'M',vlSymsp->name(),"tb_control_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_control_extra.sv", 139, "", false);
    }
    VL_WRITEF_NX("PASS: tb_control_extra (counter_val, clock_mux, clk_switch, pulse_sync, reset_sync)\n",0);
    VL_FINISH_MT("tb_control_extra.sv", 142, "");
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    co_return;
}

VlCoroutine Vtb_control_extra___024root___eval_initial__TOP__Vtiming__1(Vtb_control_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root___eval_initial__TOP__Vtiming__1\n"); );
    Vtb_control_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (VL_LIKELY(!vlSymsp->_vm_contextp__->gotFinish())) {
        co_await vlSelfRef.__VdlySched.delay(0x0000000000000fa0ULL, 
                                             nullptr, 
                                             "tb_control_extra.sv", 
                                             26);
        vlSelfRef.tb_control_extra__DOT__clk = (1U 
                                                & (~ (IData)(vlSelfRef.tb_control_extra__DOT__clk)));
    }
    co_return;
}

VlCoroutine Vtb_control_extra___024root___eval_initial__TOP__Vtiming__2(Vtb_control_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root___eval_initial__TOP__Vtiming__2\n"); );
    Vtb_control_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (VL_LIKELY(!vlSymsp->_vm_contextp__->gotFinish())) {
        co_await vlSelfRef.__VdlySched.delay(0x0000000000001b58ULL, 
                                             nullptr, 
                                             "tb_control_extra.sv", 
                                             25);
        vlSelfRef.tb_control_extra__DOT__clk_b = (1U 
                                                  & (~ (IData)(vlSelfRef.tb_control_extra__DOT__clk_b)));
    }
    co_return;
}

VlCoroutine Vtb_control_extra___024root___eval_initial__TOP__Vtiming__3(Vtb_control_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root___eval_initial__TOP__Vtiming__3\n"); );
    Vtb_control_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (VL_LIKELY(!vlSymsp->_vm_contextp__->gotFinish())) {
        co_await vlSelfRef.__VdlySched.delay(0x0000000000001388ULL, 
                                             nullptr, 
                                             "tb_control_extra.sv", 
                                             24);
        vlSelfRef.tb_control_extra__DOT__clk_a = (1U 
                                                  & (~ (IData)(vlSelfRef.tb_control_extra__DOT__clk_a)));
    }
    co_return;
}

bool Vtb_control_extra___024root___trigger_anySet__ico(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root___trigger_anySet__ico\n"); );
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

bool Vtb_control_extra___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root___trigger_anySet__act\n"); );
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

extern const VlUnpacked<CData/*3:0*/, 512> Vtb_control_extra__ConstPool__TABLE_1;

void Vtb_control_extra___024root___eval_body__nba(Vtb_control_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root___eval_body__nba\n"); );
    Vtb_control_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((0x0000000000000060ULL & vlSelfRef.__VnbaTriggered[0U])) {
        {
            // Inlined CFunc: _nba_sequent__TOP__0
            vlSelfRef.tb_control_extra__DOT__u_counter_val__DOT__cnt_q 
                = ((IData)(vlSelfRef.tb_control_extra__DOT__counter_rst_n)
                    ? Vtb_control_extra__ConstPool__TABLE_1
                   [(0x00000010U | (((IData)(vlSelfRef.tb_control_extra__DOT__u_counter_val__DOT__cnt_q) 
                                     << 5U) | (((IData)(vlSelfRef.tb_control_extra__DOT__load_value) 
                                                << 1U) 
                                               | (IData)(vlSelfRef.tb_control_extra__DOT__load))))]
                    : 0U);
        }
        vlSelfRef.__Vm_traceActivity[4U] = 1U;
    }
    if ((0x000000000000000cULL & vlSelfRef.__VnbaTriggered[0U])) {
        {
            // Inlined CFunc: _nba_sequent__TOP__1
            vlSelfRef.tb_control_extra__DOT__u_reset_sync__DOT__gen_reset_sync__BRA__0__KET____DOT__sync_chain_q 
                = ((IData)(vlSelfRef.tb_control_extra__DOT__rst_n)
                    ? ((2U & ((IData)(vlSelfRef.tb_control_extra__DOT__u_reset_sync__DOT__gen_reset_sync__BRA__0__KET____DOT__sync_chain_q) 
                              << 1U)) | (IData)(vlSelfRef.tb_control_extra__DOT__rst_n))
                    : 0U);
        }
    }
    if ((0x0000000000000014ULL & vlSelfRef.__VnbaTriggered[0U])) {
        {
            // Inlined CFunc: _nba_sequent__TOP__2
            vlSelfRef.tb_control_extra__DOT__u_reset_sync__DOT__gen_reset_sync__BRA__1__KET____DOT__sync_chain_q 
                = ((IData)(vlSelfRef.tb_control_extra__DOT__rst_n)
                    ? ((2U & ((IData)(vlSelfRef.tb_control_extra__DOT__u_reset_sync__DOT__gen_reset_sync__BRA__1__KET____DOT__sync_chain_q) 
                              << 1U)) | (IData)(vlSelfRef.tb_control_extra__DOT__rst_n))
                    : 0U);
        }
    }
    if ((6ULL & vlSelfRef.__VnbaTriggered[0U])) {
        {
            // Inlined CFunc: _nba_sequent__TOP__3
            vlSelfRef.tb_control_extra__DOT__u_pulse_sync__DOT__u_edge_detector__DOT__data_stream_q 
                = ((IData)(vlSelfRef.tb_control_extra__DOT__rst_n) 
                   && (1U & ((IData)(vlSelfRef.tb_control_extra__DOT__u_pulse_sync__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                             >> 1U)));
            if (vlSelfRef.tb_control_extra__DOT__rst_n) {
                if (vlSelfRef.tb_control_extra__DOT__src_pulse) {
                    vlSelfRef.tb_control_extra__DOT__u_pulse_sync__DOT__wpulse_q 
                        = (1U & (~ (IData)(vlSelfRef.tb_control_extra__DOT__u_pulse_sync__DOT__wpulse_q)));
                }
                vlSelfRef.tb_control_extra__DOT__u_pulse_sync__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q 
                    = vlSelfRef.tb_control_extra__DOT__u_pulse_sync__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_d;
            } else {
                vlSelfRef.tb_control_extra__DOT__u_pulse_sync__DOT__wpulse_q = 0U;
                vlSelfRef.tb_control_extra__DOT__u_pulse_sync__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q = 0U;
            }
            vlSelfRef.tb_control_extra__DOT__u_pulse_sync__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_d 
                = ((2U & ((IData)(vlSelfRef.tb_control_extra__DOT__u_pulse_sync__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                          << 1U)) | (IData)(vlSelfRef.tb_control_extra__DOT__u_pulse_sync__DOT__wpulse_q));
        }
        vlSelfRef.__Vm_traceActivity[5U] = 1U;
    }
    if ((0x0000000000000100ULL & vlSelfRef.__VnbaTriggered[0U])) {
        {
            // Inlined CFunc: _nba_sequent__TOP__4
            vlSelfRef.__Vdly__tb_control_extra__DOT__u_clk_switch__DOT__en_b_q 
                = vlSelfRef.tb_control_extra__DOT__u_clk_switch__DOT__en_b_q;
            vlSelfRef.__Vdly__tb_control_extra__DOT__u_clk_switch__DOT__en_b_q 
                = ((IData)(vlSelfRef.tb_control_extra__DOT__rst_n) 
                   && ((IData)(vlSelfRef.tb_control_extra__DOT__sel_i) 
                       & (~ (IData)(vlSelfRef.tb_control_extra__DOT__u_clk_switch__DOT__en_a_q))));
        }
    }
    if ((0x00000000000002a3ULL & vlSelfRef.__VnbaTriggered[0U])) {
        {
            // Inlined CFunc: _act_comb__TOP__0
            if ((1U & (~ (0U != (IData)(vlSelfRef.tb_control_extra__DOT__selected_clock))))) {
                vlSelfRef.tb_control_extra__DOT__u_clock_mux__DOT__active_sel 
                    = (3U & ((IData)(1U) << (IData)(vlSelfRef.tb_control_extra__DOT__sel_i)));
            }
            vlSelfRef.tb_control_extra__DOT__u_clock_mux__DOT__gated_clocks 
                = ((IData)(vlSelfRef.tb_control_extra__DOT__selected_clock) 
                   & (IData)(vlSelfRef.tb_control_extra__DOT__u_clock_mux__DOT__active_sel));
        }
    }
    if ((1ULL & vlSelfRef.__VnbaTriggered[0U])) {
        {
            // Inlined CFunc: _nba_sequent__TOP__5
            if ((((IData)(vlSelfRef.tb_control_extra__DOT__clk_a) 
                  & (IData)(vlSelfRef.tb_control_extra__DOT__u_clk_switch__DOT__en_a_q)) 
                 | ((IData)(vlSelfRef.tb_control_extra__DOT__clk_b) 
                    & (IData)(vlSelfRef.tb_control_extra__DOT__u_clk_switch__DOT__en_b_q)))) {
                vlSelfRef.tb_control_extra__DOT__saw_switched_clock = 1U;
            }
        }
    }
    if ((0x0000000000000080ULL & vlSelfRef.__VnbaTriggered[0U])) {
        {
            // Inlined CFunc: _nba_sequent__TOP__6
            vlSelfRef.tb_control_extra__DOT__u_clk_switch__DOT__en_a_q 
                = ((IData)(vlSelfRef.tb_control_extra__DOT__rst_n) 
                   && (1U & ((~ (IData)(vlSelfRef.tb_control_extra__DOT__sel_i)) 
                             & (~ (IData)(vlSelfRef.tb_control_extra__DOT__u_clk_switch__DOT__en_b_q)))));
        }
    }
    if ((0x0000000000000100ULL & vlSelfRef.__VnbaTriggered[0U])) {
        {
            // Inlined CFunc: _nba_sequent__TOP__7
            vlSelfRef.tb_control_extra__DOT__u_clk_switch__DOT__en_b_q 
                = vlSelfRef.__Vdly__tb_control_extra__DOT__u_clk_switch__DOT__en_b_q;
        }
    }
}

void Vtb_control_extra___024root___timing_ready(Vtb_control_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root___timing_ready\n"); );
    Vtb_control_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((2ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VtrigSched_h0e8b5336__0.ready("@(posedge tb_control_extra.clk_a)");
    }
    if ((1ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VtrigSched_h2d82cba1__0.ready("@(posedge tb_control_extra.clk_b)");
    }
    if ((0x0000000000000020ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VtrigSched_ha8ccfaa9__0.ready("@(posedge tb_control_extra.clk)");
    }
    if ((0x0000000000000080ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VtrigSched_h0e8b51eb__0.ready("@(negedge tb_control_extra.clk_a)");
    }
}

void Vtb_control_extra___024root___timing_resume(Vtb_control_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root___timing_resume\n"); );
    Vtb_control_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VtrigSched_h0e8b5336__0.moveToResumeQueue(
                                                          "@(posedge tb_control_extra.clk_a)");
    vlSelfRef.__VtrigSched_h2d82cba1__0.moveToResumeQueue(
                                                          "@(posedge tb_control_extra.clk_b)");
    vlSelfRef.__VtrigSched_ha8ccfaa9__0.moveToResumeQueue(
                                                          "@(posedge tb_control_extra.clk)");
    vlSelfRef.__VtrigSched_h0e8b51eb__0.moveToResumeQueue(
                                                          "@(negedge tb_control_extra.clk_a)");
    vlSelfRef.__VtrigSched_h0e8b5336__0.resume("@(posedge tb_control_extra.clk_a)");
    vlSelfRef.__VtrigSched_h2d82cba1__0.resume("@(posedge tb_control_extra.clk_b)");
    vlSelfRef.__VtrigSched_ha8ccfaa9__0.resume("@(posedge tb_control_extra.clk)");
    vlSelfRef.__VtrigSched_h0e8b51eb__0.resume("@(negedge tb_control_extra.clk_a)");
    if ((0x0000000000000200ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VdlySched.resume();
    }
}

void Vtb_control_extra___024root___trigger_orInto__act_vec_vec(VlUnpacked<QData/*63:0*/, 1> &out, const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root___trigger_orInto__act_vec_vec\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = (out[n] | in[n]);
        n = ((IData)(1U) + n);
    } while ((0U >= n));
}

void Vtb_control_extra___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 1> &out) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root___trigger_clear__act\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = 0ULL;
        n = ((IData)(1U) + n);
    } while ((1U > n));
}

void Vtb_control_extra___024root____VbeforeTrig_h0e8b5336__0(Vtb_control_extra___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root____VbeforeTrig_h0e8b5336__0\n"); );
    Vtb_control_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 1> __VTmp;
    // Body
    __VTmp[0U] = (QData)((IData)(((((~ (IData)(vlSelfRef.tb_control_extra__DOT__clk_a)) 
                                    & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_control_extra__DOT__clk_a__0)) 
                                   << 7U) | (((IData)(vlSelfRef.tb_control_extra__DOT__clk_a) 
                                              & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_control_extra__DOT__clk_a__0))) 
                                             << 1U))));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_control_extra__DOT__clk_a__0 
        = vlSelfRef.tb_control_extra__DOT__clk_a;
    if ((2ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_h0e8b5336__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h0e8b5336__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h0e8b5336__0.ready(__VeventDescription);
    }
    if ((0x0000000000000080ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_h0e8b51eb__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
}

void Vtb_control_extra___024root____VbeforeTrig_h2d82cba1__0(Vtb_control_extra___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root____VbeforeTrig_h2d82cba1__0\n"); );
    Vtb_control_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 1> __VTmp;
    // Body
    __VTmp[0U] = (QData)((IData)(((IData)(vlSelfRef.tb_control_extra__DOT__clk_b) 
                                  & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_control_extra__DOT__clk_b__0)))));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_control_extra__DOT__clk_b__0 
        = vlSelfRef.tb_control_extra__DOT__clk_b;
    if ((1ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_h2d82cba1__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
}

void Vtb_control_extra___024root____VbeforeTrig_ha8ccfaa9__0(Vtb_control_extra___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root____VbeforeTrig_ha8ccfaa9__0\n"); );
    Vtb_control_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 1> __VTmp;
    // Body
    __VTmp[0U] = (QData)((IData)((((IData)(vlSelfRef.tb_control_extra__DOT__clk) 
                                   & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_control_extra__DOT__clk__0))) 
                                  << 5U)));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_control_extra__DOT__clk__0 
        = vlSelfRef.tb_control_extra__DOT__clk;
    if ((0x0000000000000020ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_ha8ccfaa9__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha8ccfaa9__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha8ccfaa9__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha8ccfaa9__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha8ccfaa9__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_ha8ccfaa9__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
}

void Vtb_control_extra___024root____VbeforeTrig_h0e8b51eb__0(Vtb_control_extra___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root____VbeforeTrig_h0e8b51eb__0\n"); );
    Vtb_control_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 1> __VTmp;
    // Body
    __VTmp[0U] = (QData)((IData)(((((~ (IData)(vlSelfRef.tb_control_extra__DOT__clk_a)) 
                                    & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_control_extra__DOT__clk_a__0)) 
                                   << 7U) | (((IData)(vlSelfRef.tb_control_extra__DOT__clk_a) 
                                              & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_control_extra__DOT__clk_a__0))) 
                                             << 1U))));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_control_extra__DOT__clk_a__0 
        = vlSelfRef.tb_control_extra__DOT__clk_a;
    if ((2ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_h0e8b5336__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h0e8b5336__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h0e8b5336__0.ready(__VeventDescription);
    }
    if ((0x0000000000000080ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_h0e8b51eb__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
}

#ifdef VL_DEBUG
void Vtb_control_extra___024root___eval_debug_assertions(Vtb_control_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_control_extra___024root___eval_debug_assertions\n"); );
    Vtb_control_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
