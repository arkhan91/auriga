// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_memory_extra.h for the primary calling header

#include "Vtb_memory_extra__pch.h"

VlCoroutine Vtb_memory_extra___024root___eval_initial__TOP__Vtiming__0(Vtb_memory_extra___024root* vlSelf);
VlCoroutine Vtb_memory_extra___024root___eval_initial__TOP__Vtiming__1(Vtb_memory_extra___024root* vlSelf);
VlCoroutine Vtb_memory_extra___024root___eval_initial__TOP__Vtiming__2(Vtb_memory_extra___024root* vlSelf);
VlCoroutine Vtb_memory_extra___024root___eval_initial__TOP__Vtiming__3(Vtb_memory_extra___024root* vlSelf);

void Vtb_memory_extra___024root___eval_initial(Vtb_memory_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root___eval_initial\n"); );
    Vtb_memory_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_memory_extra___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    vlSelfRef.__Vm_traceActivity[2U] = 1U;
    Vtb_memory_extra___024root___eval_initial__TOP__Vtiming__1(vlSelf);
    Vtb_memory_extra___024root___eval_initial__TOP__Vtiming__2(vlSelf);
    Vtb_memory_extra___024root___eval_initial__TOP__Vtiming__3(vlSelf);
}

void Vtb_memory_extra___024root___eval_sample(Vtb_memory_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root___eval_sample\n"); );
    Vtb_memory_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_memory_extra___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

bool Vtb_memory_extra___024root___eval_ico(Vtb_memory_extra___024root* vlSelf, CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root___eval_ico\n"); );
    Vtb_memory_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VicoTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VicoTriggered[0U]) 
                                     | (IData)((IData)(firstIteration)));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_memory_extra___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
    }
#endif
    return (0U);
}

void Vtb_memory_extra___024root___timing_ready(Vtb_memory_extra___024root* vlSelf);
void Vtb_memory_extra___024root___trigger_orInto__act_vec_vec(VlUnpacked<QData/*63:0*/, 1> &out, const VlUnpacked<QData/*63:0*/, 1> &in);
#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_memory_extra___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG
bool Vtb_memory_extra___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in);
void Vtb_memory_extra___024root___timing_resume(Vtb_memory_extra___024root* vlSelf);

bool Vtb_memory_extra___024root___eval_act(Vtb_memory_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root___eval_act\n"); );
    Vtb_memory_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VactExecute;
    // Body
    {
        // Inlined CFunc: _eval_triggers_vec__act
        vlSelfRef.__VactTriggered[0U] = (QData)((IData)(
                                                        ((vlSelfRef.__VdlySched.awaitingCurrentTime() 
                                                          << 4U) 
                                                         | (((((IData)(vlSelfRef.tb_memory_extra__DOT__rclk) 
                                                               & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_memory_extra__DOT__rclk__0))) 
                                                              << 3U) 
                                                             | (((IData)(vlSelfRef.tb_memory_extra__DOT__wclk) 
                                                                 & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_memory_extra__DOT__wclk__0))) 
                                                                << 2U)) 
                                                            | ((((~ (IData)(vlSelfRef.tb_memory_extra__DOT__rst_n)) 
                                                                 & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_memory_extra__DOT__rst_n__0)) 
                                                                << 1U) 
                                                               | ((IData)(vlSelfRef.tb_memory_extra__DOT__memory_clk) 
                                                                  & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_memory_extra__DOT__memory_clk__0))))))));
        vlSelfRef.__Vtrigprevexpr___TOP__tb_memory_extra__DOT__memory_clk__0 
            = vlSelfRef.tb_memory_extra__DOT__memory_clk;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_memory_extra__DOT__rst_n__0 
            = vlSelfRef.tb_memory_extra__DOT__rst_n;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_memory_extra__DOT__wclk__0 
            = vlSelfRef.tb_memory_extra__DOT__wclk;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_memory_extra__DOT__rclk__0 
            = vlSelfRef.tb_memory_extra__DOT__rclk;
    }
    Vtb_memory_extra___024root___timing_ready(vlSelf);
    Vtb_memory_extra___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VactTriggered, vlSelfRef.__VactTriggeredAcc);
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_memory_extra___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
    }
#endif
    Vtb_memory_extra___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VnbaTriggered, vlSelfRef.__VactTriggered);
    __VactExecute = Vtb_memory_extra___024root___trigger_anySet__act(vlSelfRef.__VactTriggered);
    if (__VactExecute) {
        vlSelfRef.__VactTriggeredAcc.fill(0ULL);
        Vtb_memory_extra___024root___timing_resume(vlSelf);
        {
            // Inlined CFunc: _eval_body__act
            if ((0x000000000000001dULL & vlSelfRef.__VactTriggered[0U])) {
                {
                    // Inlined CFunc: _act_comb__TOP__0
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
                }
            }
        }
    }
    return (__VactExecute);
}

bool Vtb_memory_extra___024root___eval_inact(Vtb_memory_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root___eval_inact\n"); );
    Vtb_memory_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VinactExecute;
    // Body
    __VinactExecute = vlSelfRef.__VdlySched.awaitingZeroDelay();
    if (__VinactExecute) {
        VL_FATAL_MT("tb_memory_extra.sv", 3, "", "ZERODLY: Design Verilated with '--no-sched-zero-delay', but #0 delay executed at runtime");
    }
    return (__VinactExecute);
}

void Vtb_memory_extra___024root___eval_body__nba(Vtb_memory_extra___024root* vlSelf);
void Vtb_memory_extra___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 1> &out);

bool Vtb_memory_extra___024root___eval_nba(Vtb_memory_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root___eval_nba\n"); );
    Vtb_memory_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = Vtb_memory_extra___024root___trigger_anySet__act(vlSelfRef.__VnbaTriggered);
    if (__VnbaExecute) {
        Vtb_memory_extra___024root___eval_body__nba(vlSelf);
        Vtb_memory_extra___024root___trigger_clear__act(vlSelfRef.__VnbaTriggered);
    }
    return (__VnbaExecute);
}

bool Vtb_memory_extra___024root___eval_obs(Vtb_memory_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root___eval_obs\n"); );
    Vtb_memory_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vtb_memory_extra___024root___eval_react(Vtb_memory_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root___eval_react\n"); );
    Vtb_memory_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

void Vtb_memory_extra___024root___eval_postponed(Vtb_memory_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root___eval_postponed\n"); );
    Vtb_memory_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

void Vtb_memory_extra___024root____VbeforeTrig_h3c0dae15__0(Vtb_memory_extra___024root* vlSelf, const char* __VeventDescription);
void Vtb_memory_extra___024root____VbeforeTrig_haf17a760__0(Vtb_memory_extra___024root* vlSelf, const char* __VeventDescription);
void Vtb_memory_extra___024root____VbeforeTrig_h26a6a82d__0(Vtb_memory_extra___024root* vlSelf, const char* __VeventDescription);

VlCoroutine Vtb_memory_extra___024root___eval_initial__TOP__Vtiming__0(Vtb_memory_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root___eval_initial__TOP__Vtiming__0\n"); );
    Vtb_memory_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ tb_memory_extra__DOT__unnamedblk1_1__DOT____Vrepeat0;
    tb_memory_extra__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ tb_memory_extra__DOT__unnamedblk1_2__DOT____Vrepeat1;
    tb_memory_extra__DOT__unnamedblk1_2__DOT____Vrepeat1 = 0;
    // Body
    vlSymsp->_vm_contextp__->dumpfile("wave.vcd"s);
    vlSymsp->_traceDumpOpen();
    vlSelfRef.tb_memory_extra__DOT__rst_n = 0U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_memory_extra.sv", 
                                         84);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    if (VL_UNLIKELY(((1U & (~ (IData)(vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__empty)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_memory_extra.sv:86: Assertion failed in %m: Async FIFO should reset empty\n",3, 'M',vlSymsp->name(),"tb_memory_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_memory_extra.sv", 86, "", false);
    }
    vlSelfRef.tb_memory_extra__DOT__rst_n = 1U;
    vlSelfRef.tb_memory_extra__DOT__memory_address = 1U;
    vlSelfRef.tb_memory_extra__DOT__memory_write_data = 0x5aU;
    vlSelfRef.tb_memory_extra__DOT__memory_write_enable = 1U;
    vlSelfRef.tb_memory_extra__DOT__memory_read_enable = 1U;
    Vtb_memory_extra___024root____VbeforeTrig_h3c0dae15__0(vlSelf, 
                                                           "@(posedge tb_memory_extra.memory_clk)");
    co_await vlSelfRef.__VtrigSched_h3c0dae15__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_memory_extra.memory_clk)", 
                                                         "tb_memory_extra.sv", 
                                                         93);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_memory_extra.sv", 
                                         94);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    vlSelfRef.tb_memory_extra__DOT__memory_write_enable = 0U;
    Vtb_memory_extra___024root____VbeforeTrig_h3c0dae15__0(vlSelf, 
                                                           "@(posedge tb_memory_extra.memory_clk)");
    co_await vlSelfRef.__VtrigSched_h3c0dae15__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_memory_extra.memory_clk)", 
                                                         "tb_memory_extra.sv", 
                                                         96);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_memory_extra.sv", 
                                         97);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    vlSelfRef.tb_memory_extra__DOT__memory_read_enable = 0U;
    if (VL_UNLIKELY(((0x5aU != (IData)(vlSelfRef.tb_memory_extra__DOT__dp_read_data))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_memory_extra.sv:100: Assertion failed in %m: Dual-port memory readback mismatch: got %h\n",4, 'M',vlSymsp->name(),"tb_memory_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000)
                     , '#',8,(IData)(vlSelfRef.tb_memory_extra__DOT__dp_read_data));
        VL_STOP_MT("tb_memory_extra.sv", 100, "", false);
    }
    vlSelfRef.tb_memory_extra__DOT__memory_write_enable = 1U;
    Vtb_memory_extra___024root____VbeforeTrig_h3c0dae15__0(vlSelf, 
                                                           "@(posedge tb_memory_extra.memory_clk)");
    co_await vlSelfRef.__VtrigSched_h3c0dae15__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_memory_extra.memory_clk)", 
                                                         "tb_memory_extra.sv", 
                                                         103);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_memory_extra.sv", 
                                         104);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    vlSelfRef.tb_memory_extra__DOT__memory_write_enable = 0U;
    Vtb_memory_extra___024root____VbeforeTrig_h3c0dae15__0(vlSelf, 
                                                           "@(posedge tb_memory_extra.memory_clk)");
    co_await vlSelfRef.__VtrigSched_h3c0dae15__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_memory_extra.memory_clk)", 
                                                         "tb_memory_extra.sv", 
                                                         106);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_memory_extra.sv", 
                                         107);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    if (VL_UNLIKELY(((0x5aU != vlSelfRef.tb_memory_extra__DOT__u_sram__DOT__ram
                      [(1U & (IData)(vlSelfRef.tb_memory_extra__DOT__u_sram__DOT__raddr_q))])))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_memory_extra.sv:109: Assertion failed in %m: SRAM readback mismatch: got %h\n",4, 'M',vlSymsp->name(),"tb_memory_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000)
                     , '#',8,vlSelfRef.tb_memory_extra__DOT__u_sram__DOT__ram
                     [(1U & (IData)(vlSelfRef.tb_memory_extra__DOT__u_sram__DOT__raddr_q))]);
        VL_STOP_MT("tb_memory_extra.sv", 109, "", false);
    }
    if (VL_UNLIKELY(((0U != (IData)(vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__cstate))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_memory_extra.sv:112: Assertion failed in %m: Single-clock FIFO should reset empty\n",3, 'M',vlSymsp->name(),"tb_memory_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_memory_extra.sv", 112, "", false);
    }
    vlSelfRef.tb_memory_extra__DOT__fifo_write_data = 0xa1U;
    vlSelfRef.tb_memory_extra__DOT__fifo_write_enable = 1U;
    tb_memory_extra__DOT__unnamedblk1_1__DOT____Vrepeat0 = 4U;
    while (VL_LTS_III(32, 0U, tb_memory_extra__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_memory_extra___024root____VbeforeTrig_h3c0dae15__0(vlSelf, 
                                                               "@(posedge tb_memory_extra.memory_clk)");
        co_await vlSelfRef.__VtrigSched_h3c0dae15__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_memory_extra.memory_clk)", 
                                                             "tb_memory_extra.sv", 
                                                             115);
        vlSelfRef.__Vm_traceActivity[3U] = 1U;
        tb_memory_extra__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (tb_memory_extra__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_memory_extra.sv", 
                                         116);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    vlSelfRef.tb_memory_extra__DOT__fifo_write_enable = 0U;
    if (VL_UNLIKELY(((1U != (IData)(vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__cstate))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_memory_extra.sv:119: Assertion failed in %m: Single-clock FIFO did not assert full after filling\n",3, 'M',vlSymsp->name(),"tb_memory_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_memory_extra.sv", 119, "", false);
    }
    vlSelfRef.tb_memory_extra__DOT__write_data = 0xd2U;
    vlSelfRef.tb_memory_extra__DOT__write_enable = 1U;
    Vtb_memory_extra___024root____VbeforeTrig_haf17a760__0(vlSelf, 
                                                           "@(posedge tb_memory_extra.wclk)");
    co_await vlSelfRef.__VtrigSched_haf17a760__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_memory_extra.wclk)", 
                                                         "tb_memory_extra.sv", 
                                                         123);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_memory_extra.sv", 
                                         124);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    vlSelfRef.tb_memory_extra__DOT__write_enable = 0U;
    tb_memory_extra__DOT__unnamedblk1_2__DOT____Vrepeat1 = 4U;
    while (VL_LTS_III(32, 0U, tb_memory_extra__DOT__unnamedblk1_2__DOT____Vrepeat1)) {
        Vtb_memory_extra___024root____VbeforeTrig_h26a6a82d__0(vlSelf, 
                                                               "@(posedge tb_memory_extra.rclk)");
        co_await vlSelfRef.__VtrigSched_h26a6a82d__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_memory_extra.rclk)", 
                                                             "tb_memory_extra.sv", 
                                                             126);
        vlSelfRef.__Vm_traceActivity[3U] = 1U;
        tb_memory_extra__DOT__unnamedblk1_2__DOT____Vrepeat1 
            = (tb_memory_extra__DOT__unnamedblk1_2__DOT____Vrepeat1 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_memory_extra.sv", 
                                         127);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    if (VL_UNLIKELY((vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__empty))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_memory_extra.sv:129: Assertion failed in %m: Async FIFO did not expose written data\n",3, 'M',vlSymsp->name(),"tb_memory_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_memory_extra.sv", 129, "", false);
    }
    vlSelfRef.tb_memory_extra__DOT__read_enable = 1U;
    Vtb_memory_extra___024root____VbeforeTrig_h26a6a82d__0(vlSelf, 
                                                           "@(posedge tb_memory_extra.rclk)");
    co_await vlSelfRef.__VtrigSched_h26a6a82d__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_memory_extra.rclk)", 
                                                         "tb_memory_extra.sv", 
                                                         132);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_memory_extra.sv", 
                                         133);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    vlSelfRef.tb_memory_extra__DOT__read_enable = 0U;
    if (VL_UNLIKELY(((0xd2U != (IData)(vlSelfRef.tb_memory_extra__DOT__read_data))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_memory_extra.sv:136: Assertion failed in %m: Async FIFO read mismatch: got %h\n",4, 'M',vlSymsp->name(),"tb_memory_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000)
                     , '#',8,(IData)(vlSelfRef.tb_memory_extra__DOT__read_data));
        VL_STOP_MT("tb_memory_extra.sv", 136, "", false);
    }
    VL_WRITEF_NX("PASS: tb_memory_extra (async_fifo write/read)\n",0);
    VL_FINISH_MT("tb_memory_extra.sv", 139, "");
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    co_return;
}

VlCoroutine Vtb_memory_extra___024root___eval_initial__TOP__Vtiming__1(Vtb_memory_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root___eval_initial__TOP__Vtiming__1\n"); );
    Vtb_memory_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (VL_LIKELY(!vlSymsp->_vm_contextp__->gotFinish())) {
        co_await vlSelfRef.__VdlySched.delay(0x0000000000000fa0ULL, 
                                             nullptr, 
                                             "tb_memory_extra.sv", 
                                             28);
        vlSelfRef.tb_memory_extra__DOT__memory_clk 
            = (1U & (~ (IData)(vlSelfRef.tb_memory_extra__DOT__memory_clk)));
    }
    co_return;
}

VlCoroutine Vtb_memory_extra___024root___eval_initial__TOP__Vtiming__2(Vtb_memory_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root___eval_initial__TOP__Vtiming__2\n"); );
    Vtb_memory_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (VL_LIKELY(!vlSymsp->_vm_contextp__->gotFinish())) {
        co_await vlSelfRef.__VdlySched.delay(0x0000000000001b58ULL, 
                                             nullptr, 
                                             "tb_memory_extra.sv", 
                                             27);
        vlSelfRef.tb_memory_extra__DOT__rclk = (1U 
                                                & (~ (IData)(vlSelfRef.tb_memory_extra__DOT__rclk)));
    }
    co_return;
}

VlCoroutine Vtb_memory_extra___024root___eval_initial__TOP__Vtiming__3(Vtb_memory_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root___eval_initial__TOP__Vtiming__3\n"); );
    Vtb_memory_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (VL_LIKELY(!vlSymsp->_vm_contextp__->gotFinish())) {
        co_await vlSelfRef.__VdlySched.delay(0x0000000000001388ULL, 
                                             nullptr, 
                                             "tb_memory_extra.sv", 
                                             26);
        vlSelfRef.tb_memory_extra__DOT__wclk = (1U 
                                                & (~ (IData)(vlSelfRef.tb_memory_extra__DOT__wclk)));
    }
    co_return;
}

bool Vtb_memory_extra___024root___trigger_anySet__ico(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root___trigger_anySet__ico\n"); );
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

bool Vtb_memory_extra___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root___trigger_anySet__act\n"); );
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

void Vtb_memory_extra___024root___nba_sequent__TOP__0(Vtb_memory_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root___nba_sequent__TOP__0\n"); );
    Vtb_memory_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*7:0*/ __VdlyVal__tb_memory_extra__DOT__u_dp_memory__DOT__dp_ram__v0;
    __VdlyVal__tb_memory_extra__DOT__u_dp_memory__DOT__dp_ram__v0 = 0;
    CData/*0:0*/ __VdlyDim0__tb_memory_extra__DOT__u_dp_memory__DOT__dp_ram__v0;
    __VdlyDim0__tb_memory_extra__DOT__u_dp_memory__DOT__dp_ram__v0 = 0;
    CData/*0:0*/ __VdlySet__tb_memory_extra__DOT__u_dp_memory__DOT__dp_ram__v0;
    __VdlySet__tb_memory_extra__DOT__u_dp_memory__DOT__dp_ram__v0 = 0;
    CData/*0:0*/ __VdlyVal__tb_memory_extra__DOT__u_sram__DOT__ram__v0;
    __VdlyVal__tb_memory_extra__DOT__u_sram__DOT__ram__v0 = 0;
    CData/*0:0*/ __VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v0;
    __VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v0 = 0;
    CData/*0:0*/ __VdlySet__tb_memory_extra__DOT__u_sram__DOT__ram__v0;
    __VdlySet__tb_memory_extra__DOT__u_sram__DOT__ram__v0 = 0;
    CData/*0:0*/ __VdlyVal__tb_memory_extra__DOT__u_sram__DOT__ram__v1;
    __VdlyVal__tb_memory_extra__DOT__u_sram__DOT__ram__v1 = 0;
    CData/*0:0*/ __VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v1;
    __VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v1 = 0;
    CData/*0:0*/ __VdlyVal__tb_memory_extra__DOT__u_sram__DOT__ram__v2;
    __VdlyVal__tb_memory_extra__DOT__u_sram__DOT__ram__v2 = 0;
    CData/*0:0*/ __VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v2;
    __VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v2 = 0;
    CData/*0:0*/ __VdlyVal__tb_memory_extra__DOT__u_sram__DOT__ram__v3;
    __VdlyVal__tb_memory_extra__DOT__u_sram__DOT__ram__v3 = 0;
    CData/*0:0*/ __VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v3;
    __VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v3 = 0;
    CData/*0:0*/ __VdlyVal__tb_memory_extra__DOT__u_sram__DOT__ram__v4;
    __VdlyVal__tb_memory_extra__DOT__u_sram__DOT__ram__v4 = 0;
    CData/*0:0*/ __VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v4;
    __VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v4 = 0;
    CData/*0:0*/ __VdlyVal__tb_memory_extra__DOT__u_sram__DOT__ram__v5;
    __VdlyVal__tb_memory_extra__DOT__u_sram__DOT__ram__v5 = 0;
    CData/*0:0*/ __VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v5;
    __VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v5 = 0;
    CData/*0:0*/ __VdlyVal__tb_memory_extra__DOT__u_sram__DOT__ram__v6;
    __VdlyVal__tb_memory_extra__DOT__u_sram__DOT__ram__v6 = 0;
    CData/*0:0*/ __VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v6;
    __VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v6 = 0;
    CData/*0:0*/ __VdlyVal__tb_memory_extra__DOT__u_sram__DOT__ram__v7;
    __VdlyVal__tb_memory_extra__DOT__u_sram__DOT__ram__v7 = 0;
    CData/*0:0*/ __VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v7;
    __VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v7 = 0;
    // Body
    __VdlySet__tb_memory_extra__DOT__u_dp_memory__DOT__dp_ram__v0 = 0U;
    __VdlySet__tb_memory_extra__DOT__u_sram__DOT__ram__v0 = 0U;
    if (vlSelfRef.tb_memory_extra__DOT__memory_write_enable) {
        __VdlyVal__tb_memory_extra__DOT__u_dp_memory__DOT__dp_ram__v0 
            = vlSelfRef.tb_memory_extra__DOT__memory_write_data;
        __VdlyDim0__tb_memory_extra__DOT__u_dp_memory__DOT__dp_ram__v0 
            = (1U & (IData)(vlSelfRef.tb_memory_extra__DOT__memory_address));
        __VdlySet__tb_memory_extra__DOT__u_dp_memory__DOT__dp_ram__v0 = 1U;
        __VdlyVal__tb_memory_extra__DOT__u_sram__DOT__ram__v0 
            = (1U & (IData)(vlSelfRef.tb_memory_extra__DOT__memory_write_data));
        __VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v0 
            = (1U & (IData)(vlSelfRef.tb_memory_extra__DOT__memory_address));
        __VdlySet__tb_memory_extra__DOT__u_sram__DOT__ram__v0 = 1U;
        __VdlyVal__tb_memory_extra__DOT__u_sram__DOT__ram__v1 
            = (1U & ((IData)(vlSelfRef.tb_memory_extra__DOT__memory_write_data) 
                     >> 1U));
        __VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v1 
            = (1U & (IData)(vlSelfRef.tb_memory_extra__DOT__memory_address));
        __VdlyVal__tb_memory_extra__DOT__u_sram__DOT__ram__v2 
            = (1U & ((IData)(vlSelfRef.tb_memory_extra__DOT__memory_write_data) 
                     >> 2U));
        __VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v2 
            = (1U & (IData)(vlSelfRef.tb_memory_extra__DOT__memory_address));
        __VdlyVal__tb_memory_extra__DOT__u_sram__DOT__ram__v3 
            = (1U & ((IData)(vlSelfRef.tb_memory_extra__DOT__memory_write_data) 
                     >> 3U));
        __VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v3 
            = (1U & (IData)(vlSelfRef.tb_memory_extra__DOT__memory_address));
        __VdlyVal__tb_memory_extra__DOT__u_sram__DOT__ram__v4 
            = (1U & ((IData)(vlSelfRef.tb_memory_extra__DOT__memory_write_data) 
                     >> 4U));
        __VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v4 
            = (1U & (IData)(vlSelfRef.tb_memory_extra__DOT__memory_address));
        __VdlyVal__tb_memory_extra__DOT__u_sram__DOT__ram__v5 
            = (1U & ((IData)(vlSelfRef.tb_memory_extra__DOT__memory_write_data) 
                     >> 5U));
        __VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v5 
            = (1U & (IData)(vlSelfRef.tb_memory_extra__DOT__memory_address));
        __VdlyVal__tb_memory_extra__DOT__u_sram__DOT__ram__v6 
            = (1U & ((IData)(vlSelfRef.tb_memory_extra__DOT__memory_write_data) 
                     >> 6U));
        __VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v6 
            = (1U & (IData)(vlSelfRef.tb_memory_extra__DOT__memory_address));
        __VdlyVal__tb_memory_extra__DOT__u_sram__DOT__ram__v7 
            = (1U & ((IData)(vlSelfRef.tb_memory_extra__DOT__memory_write_data) 
                     >> 7U));
        __VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v7 
            = (1U & (IData)(vlSelfRef.tb_memory_extra__DOT__memory_address));
    }
    if ((1U & (~ (IData)(vlSelfRef.tb_memory_extra__DOT__memory_write_enable)))) {
        vlSelfRef.tb_memory_extra__DOT__u_sram__DOT__raddr_q 
            = vlSelfRef.tb_memory_extra__DOT__memory_address;
    }
    if (vlSelfRef.tb_memory_extra__DOT__memory_read_enable) {
        vlSelfRef.tb_memory_extra__DOT__dp_read_data 
            = vlSelfRef.tb_memory_extra__DOT__u_dp_memory__DOT__dp_ram
            [(1U & (IData)(vlSelfRef.tb_memory_extra__DOT__memory_address))];
    }
    if (__VdlySet__tb_memory_extra__DOT__u_sram__DOT__ram__v0) {
        vlSelfRef.tb_memory_extra__DOT__u_sram__DOT__ram[__VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v0] 
            = ((0xfeU & vlSelfRef.tb_memory_extra__DOT__u_sram__DOT__ram
                [__VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v0]) 
               | __VdlyVal__tb_memory_extra__DOT__u_sram__DOT__ram__v0);
        vlSelfRef.tb_memory_extra__DOT__u_sram__DOT__ram[__VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v1] 
            = ((0xfdU & vlSelfRef.tb_memory_extra__DOT__u_sram__DOT__ram
                [__VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v1]) 
               | ((CData)((IData)(__VdlyVal__tb_memory_extra__DOT__u_sram__DOT__ram__v1)) 
                  << 1U));
        vlSelfRef.tb_memory_extra__DOT__u_sram__DOT__ram[__VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v2] 
            = ((0xfbU & vlSelfRef.tb_memory_extra__DOT__u_sram__DOT__ram
                [__VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v2]) 
               | ((CData)((IData)(__VdlyVal__tb_memory_extra__DOT__u_sram__DOT__ram__v2)) 
                  << 2U));
        vlSelfRef.tb_memory_extra__DOT__u_sram__DOT__ram[__VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v3] 
            = ((0xf7U & vlSelfRef.tb_memory_extra__DOT__u_sram__DOT__ram
                [__VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v3]) 
               | ((CData)((IData)(__VdlyVal__tb_memory_extra__DOT__u_sram__DOT__ram__v3)) 
                  << 3U));
        vlSelfRef.tb_memory_extra__DOT__u_sram__DOT__ram[__VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v4] 
            = ((0xefU & vlSelfRef.tb_memory_extra__DOT__u_sram__DOT__ram
                [__VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v4]) 
               | ((CData)((IData)(__VdlyVal__tb_memory_extra__DOT__u_sram__DOT__ram__v4)) 
                  << 4U));
        vlSelfRef.tb_memory_extra__DOT__u_sram__DOT__ram[__VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v5] 
            = ((0xdfU & vlSelfRef.tb_memory_extra__DOT__u_sram__DOT__ram
                [__VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v5]) 
               | ((CData)((IData)(__VdlyVal__tb_memory_extra__DOT__u_sram__DOT__ram__v5)) 
                  << 5U));
        vlSelfRef.tb_memory_extra__DOT__u_sram__DOT__ram[__VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v6] 
            = ((0xbfU & vlSelfRef.tb_memory_extra__DOT__u_sram__DOT__ram
                [__VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v6]) 
               | ((CData)((IData)(__VdlyVal__tb_memory_extra__DOT__u_sram__DOT__ram__v6)) 
                  << 6U));
        vlSelfRef.tb_memory_extra__DOT__u_sram__DOT__ram[__VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v7] 
            = ((0x7fU & vlSelfRef.tb_memory_extra__DOT__u_sram__DOT__ram
                [__VdlyDim0__tb_memory_extra__DOT__u_sram__DOT__ram__v7]) 
               | ((CData)((IData)(__VdlyVal__tb_memory_extra__DOT__u_sram__DOT__ram__v7)) 
                  << 7U));
    }
    if (__VdlySet__tb_memory_extra__DOT__u_dp_memory__DOT__dp_ram__v0) {
        vlSelfRef.tb_memory_extra__DOT__u_dp_memory__DOT__dp_ram[__VdlyDim0__tb_memory_extra__DOT__u_dp_memory__DOT__dp_ram__v0] 
            = __VdlyVal__tb_memory_extra__DOT__u_dp_memory__DOT__dp_ram__v0;
    }
}

void Vtb_memory_extra___024root___eval_body__nba(Vtb_memory_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root___eval_body__nba\n"); );
    Vtb_memory_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VnbaTriggered[0U])) {
        Vtb_memory_extra___024root___nba_sequent__TOP__0(vlSelf);
        vlSelfRef.__Vm_traceActivity[4U] = 1U;
    }
    if ((6ULL & vlSelfRef.__VnbaTriggered[0U])) {
        {
            // Inlined CFunc: _nba_sequent__TOP__1
            vlSelfRef.__Vdly__tb_memory_extra__DOT__u_async_fifo__DOT__wr_ptr 
                = vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__wr_ptr;
            vlSelfRef.__VdlySet__tb_memory_extra__DOT__u_async_fifo__DOT__fifo_mem__v0 = 0U;
            if (vlSelfRef.tb_memory_extra__DOT__rst_n) {
                if (((IData)(vlSelfRef.tb_memory_extra__DOT__write_enable) 
                     & (~ (IData)(vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__full)))) {
                    vlSelfRef.__Vdly__tb_memory_extra__DOT__u_async_fifo__DOT__wr_ptr 
                        = (7U & ((IData)(1U) + (IData)(vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__wr_ptr)));
                    vlSelfRef.__VdlyVal__tb_memory_extra__DOT__u_async_fifo__DOT__fifo_mem__v0 
                        = vlSelfRef.tb_memory_extra__DOT__write_data;
                    vlSelfRef.__VdlyDim0__tb_memory_extra__DOT__u_async_fifo__DOT__fifo_mem__v0 
                        = (3U & (IData)(vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__wr_ptr));
                    vlSelfRef.__VdlySet__tb_memory_extra__DOT__u_async_fifo__DOT__fifo_mem__v0 = 1U;
                }
                vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__rd_ptr_gray_sync 
                    = vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__rd_ptr_gray;
            } else {
                vlSelfRef.__Vdly__tb_memory_extra__DOT__u_async_fifo__DOT__wr_ptr = 0U;
                vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__rd_ptr_gray_sync = 0U;
            }
        }
    }
    if ((0x000000000000000aULL & vlSelfRef.__VnbaTriggered[0U])) {
        {
            // Inlined CFunc: _nba_sequent__TOP__2
            CData/*2:0*/ __Vinline_0__nba_sequent__TOP__2___Vfunc_tb_memory_extra__DOT__u_async_fifo__DOT__bin_to_gray__1__Vfuncout;
            __Vinline_0__nba_sequent__TOP__2___Vfunc_tb_memory_extra__DOT__u_async_fifo__DOT__bin_to_gray__1__Vfuncout = 0;
            CData/*2:0*/ __Vinline_0__nba_sequent__TOP__2___Vfunc_tb_memory_extra__DOT__u_async_fifo__DOT__bin_to_gray__1__bin;
            __Vinline_0__nba_sequent__TOP__2___Vfunc_tb_memory_extra__DOT__u_async_fifo__DOT__bin_to_gray__1__bin = 0;
            CData/*2:0*/ __Vinline_0__nba_sequent__TOP__2___Vdly__tb_memory_extra__DOT__u_async_fifo__DOT__rd_ptr;
            __Vinline_0__nba_sequent__TOP__2___Vdly__tb_memory_extra__DOT__u_async_fifo__DOT__rd_ptr = 0;
            __Vinline_0__nba_sequent__TOP__2___Vdly__tb_memory_extra__DOT__u_async_fifo__DOT__rd_ptr 
                = vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__rd_ptr;
            if (vlSelfRef.tb_memory_extra__DOT__rst_n) {
                if (((IData)(vlSelfRef.tb_memory_extra__DOT__read_enable) 
                     & (~ (IData)(vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__empty)))) {
                    __Vinline_0__nba_sequent__TOP__2___Vdly__tb_memory_extra__DOT__u_async_fifo__DOT__rd_ptr 
                        = (7U & ((IData)(1U) + (IData)(vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__rd_ptr)));
                    vlSelfRef.tb_memory_extra__DOT__read_data 
                        = vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__fifo_mem
                        [(3U & (IData)(vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__rd_ptr))];
                }
                vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__wr_ptr_gray_sync 
                    = vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__wr_ptr_gray;
                __Vinline_0__nba_sequent__TOP__2___Vfunc_tb_memory_extra__DOT__u_async_fifo__DOT__bin_to_gray__1__bin 
                    = vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__rd_ptr;
                __Vinline_0__nba_sequent__TOP__2___Vfunc_tb_memory_extra__DOT__u_async_fifo__DOT__bin_to_gray__1__Vfuncout 
                    = (__Vinline_0__nba_sequent__TOP__2___Vfunc_tb_memory_extra__DOT__u_async_fifo__DOT__bin_to_gray__1__bin 
                       ^ (__Vinline_0__nba_sequent__TOP__2___Vfunc_tb_memory_extra__DOT__u_async_fifo__DOT__bin_to_gray__1__bin 
                          >> 1U));
                vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__rd_ptr_gray 
                    = __Vinline_0__nba_sequent__TOP__2___Vfunc_tb_memory_extra__DOT__u_async_fifo__DOT__bin_to_gray__1__Vfuncout;
            } else {
                __Vinline_0__nba_sequent__TOP__2___Vdly__tb_memory_extra__DOT__u_async_fifo__DOT__rd_ptr = 0U;
                vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__wr_ptr_gray_sync = 0U;
                vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__rd_ptr_gray = 0U;
            }
            vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__rd_ptr 
                = __Vinline_0__nba_sequent__TOP__2___Vdly__tb_memory_extra__DOT__u_async_fifo__DOT__rd_ptr;
            vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__empty 
                = ((IData)(vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__rd_ptr_gray) 
                   == (IData)(vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__wr_ptr_gray_sync));
        }
        vlSelfRef.__Vm_traceActivity[5U] = 1U;
    }
    if ((3ULL & vlSelfRef.__VnbaTriggered[0U])) {
        {
            // Inlined CFunc: _nba_sequent__TOP__3
            if (vlSelfRef.tb_memory_extra__DOT__rst_n) {
                vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__rptr 
                    = vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__rptr;
                vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__wptr 
                    = (((IData)(vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__wptr_en) 
                        & (3U == (IData)(vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__wptr)))
                        ? 0U : (0x0000000fU & ((IData)(vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__wptr_en)
                                                ? ((IData)(1U) 
                                                   + (IData)(vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__wptr))
                                                : (IData)(vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__wptr))));
                vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__cstate 
                    = vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__nstate;
            } else {
                vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__rptr = 0U;
                vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__wptr = 0U;
                vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__cstate = 0U;
            }
        }
        vlSelfRef.__Vm_traceActivity[6U] = 1U;
    }
    if ((6ULL & vlSelfRef.__VnbaTriggered[0U])) {
        {
            // Inlined CFunc: _nba_sequent__TOP__4
            CData/*2:0*/ __Vinline_0__nba_sequent__TOP__4___Vfunc_tb_memory_extra__DOT__u_async_fifo__DOT__bin_to_gray__0__Vfuncout;
            __Vinline_0__nba_sequent__TOP__4___Vfunc_tb_memory_extra__DOT__u_async_fifo__DOT__bin_to_gray__0__Vfuncout = 0;
            CData/*2:0*/ __Vinline_0__nba_sequent__TOP__4___Vfunc_tb_memory_extra__DOT__u_async_fifo__DOT__bin_to_gray__0__bin;
            __Vinline_0__nba_sequent__TOP__4___Vfunc_tb_memory_extra__DOT__u_async_fifo__DOT__bin_to_gray__0__bin = 0;
            if (vlSelfRef.__VdlySet__tb_memory_extra__DOT__u_async_fifo__DOT__fifo_mem__v0) {
                vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__fifo_mem[vlSelfRef.__VdlyDim0__tb_memory_extra__DOT__u_async_fifo__DOT__fifo_mem__v0] 
                    = vlSelfRef.__VdlyVal__tb_memory_extra__DOT__u_async_fifo__DOT__fifo_mem__v0;
            }
            if (vlSelfRef.tb_memory_extra__DOT__rst_n) {
                __Vinline_0__nba_sequent__TOP__4___Vfunc_tb_memory_extra__DOT__u_async_fifo__DOT__bin_to_gray__0__bin 
                    = vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__wr_ptr;
                __Vinline_0__nba_sequent__TOP__4___Vfunc_tb_memory_extra__DOT__u_async_fifo__DOT__bin_to_gray__0__Vfuncout 
                    = (__Vinline_0__nba_sequent__TOP__4___Vfunc_tb_memory_extra__DOT__u_async_fifo__DOT__bin_to_gray__0__bin 
                       ^ (__Vinline_0__nba_sequent__TOP__4___Vfunc_tb_memory_extra__DOT__u_async_fifo__DOT__bin_to_gray__0__bin 
                          >> 1U));
                vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__wr_ptr_gray 
                    = __Vinline_0__nba_sequent__TOP__4___Vfunc_tb_memory_extra__DOT__u_async_fifo__DOT__bin_to_gray__0__Vfuncout;
            } else {
                vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__wr_ptr_gray = 0U;
            }
            vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__wr_ptr 
                = vlSelfRef.__Vdly__tb_memory_extra__DOT__u_async_fifo__DOT__wr_ptr;
            vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__full 
                = ((IData)(vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__wr_ptr_gray) 
                   == ((6U & ((~ ((IData)(vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__rd_ptr_gray_sync) 
                                  >> 1U)) << 1U)) | 
                       (1U & (IData)(vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__rd_ptr_gray_sync))));
        }
        vlSelfRef.__Vm_traceActivity[7U] = 1U;
    }
    if ((0x000000000000001fULL & vlSelfRef.__VnbaTriggered[0U])) {
        {
            // Inlined CFunc: _act_comb__TOP__0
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
                                & (- (IData)((3U != (IData)(vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__rptr))))));
            } else {
                vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__wptr_en = 0U;
                vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__nstate 
                    = vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__cstate;
            }
        }
    }
}

void Vtb_memory_extra___024root___timing_ready(Vtb_memory_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root___timing_ready\n"); );
    Vtb_memory_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VtrigSched_h3c0dae15__0.ready("@(posedge tb_memory_extra.memory_clk)");
    }
    if ((4ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VtrigSched_haf17a760__0.ready("@(posedge tb_memory_extra.wclk)");
    }
    if ((8ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VtrigSched_h26a6a82d__0.ready("@(posedge tb_memory_extra.rclk)");
    }
}

void Vtb_memory_extra___024root___timing_resume(Vtb_memory_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root___timing_resume\n"); );
    Vtb_memory_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VtrigSched_h3c0dae15__0.moveToResumeQueue(
                                                          "@(posedge tb_memory_extra.memory_clk)");
    vlSelfRef.__VtrigSched_haf17a760__0.moveToResumeQueue(
                                                          "@(posedge tb_memory_extra.wclk)");
    vlSelfRef.__VtrigSched_h26a6a82d__0.moveToResumeQueue(
                                                          "@(posedge tb_memory_extra.rclk)");
    vlSelfRef.__VtrigSched_h3c0dae15__0.resume("@(posedge tb_memory_extra.memory_clk)");
    vlSelfRef.__VtrigSched_haf17a760__0.resume("@(posedge tb_memory_extra.wclk)");
    vlSelfRef.__VtrigSched_h26a6a82d__0.resume("@(posedge tb_memory_extra.rclk)");
    if ((0x0000000000000010ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VdlySched.resume();
    }
}

void Vtb_memory_extra___024root___trigger_orInto__act_vec_vec(VlUnpacked<QData/*63:0*/, 1> &out, const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root___trigger_orInto__act_vec_vec\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = (out[n] | in[n]);
        n = ((IData)(1U) + n);
    } while ((0U >= n));
}

void Vtb_memory_extra___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 1> &out) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root___trigger_clear__act\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = 0ULL;
        n = ((IData)(1U) + n);
    } while ((1U > n));
}

void Vtb_memory_extra___024root____VbeforeTrig_h3c0dae15__0(Vtb_memory_extra___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root____VbeforeTrig_h3c0dae15__0\n"); );
    Vtb_memory_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 1> __VTmp;
    // Body
    __VTmp[0U] = (QData)((IData)(((IData)(vlSelfRef.tb_memory_extra__DOT__memory_clk) 
                                  & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_memory_extra__DOT__memory_clk__0)))));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_memory_extra__DOT__memory_clk__0 
        = vlSelfRef.tb_memory_extra__DOT__memory_clk;
    if ((1ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_h3c0dae15__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h3c0dae15__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h3c0dae15__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h3c0dae15__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h3c0dae15__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
}

void Vtb_memory_extra___024root____VbeforeTrig_haf17a760__0(Vtb_memory_extra___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root____VbeforeTrig_haf17a760__0\n"); );
    Vtb_memory_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 1> __VTmp;
    // Body
    __VTmp[0U] = (QData)((IData)((((IData)(vlSelfRef.tb_memory_extra__DOT__wclk) 
                                   & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_memory_extra__DOT__wclk__0))) 
                                  << 2U)));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_memory_extra__DOT__wclk__0 
        = vlSelfRef.tb_memory_extra__DOT__wclk;
    if ((4ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_haf17a760__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
}

void Vtb_memory_extra___024root____VbeforeTrig_h26a6a82d__0(Vtb_memory_extra___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root____VbeforeTrig_h26a6a82d__0\n"); );
    Vtb_memory_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 1> __VTmp;
    // Body
    __VTmp[0U] = (QData)((IData)((((IData)(vlSelfRef.tb_memory_extra__DOT__rclk) 
                                   & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_memory_extra__DOT__rclk__0))) 
                                  << 3U)));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_memory_extra__DOT__rclk__0 
        = vlSelfRef.tb_memory_extra__DOT__rclk;
    if ((8ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_h26a6a82d__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h26a6a82d__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
}

#ifdef VL_DEBUG
void Vtb_memory_extra___024root___eval_debug_assertions(Vtb_memory_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root___eval_debug_assertions\n"); );
    Vtb_memory_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
