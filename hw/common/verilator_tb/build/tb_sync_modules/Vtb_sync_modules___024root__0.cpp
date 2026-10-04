// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_sync_modules.h for the primary calling header

#include "Vtb_sync_modules__pch.h"

VlCoroutine Vtb_sync_modules___024root___eval_initial__TOP__Vtiming__0(Vtb_sync_modules___024root* vlSelf);
VlCoroutine Vtb_sync_modules___024root___eval_initial__TOP__Vtiming__1(Vtb_sync_modules___024root* vlSelf);
VlCoroutine Vtb_sync_modules___024root___eval_initial__TOP__Vtiming__2(Vtb_sync_modules___024root* vlSelf);
VlCoroutine Vtb_sync_modules___024root___eval_initial__TOP__Vtiming__3(Vtb_sync_modules___024root* vlSelf);
VlCoroutine Vtb_sync_modules___024root___eval_initial__TOP__Vtiming__4(Vtb_sync_modules___024root* vlSelf);
VlCoroutine Vtb_sync_modules___024root___eval_initial__TOP__Vtiming__5(Vtb_sync_modules___024root* vlSelf);

void Vtb_sync_modules___024root___eval_initial(Vtb_sync_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root___eval_initial\n"); );
    Vtb_sync_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_sync_modules___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    vlSelfRef.__Vm_traceActivity[2U] = 1U;
    Vtb_sync_modules___024root___eval_initial__TOP__Vtiming__1(vlSelf);
    Vtb_sync_modules___024root___eval_initial__TOP__Vtiming__2(vlSelf);
    Vtb_sync_modules___024root___eval_initial__TOP__Vtiming__3(vlSelf);
    Vtb_sync_modules___024root___eval_initial__TOP__Vtiming__4(vlSelf);
    Vtb_sync_modules___024root___eval_initial__TOP__Vtiming__5(vlSelf);
}

void Vtb_sync_modules___024root___eval_sample(Vtb_sync_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root___eval_sample\n"); );
    Vtb_sync_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_sync_modules___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

bool Vtb_sync_modules___024root___eval_ico(Vtb_sync_modules___024root* vlSelf, CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root___eval_ico\n"); );
    Vtb_sync_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VicoTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VicoTriggered[0U]) 
                                     | (IData)((IData)(firstIteration)));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_sync_modules___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
    }
#endif
    return (0U);
}

void Vtb_sync_modules___024root___timing_ready(Vtb_sync_modules___024root* vlSelf);
void Vtb_sync_modules___024root___trigger_orInto__act_vec_vec(VlUnpacked<QData/*63:0*/, 1> &out, const VlUnpacked<QData/*63:0*/, 1> &in);
#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_sync_modules___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG
bool Vtb_sync_modules___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in);
void Vtb_sync_modules___024root___timing_resume(Vtb_sync_modules___024root* vlSelf);

bool Vtb_sync_modules___024root___eval_act(Vtb_sync_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root___eval_act\n"); );
    Vtb_sync_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VactExecute;
    // Body
    {
        // Inlined CFunc: _eval_triggers_vec__act
        vlSelfRef.__VactTriggered[0U] = (QData)((IData)(
                                                        (((((~ (IData)(vlSelfRef.tb_sync_modules__DOT__edge_clk)) 
                                                            & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__edge_clk__0)) 
                                                           << 0x0000000aU) 
                                                          | ((((~ (IData)(vlSelfRef.tb_sync_modules__DOT__sync_clk)) 
                                                               & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__sync_clk__0)) 
                                                              << 9U) 
                                                             | (vlSelfRef.__VdlySched.awaitingCurrentTime() 
                                                                << 8U))) 
                                                         | (((((((IData)(vlSelfRef.tb_sync_modules__DOT__rclk) 
                                                                 & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__rclk__0))) 
                                                                << 3U) 
                                                               | (((~ (IData)(vlSelfRef.tb_sync_modules__DOT__rarst_n)) 
                                                                   & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__rarst_n__0)) 
                                                                  << 2U)) 
                                                              | ((((IData)(vlSelfRef.tb_sync_modules__DOT__wclk) 
                                                                   & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__wclk__0))) 
                                                                  << 1U) 
                                                                 | ((~ (IData)(vlSelfRef.tb_sync_modules__DOT__warst_n)) 
                                                                    & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__warst_n__0)))) 
                                                             << 4U) 
                                                            | (((((IData)(vlSelfRef.tb_sync_modules__DOT__sync_clk) 
                                                                  & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__sync_clk__0))) 
                                                                 << 3U) 
                                                                | (((~ (IData)(vlSelfRef.tb_sync_modules__DOT__sync_arst_n)) 
                                                                    & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__sync_arst_n__0)) 
                                                                   << 2U)) 
                                                               | ((((IData)(vlSelfRef.tb_sync_modules__DOT__edge_clk) 
                                                                    & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__edge_clk__0))) 
                                                                   << 1U) 
                                                                  | ((~ (IData)(vlSelfRef.tb_sync_modules__DOT__edge_arst_n)) 
                                                                     & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__edge_arst_n__0))))))));
        vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__edge_arst_n__0 
            = vlSelfRef.tb_sync_modules__DOT__edge_arst_n;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__edge_clk__0 
            = vlSelfRef.tb_sync_modules__DOT__edge_clk;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__sync_arst_n__0 
            = vlSelfRef.tb_sync_modules__DOT__sync_arst_n;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__sync_clk__0 
            = vlSelfRef.tb_sync_modules__DOT__sync_clk;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__warst_n__0 
            = vlSelfRef.tb_sync_modules__DOT__warst_n;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__wclk__0 
            = vlSelfRef.tb_sync_modules__DOT__wclk;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__rarst_n__0 
            = vlSelfRef.tb_sync_modules__DOT__rarst_n;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__rclk__0 
            = vlSelfRef.tb_sync_modules__DOT__rclk;
    }
    Vtb_sync_modules___024root___timing_ready(vlSelf);
    Vtb_sync_modules___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VactTriggered, vlSelfRef.__VactTriggeredAcc);
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_sync_modules___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
    }
#endif
    Vtb_sync_modules___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VnbaTriggered, vlSelfRef.__VactTriggered);
    __VactExecute = Vtb_sync_modules___024root___trigger_anySet__act(vlSelfRef.__VactTriggered);
    if (__VactExecute) {
        vlSelfRef.__VactTriggeredAcc.fill(0ULL);
        Vtb_sync_modules___024root___timing_resume(vlSelf);
        {
            // Inlined CFunc: _eval_body__act
            if ((0x00000000000007aaULL & vlSelfRef.__VactTriggered[0U])) {
                {
                    // Inlined CFunc: _act_comb__TOP__0
                    vlSelfRef.tb_sync_modules__DOT__u_sync_ff__DOT__sync_d 
                        = ((2U & ((IData)(vlSelfRef.tb_sync_modules__DOT__u_sync_ff__DOT__sync_q) 
                                  << 1U)) | (IData)(vlSelfRef.tb_sync_modules__DOT__sync_data_in));
                    vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_d 
                        = ((2U & ((IData)(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                  << 1U)) | (IData)(vlSelfRef.tb_sync_modules__DOT__edge_data_in));
                }
            }
        }
    }
    return (__VactExecute);
}

bool Vtb_sync_modules___024root___eval_inact(Vtb_sync_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root___eval_inact\n"); );
    Vtb_sync_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VinactExecute;
    // Body
    __VinactExecute = vlSelfRef.__VdlySched.awaitingZeroDelay();
    if (__VinactExecute) {
        VL_FATAL_MT("/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 3, "", "ZERODLY: Design Verilated with '--no-sched-zero-delay', but #0 delay executed at runtime");
    }
    return (__VinactExecute);
}

void Vtb_sync_modules___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 1> &out);

bool Vtb_sync_modules___024root___eval_nba(Vtb_sync_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root___eval_nba\n"); );
    Vtb_sync_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = Vtb_sync_modules___024root___trigger_anySet__act(vlSelfRef.__VnbaTriggered);
    if (__VnbaExecute) {
        {
            // Inlined CFunc: _eval_body__nba
            if ((0x00000000000000c0ULL & vlSelfRef.__VnbaTriggered[0U])) {
                {
                    // Inlined CFunc: _nba_sequent__TOP__0
                    vlSelfRef.tb_sync_modules__DOT__u_async_ff__DOT__sync_q 
                        = ((IData)(vlSelfRef.tb_sync_modules__DOT__rarst_n)
                            ? ((0x0000ff00U & ((IData)(vlSelfRef.tb_sync_modules__DOT__u_async_ff__DOT__sync_q) 
                                               << 8U)) 
                               | (IData)(vlSelfRef.tb_sync_modules__DOT__u_async_ff__DOT__sync_w))
                            : 0U);
                }
            }
            if ((0x000000000000000cULL & vlSelfRef.__VnbaTriggered[0U])) {
                {
                    // Inlined CFunc: _nba_sequent__TOP__1
                    vlSelfRef.tb_sync_modules__DOT__u_sync_ff__DOT__sync_q 
                        = ((IData)(vlSelfRef.tb_sync_modules__DOT__sync_arst_n)
                            ? (IData)(vlSelfRef.tb_sync_modules__DOT__u_sync_ff__DOT__sync_d)
                            : 0U);
                }
            }
            if ((3ULL & vlSelfRef.__VnbaTriggered[0U])) {
                {
                    // Inlined CFunc: _nba_sequent__TOP__2
                    vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__data_stream_q 
                        = ((IData)(vlSelfRef.tb_sync_modules__DOT__edge_arst_n) 
                           && (1U & ((IData)(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                     >> 1U)));
                    vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q 
                        = ((IData)(vlSelfRef.tb_sync_modules__DOT__edge_arst_n)
                            ? (IData)(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_d)
                            : 0U);
                }
                vlSelfRef.__Vm_traceActivity[4U] = 1U;
            }
            if ((0x0000000000000030ULL & vlSelfRef.__VnbaTriggered[0U])) {
                {
                    // Inlined CFunc: _nba_sequent__TOP__3
                    vlSelfRef.tb_sync_modules__DOT__u_async_ff__DOT__sync_w 
                        = ((IData)(vlSelfRef.tb_sync_modules__DOT__warst_n)
                            ? (IData)(vlSelfRef.tb_sync_modules__DOT__async_data_in)
                            : 0U);
                }
            }
            if ((0x00000000000007aeULL & vlSelfRef.__VnbaTriggered[0U])) {
                {
                    // Inlined CFunc: _nba_comb__TOP__0
                    vlSelfRef.tb_sync_modules__DOT__u_sync_ff__DOT__sync_d 
                        = ((2U & ((IData)(vlSelfRef.tb_sync_modules__DOT__u_sync_ff__DOT__sync_q) 
                                  << 1U)) | (IData)(vlSelfRef.tb_sync_modules__DOT__sync_data_in));
                }
            }
            if ((0x00000000000007abULL & vlSelfRef.__VnbaTriggered[0U])) {
                {
                    // Inlined CFunc: _nba_comb__TOP__1
                    vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_d 
                        = ((2U & ((IData)(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                  << 1U)) | (IData)(vlSelfRef.tb_sync_modules__DOT__edge_data_in));
                }
            }
        }
        Vtb_sync_modules___024root___trigger_clear__act(vlSelfRef.__VnbaTriggered);
    }
    return (__VnbaExecute);
}

bool Vtb_sync_modules___024root___eval_obs(Vtb_sync_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root___eval_obs\n"); );
    Vtb_sync_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vtb_sync_modules___024root___eval_react(Vtb_sync_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root___eval_react\n"); );
    Vtb_sync_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

void Vtb_sync_modules___024root___eval_postponed(Vtb_sync_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root___eval_postponed\n"); );
    Vtb_sync_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

void Vtb_sync_modules___024root____VbeforeTrig_h542a20e4__0(Vtb_sync_modules___024root* vlSelf, const char* __VeventDescription);
void Vtb_sync_modules___024root____VbeforeTrig_hce8bef44__0(Vtb_sync_modules___024root* vlSelf, const char* __VeventDescription);
void Vtb_sync_modules___024root____VbeforeTrig_hdb7f3314__0(Vtb_sync_modules___024root* vlSelf, const char* __VeventDescription);
void Vtb_sync_modules___024root____VbeforeTrig_h26c1e9c6__0(Vtb_sync_modules___024root* vlSelf, const char* __VeventDescription);
void Vtb_sync_modules___024root____VbeforeTrig_hdb7f31bd__0(Vtb_sync_modules___024root* vlSelf, const char* __VeventDescription);
void Vtb_sync_modules___024root____VbeforeTrig_h26c1ea7b__0(Vtb_sync_modules___024root* vlSelf, const char* __VeventDescription);

VlCoroutine Vtb_sync_modules___024root___eval_initial__TOP__Vtiming__0(Vtb_sync_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root___eval_initial__TOP__Vtiming__0\n"); );
    Vtb_sync_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ tb_sync_modules__DOT__unnamedblk1_1__DOT____Vrepeat0;
    tb_sync_modules__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ tb_sync_modules__DOT__unnamedblk1_2__DOT____Vrepeat1;
    tb_sync_modules__DOT__unnamedblk1_2__DOT____Vrepeat1 = 0;
    IData/*31:0*/ tb_sync_modules__DOT__unnamedblk1_3__DOT____Vrepeat2;
    tb_sync_modules__DOT__unnamedblk1_3__DOT____Vrepeat2 = 0;
    IData/*31:0*/ tb_sync_modules__DOT__unnamedblk1_4__DOT____Vrepeat3;
    tb_sync_modules__DOT__unnamedblk1_4__DOT____Vrepeat3 = 0;
    IData/*31:0*/ tb_sync_modules__DOT__unnamedblk1_5__DOT____Vrepeat4;
    tb_sync_modules__DOT__unnamedblk1_5__DOT____Vrepeat4 = 0;
    IData/*31:0*/ tb_sync_modules__DOT__unnamedblk1_6__DOT____Vrepeat5;
    tb_sync_modules__DOT__unnamedblk1_6__DOT____Vrepeat5 = 0;
    IData/*31:0*/ tb_sync_modules__DOT__unnamedblk1_7__DOT____Vrepeat6;
    tb_sync_modules__DOT__unnamedblk1_7__DOT____Vrepeat6 = 0;
    IData/*31:0*/ tb_sync_modules__DOT__unnamedblk1_8__DOT____Vrepeat7;
    tb_sync_modules__DOT__unnamedblk1_8__DOT____Vrepeat7 = 0;
    IData/*31:0*/ tb_sync_modules__DOT__unnamedblk1_9__DOT____Vrepeat8;
    tb_sync_modules__DOT__unnamedblk1_9__DOT____Vrepeat8 = 0;
    // Body
    vlSymsp->_vm_contextp__->dumpfile("wave.vcd"s);
    vlSymsp->_traceDumpOpen();
    tb_sync_modules__DOT__unnamedblk1_1__DOT____Vrepeat0 = 2U;
    while (VL_LTS_III(32, 0U, tb_sync_modules__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_sync_modules___024root____VbeforeTrig_h542a20e4__0(vlSelf, 
                                                               "@(posedge tb_sync_modules.wclk)");
        co_await vlSelfRef.__VtrigSched_h542a20e4__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_sync_modules.wclk)", 
                                                             "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 
                                                             59);
        vlSelfRef.__Vm_traceActivity[3U] = 1U;
        tb_sync_modules__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (tb_sync_modules__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    tb_sync_modules__DOT__unnamedblk1_2__DOT____Vrepeat1 = 2U;
    while (VL_LTS_III(32, 0U, tb_sync_modules__DOT__unnamedblk1_2__DOT____Vrepeat1)) {
        Vtb_sync_modules___024root____VbeforeTrig_hce8bef44__0(vlSelf, 
                                                               "@(posedge tb_sync_modules.rclk)");
        co_await vlSelfRef.__VtrigSched_hce8bef44__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_sync_modules.rclk)", 
                                                             "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 
                                                             60);
        vlSelfRef.__Vm_traceActivity[3U] = 1U;
        tb_sync_modules__DOT__unnamedblk1_2__DOT____Vrepeat1 
            = (tb_sync_modules__DOT__unnamedblk1_2__DOT____Vrepeat1 
               - (IData)(1U));
    }
    tb_sync_modules__DOT__unnamedblk1_3__DOT____Vrepeat2 = 2U;
    while (VL_LTS_III(32, 0U, tb_sync_modules__DOT__unnamedblk1_3__DOT____Vrepeat2)) {
        Vtb_sync_modules___024root____VbeforeTrig_hdb7f3314__0(vlSelf, 
                                                               "@(posedge tb_sync_modules.sync_clk)");
        co_await vlSelfRef.__VtrigSched_hdb7f3314__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_sync_modules.sync_clk)", 
                                                             "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 
                                                             61);
        vlSelfRef.__Vm_traceActivity[3U] = 1U;
        tb_sync_modules__DOT__unnamedblk1_3__DOT____Vrepeat2 
            = (tb_sync_modules__DOT__unnamedblk1_3__DOT____Vrepeat2 
               - (IData)(1U));
    }
    tb_sync_modules__DOT__unnamedblk1_4__DOT____Vrepeat3 = 2U;
    while (VL_LTS_III(32, 0U, tb_sync_modules__DOT__unnamedblk1_4__DOT____Vrepeat3)) {
        Vtb_sync_modules___024root____VbeforeTrig_h26c1e9c6__0(vlSelf, 
                                                               "@(posedge tb_sync_modules.edge_clk)");
        co_await vlSelfRef.__VtrigSched_h26c1e9c6__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_sync_modules.edge_clk)", 
                                                             "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 
                                                             62);
        vlSelfRef.__Vm_traceActivity[3U] = 1U;
        tb_sync_modules__DOT__unnamedblk1_4__DOT____Vrepeat3 
            = (tb_sync_modules__DOT__unnamedblk1_4__DOT____Vrepeat3 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 
                                         63);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    if (VL_UNLIKELY(((1U & ((((0U != (0xff00U & (IData)(vlSelfRef.tb_sync_modules__DOT__u_async_ff__DOT__sync_q))) 
                              | ((IData)(vlSelfRef.tb_sync_modules__DOT__u_sync_ff__DOT__sync_q) 
                                 >> 1U)) | ((IData)(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                            >> 1U)) 
                            | ((IData)(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__data_stream_q) 
                               ^ ((IData)(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                  >> 1U))))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_sync_modules.sv:66: Assertion failed in %m: Synchronizer or edge-detector reset outputs are not clear\n",3, 'M',vlSymsp->name(),"tb_sync_modules", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 66, "", false);
    }
    vlSelfRef.tb_sync_modules__DOT__warst_n = 1U;
    vlSelfRef.tb_sync_modules__DOT__rarst_n = 1U;
    vlSelfRef.tb_sync_modules__DOT__async_data_in = 0xa5U;
    tb_sync_modules__DOT__unnamedblk1_5__DOT____Vrepeat4 = 5U;
    while (VL_LTS_III(32, 0U, tb_sync_modules__DOT__unnamedblk1_5__DOT____Vrepeat4)) {
        Vtb_sync_modules___024root____VbeforeTrig_hce8bef44__0(vlSelf, 
                                                               "@(posedge tb_sync_modules.rclk)");
        co_await vlSelfRef.__VtrigSched_hce8bef44__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_sync_modules.rclk)", 
                                                             "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 
                                                             71);
        vlSelfRef.__Vm_traceActivity[3U] = 1U;
        tb_sync_modules__DOT__unnamedblk1_5__DOT____Vrepeat4 
            = (tb_sync_modules__DOT__unnamedblk1_5__DOT____Vrepeat4 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 
                                         72);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    if (VL_UNLIKELY(((0xa5U != (0x000000ffU & ((IData)(vlSelfRef.tb_sync_modules__DOT__u_async_ff__DOT__sync_q) 
                                               >> 8U)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_sync_modules.sv:74: Assertion failed in %m: async_ff transfer mismatch: expected A5, got %h\n",4, 'M',vlSymsp->name(),"tb_sync_modules", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000)
                     , '#',8,(0x000000ffU & ((IData)(vlSelfRef.tb_sync_modules__DOT__u_async_ff__DOT__sync_q) 
                                             >> 8U)));
        VL_STOP_MT("/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 74, "", false);
    }
    vlSelfRef.tb_sync_modules__DOT__async_data_in = 0x3cU;
    tb_sync_modules__DOT__unnamedblk1_6__DOT____Vrepeat5 = 5U;
    while (VL_LTS_III(32, 0U, tb_sync_modules__DOT__unnamedblk1_6__DOT____Vrepeat5)) {
        Vtb_sync_modules___024root____VbeforeTrig_hce8bef44__0(vlSelf, 
                                                               "@(posedge tb_sync_modules.rclk)");
        co_await vlSelfRef.__VtrigSched_hce8bef44__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_sync_modules.rclk)", 
                                                             "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 
                                                             77);
        vlSelfRef.__Vm_traceActivity[3U] = 1U;
        tb_sync_modules__DOT__unnamedblk1_6__DOT____Vrepeat5 
            = (tb_sync_modules__DOT__unnamedblk1_6__DOT____Vrepeat5 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 
                                         78);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    if (VL_UNLIKELY(((0x3cU != (0x000000ffU & ((IData)(vlSelfRef.tb_sync_modules__DOT__u_async_ff__DOT__sync_q) 
                                               >> 8U)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_sync_modules.sv:80: Assertion failed in %m: async_ff second transfer mismatch: expected 3C, got %h\n",4, 'M',vlSymsp->name(),"tb_sync_modules", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000)
                     , '#',8,(0x000000ffU & ((IData)(vlSelfRef.tb_sync_modules__DOT__u_async_ff__DOT__sync_q) 
                                             >> 8U)));
        VL_STOP_MT("/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 80, "", false);
    }
    vlSelfRef.tb_sync_modules__DOT__rarst_n = 0U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 
                                         84);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    if (VL_UNLIKELY(((0U != (0x000000ffU & ((IData)(vlSelfRef.tb_sync_modules__DOT__u_async_ff__DOT__sync_q) 
                                            >> 8U)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_sync_modules.sv:86: Assertion failed in %m: async_ff read-domain reset did not clear output\n",3, 'M',vlSymsp->name(),"tb_sync_modules", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 86, "", false);
    }
    vlSelfRef.tb_sync_modules__DOT__sync_arst_n = 1U;
    Vtb_sync_modules___024root____VbeforeTrig_hdb7f31bd__0(vlSelf, 
                                                           "@(negedge tb_sync_modules.sync_clk)");
    co_await vlSelfRef.__VtrigSched_hdb7f31bd__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_sync_modules.sync_clk)", 
                                                         "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 
                                                         89);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    vlSelfRef.tb_sync_modules__DOT__sync_data_in = 1U;
    Vtb_sync_modules___024root____VbeforeTrig_hdb7f3314__0(vlSelf, 
                                                           "@(posedge tb_sync_modules.sync_clk)");
    co_await vlSelfRef.__VtrigSched_hdb7f3314__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_sync_modules.sync_clk)", 
                                                         "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 
                                                         91);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 
                                         92);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    if (VL_UNLIKELY(((2U & (IData)(vlSelfRef.tb_sync_modules__DOT__u_sync_ff__DOT__sync_q))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_sync_modules.sv:94: Assertion failed in %m: sync_ff output changed before both stages propagated\n",3, 'M',vlSymsp->name(),"tb_sync_modules", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 94, "", false);
    }
    Vtb_sync_modules___024root____VbeforeTrig_hdb7f3314__0(vlSelf, 
                                                           "@(posedge tb_sync_modules.sync_clk)");
    co_await vlSelfRef.__VtrigSched_hdb7f3314__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_sync_modules.sync_clk)", 
                                                         "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 
                                                         95);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 
                                         96);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    if (VL_UNLIKELY(((1U & (~ ((IData)(vlSelfRef.tb_sync_modules__DOT__u_sync_ff__DOT__sync_q) 
                               >> 1U)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_sync_modules.sv:98: Assertion failed in %m: sync_ff rising value failed to propagate through two stages\n",3, 'M',vlSymsp->name(),"tb_sync_modules", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 98, "", false);
    }
    Vtb_sync_modules___024root____VbeforeTrig_hdb7f31bd__0(vlSelf, 
                                                           "@(negedge tb_sync_modules.sync_clk)");
    co_await vlSelfRef.__VtrigSched_hdb7f31bd__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_sync_modules.sync_clk)", 
                                                         "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 
                                                         100);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    vlSelfRef.tb_sync_modules__DOT__sync_data_in = 0U;
    tb_sync_modules__DOT__unnamedblk1_7__DOT____Vrepeat6 = 2U;
    while (VL_LTS_III(32, 0U, tb_sync_modules__DOT__unnamedblk1_7__DOT____Vrepeat6)) {
        Vtb_sync_modules___024root____VbeforeTrig_hdb7f3314__0(vlSelf, 
                                                               "@(posedge tb_sync_modules.sync_clk)");
        co_await vlSelfRef.__VtrigSched_hdb7f3314__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_sync_modules.sync_clk)", 
                                                             "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 
                                                             102);
        vlSelfRef.__Vm_traceActivity[3U] = 1U;
        tb_sync_modules__DOT__unnamedblk1_7__DOT____Vrepeat6 
            = (tb_sync_modules__DOT__unnamedblk1_7__DOT____Vrepeat6 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 
                                         103);
    if (VL_UNLIKELY(((2U & (IData)(vlSelfRef.tb_sync_modules__DOT__u_sync_ff__DOT__sync_q))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_sync_modules.sv:105: Assertion failed in %m: sync_ff falling value failed to propagate through two stages\n",3, 'M',vlSymsp->name(),"tb_sync_modules", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 105, "", false);
    }
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    vlSelfRef.tb_sync_modules__DOT__edge_arst_n = 1U;
    Vtb_sync_modules___024root____VbeforeTrig_h26c1ea7b__0(vlSelf, 
                                                           "@(negedge tb_sync_modules.edge_clk)");
    co_await vlSelfRef.__VtrigSched_h26c1ea7b__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_sync_modules.edge_clk)", 
                                                         "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 
                                                         108);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    vlSelfRef.tb_sync_modules__DOT__edge_data_in = 1U;
    tb_sync_modules__DOT__unnamedblk1_8__DOT____Vrepeat7 = 2U;
    while (VL_LTS_III(32, 0U, tb_sync_modules__DOT__unnamedblk1_8__DOT____Vrepeat7)) {
        Vtb_sync_modules___024root____VbeforeTrig_h26c1e9c6__0(vlSelf, 
                                                               "@(posedge tb_sync_modules.edge_clk)");
        co_await vlSelfRef.__VtrigSched_h26c1e9c6__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_sync_modules.edge_clk)", 
                                                             "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 
                                                             110);
        vlSelfRef.__Vm_traceActivity[3U] = 1U;
        tb_sync_modules__DOT__unnamedblk1_8__DOT____Vrepeat7 
            = (tb_sync_modules__DOT__unnamedblk1_8__DOT____Vrepeat7 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 
                                         111);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    if (VL_UNLIKELY(((1U & ((((~ ((IData)(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                  >> 1U)) | (~ ((~ (IData)(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__data_stream_q)) 
                                                & ((IData)(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                                   >> 1U)))) 
                             | (~ ((IData)(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__data_stream_q) 
                                   ^ ((IData)(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                      >> 1U)))) | (
                                                   (~ 
                                                    ((IData)(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                                     >> 1U)) 
                                                   & (IData)(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__data_stream_q))))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_sync_modules.sv:113: Assertion failed in %m: edge_detector rising transition was not reported correctly\n",3, 'M',vlSymsp->name(),"tb_sync_modules", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 113, "", false);
    }
    Vtb_sync_modules___024root____VbeforeTrig_h26c1e9c6__0(vlSelf, 
                                                           "@(posedge tb_sync_modules.edge_clk)");
    co_await vlSelfRef.__VtrigSched_h26c1e9c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_sync_modules.edge_clk)", 
                                                         "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 
                                                         114);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 
                                         115);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    if (VL_UNLIKELY(((1U & (((~ (IData)(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__data_stream_q)) 
                             & ((IData)(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                >> 1U)) | ((IData)(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__data_stream_q) 
                                           ^ ((IData)(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                              >> 1U))))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_sync_modules.sv:117: Assertion failed in %m: edge_detector rising indication was not a single-cycle event\n",3, 'M',vlSymsp->name(),"tb_sync_modules", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 117, "", false);
    }
    Vtb_sync_modules___024root____VbeforeTrig_h26c1ea7b__0(vlSelf, 
                                                           "@(negedge tb_sync_modules.edge_clk)");
    co_await vlSelfRef.__VtrigSched_h26c1ea7b__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_sync_modules.edge_clk)", 
                                                         "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 
                                                         119);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    vlSelfRef.tb_sync_modules__DOT__edge_data_in = 0U;
    tb_sync_modules__DOT__unnamedblk1_9__DOT____Vrepeat8 = 2U;
    while (VL_LTS_III(32, 0U, tb_sync_modules__DOT__unnamedblk1_9__DOT____Vrepeat8)) {
        Vtb_sync_modules___024root____VbeforeTrig_h26c1e9c6__0(vlSelf, 
                                                               "@(posedge tb_sync_modules.edge_clk)");
        co_await vlSelfRef.__VtrigSched_h26c1e9c6__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_sync_modules.edge_clk)", 
                                                             "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 
                                                             121);
        vlSelfRef.__Vm_traceActivity[3U] = 1U;
        tb_sync_modules__DOT__unnamedblk1_9__DOT____Vrepeat8 
            = (tb_sync_modules__DOT__unnamedblk1_9__DOT____Vrepeat8 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 
                                         122);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    if (VL_UNLIKELY(((1U & (((((IData)(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                               >> 1U) | (~ ((~ ((IData)(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                                >> 1U)) 
                                            & (IData)(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__data_stream_q)))) 
                             | (~ ((IData)(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__data_stream_q) 
                                   ^ ((IData)(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                      >> 1U)))) | (
                                                   (~ (IData)(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__data_stream_q)) 
                                                   & ((IData)(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                                      >> 1U))))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_sync_modules.sv:124: Assertion failed in %m: edge_detector falling transition was not reported correctly\n",3, 'M',vlSymsp->name(),"tb_sync_modules", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 124, "", false);
    }
    Vtb_sync_modules___024root____VbeforeTrig_h26c1e9c6__0(vlSelf, 
                                                           "@(posedge tb_sync_modules.edge_clk)");
    co_await vlSelfRef.__VtrigSched_h26c1e9c6__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_sync_modules.edge_clk)", 
                                                         "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 
                                                         125);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 
                                         126);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    if (VL_UNLIKELY(((1U & (((~ ((IData)(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                 >> 1U)) & (IData)(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__data_stream_q)) 
                            | ((IData)(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__data_stream_q) 
                               ^ ((IData)(vlSelfRef.tb_sync_modules__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                  >> 1U))))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_sync_modules.sv:128: Assertion failed in %m: edge_detector falling indication was not a single-cycle event\n",3, 'M',vlSymsp->name(),"tb_sync_modules", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 128, "", false);
    }
    VL_WRITEF_NX("PASS: tb_sync_modules (async_ff, sync_ff latency, edge_detector events)\n",0);
    VL_FINISH_MT("/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 131, "");
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    co_return;
}

VlCoroutine Vtb_sync_modules___024root___eval_initial__TOP__Vtiming__1(Vtb_sync_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root___eval_initial__TOP__Vtiming__1\n"); );
    Vtb_sync_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    co_await vlSelfRef.__VdlySched.delay(0x00000000001e8480ULL, 
                                         nullptr, "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 
                                         135);
    VL_WRITEF_NX("[%0t] %%Fatal: tb_sync_modules.sv:136: Assertion failed in %m: synchronizer testbench timed out\n",3, 'M',vlSymsp->name(),"tb_sync_modules", 'T',-9
                 , '#',64,VL_TIME_UNITED_Q(1000));
    VL_STOP_MT("/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 136, "", false);
    co_return;
}

VlCoroutine Vtb_sync_modules___024root___eval_initial__TOP__Vtiming__2(Vtb_sync_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root___eval_initial__TOP__Vtiming__2\n"); );
    Vtb_sync_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (VL_LIKELY(!vlSymsp->_vm_contextp__->gotFinish())) {
        co_await vlSelfRef.__VdlySched.delay(0x0000000000001770ULL, 
                                             nullptr, 
                                             "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 
                                             27);
        vlSelfRef.tb_sync_modules__DOT__edge_clk = 
            (1U & (~ (IData)(vlSelfRef.tb_sync_modules__DOT__edge_clk)));
    }
    co_return;
}

VlCoroutine Vtb_sync_modules___024root___eval_initial__TOP__Vtiming__3(Vtb_sync_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root___eval_initial__TOP__Vtiming__3\n"); );
    Vtb_sync_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (VL_LIKELY(!vlSymsp->_vm_contextp__->gotFinish())) {
        co_await vlSelfRef.__VdlySched.delay(0x0000000000000fa0ULL, 
                                             nullptr, 
                                             "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 
                                             26);
        vlSelfRef.tb_sync_modules__DOT__sync_clk = 
            (1U & (~ (IData)(vlSelfRef.tb_sync_modules__DOT__sync_clk)));
    }
    co_return;
}

VlCoroutine Vtb_sync_modules___024root___eval_initial__TOP__Vtiming__4(Vtb_sync_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root___eval_initial__TOP__Vtiming__4\n"); );
    Vtb_sync_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (VL_LIKELY(!vlSymsp->_vm_contextp__->gotFinish())) {
        co_await vlSelfRef.__VdlySched.delay(0x0000000000001b58ULL, 
                                             nullptr, 
                                             "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 
                                             25);
        vlSelfRef.tb_sync_modules__DOT__rclk = (1U 
                                                & (~ (IData)(vlSelfRef.tb_sync_modules__DOT__rclk)));
    }
    co_return;
}

VlCoroutine Vtb_sync_modules___024root___eval_initial__TOP__Vtiming__5(Vtb_sync_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root___eval_initial__TOP__Vtiming__5\n"); );
    Vtb_sync_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (VL_LIKELY(!vlSymsp->_vm_contextp__->gotFinish())) {
        co_await vlSelfRef.__VdlySched.delay(0x0000000000001388ULL, 
                                             nullptr, 
                                             "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_sync_modules.sv", 
                                             24);
        vlSelfRef.tb_sync_modules__DOT__wclk = (1U 
                                                & (~ (IData)(vlSelfRef.tb_sync_modules__DOT__wclk)));
    }
    co_return;
}

bool Vtb_sync_modules___024root___trigger_anySet__ico(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root___trigger_anySet__ico\n"); );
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

bool Vtb_sync_modules___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root___trigger_anySet__act\n"); );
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

void Vtb_sync_modules___024root___timing_ready(Vtb_sync_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root___timing_ready\n"); );
    Vtb_sync_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((0x0000000000000020ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VtrigSched_h542a20e4__0.ready("@(posedge tb_sync_modules.wclk)");
    }
    if ((0x0000000000000080ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VtrigSched_hce8bef44__0.ready("@(posedge tb_sync_modules.rclk)");
    }
    if ((8ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VtrigSched_hdb7f3314__0.ready("@(posedge tb_sync_modules.sync_clk)");
    }
    if ((2ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VtrigSched_h26c1e9c6__0.ready("@(posedge tb_sync_modules.edge_clk)");
    }
    if ((0x0000000000000200ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VtrigSched_hdb7f31bd__0.ready("@(negedge tb_sync_modules.sync_clk)");
    }
    if ((0x0000000000000400ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VtrigSched_h26c1ea7b__0.ready("@(negedge tb_sync_modules.edge_clk)");
    }
}

void Vtb_sync_modules___024root___timing_resume(Vtb_sync_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root___timing_resume\n"); );
    Vtb_sync_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VtrigSched_h542a20e4__0.moveToResumeQueue(
                                                          "@(posedge tb_sync_modules.wclk)");
    vlSelfRef.__VtrigSched_hce8bef44__0.moveToResumeQueue(
                                                          "@(posedge tb_sync_modules.rclk)");
    vlSelfRef.__VtrigSched_hdb7f3314__0.moveToResumeQueue(
                                                          "@(posedge tb_sync_modules.sync_clk)");
    vlSelfRef.__VtrigSched_h26c1e9c6__0.moveToResumeQueue(
                                                          "@(posedge tb_sync_modules.edge_clk)");
    vlSelfRef.__VtrigSched_hdb7f31bd__0.moveToResumeQueue(
                                                          "@(negedge tb_sync_modules.sync_clk)");
    vlSelfRef.__VtrigSched_h26c1ea7b__0.moveToResumeQueue(
                                                          "@(negedge tb_sync_modules.edge_clk)");
    vlSelfRef.__VtrigSched_h542a20e4__0.resume("@(posedge tb_sync_modules.wclk)");
    vlSelfRef.__VtrigSched_hce8bef44__0.resume("@(posedge tb_sync_modules.rclk)");
    vlSelfRef.__VtrigSched_hdb7f3314__0.resume("@(posedge tb_sync_modules.sync_clk)");
    vlSelfRef.__VtrigSched_h26c1e9c6__0.resume("@(posedge tb_sync_modules.edge_clk)");
    vlSelfRef.__VtrigSched_hdb7f31bd__0.resume("@(negedge tb_sync_modules.sync_clk)");
    vlSelfRef.__VtrigSched_h26c1ea7b__0.resume("@(negedge tb_sync_modules.edge_clk)");
    if ((0x0000000000000100ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VdlySched.resume();
    }
}

void Vtb_sync_modules___024root___trigger_orInto__act_vec_vec(VlUnpacked<QData/*63:0*/, 1> &out, const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root___trigger_orInto__act_vec_vec\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = (out[n] | in[n]);
        n = ((IData)(1U) + n);
    } while ((0U >= n));
}

void Vtb_sync_modules___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 1> &out) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root___trigger_clear__act\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = 0ULL;
        n = ((IData)(1U) + n);
    } while ((1U > n));
}

void Vtb_sync_modules___024root____VbeforeTrig_h542a20e4__0(Vtb_sync_modules___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root____VbeforeTrig_h542a20e4__0\n"); );
    Vtb_sync_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 1> __VTmp;
    // Body
    __VTmp[0U] = (QData)((IData)((((IData)(vlSelfRef.tb_sync_modules__DOT__wclk) 
                                   & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__wclk__0))) 
                                  << 5U)));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__wclk__0 
        = vlSelfRef.tb_sync_modules__DOT__wclk;
    if ((0x0000000000000020ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_h542a20e4__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
}

void Vtb_sync_modules___024root____VbeforeTrig_hce8bef44__0(Vtb_sync_modules___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root____VbeforeTrig_hce8bef44__0\n"); );
    Vtb_sync_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 1> __VTmp;
    // Body
    __VTmp[0U] = (QData)((IData)((((IData)(vlSelfRef.tb_sync_modules__DOT__rclk) 
                                   & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__rclk__0))) 
                                  << 7U)));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__rclk__0 
        = vlSelfRef.tb_sync_modules__DOT__rclk;
    if ((0x0000000000000080ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_hce8bef44__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_hce8bef44__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_hce8bef44__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
}

void Vtb_sync_modules___024root____VbeforeTrig_hdb7f3314__0(Vtb_sync_modules___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root____VbeforeTrig_hdb7f3314__0\n"); );
    Vtb_sync_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 1> __VTmp;
    // Body
    __VTmp[0U] = (QData)((IData)(((((~ (IData)(vlSelfRef.tb_sync_modules__DOT__sync_clk)) 
                                    & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__sync_clk__0)) 
                                   << 9U) | (((IData)(vlSelfRef.tb_sync_modules__DOT__sync_clk) 
                                              & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__sync_clk__0))) 
                                             << 3U))));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__sync_clk__0 
        = vlSelfRef.tb_sync_modules__DOT__sync_clk;
    if ((8ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_hdb7f3314__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_hdb7f3314__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_hdb7f3314__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_hdb7f3314__0.ready(__VeventDescription);
    }
    if ((0x0000000000000200ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_hdb7f31bd__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_hdb7f31bd__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
}

void Vtb_sync_modules___024root____VbeforeTrig_h26c1e9c6__0(Vtb_sync_modules___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root____VbeforeTrig_h26c1e9c6__0\n"); );
    Vtb_sync_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 1> __VTmp;
    // Body
    __VTmp[0U] = (QData)((IData)(((((~ (IData)(vlSelfRef.tb_sync_modules__DOT__edge_clk)) 
                                    & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__edge_clk__0)) 
                                   << 0x0000000aU) 
                                  | (((IData)(vlSelfRef.tb_sync_modules__DOT__edge_clk) 
                                      & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__edge_clk__0))) 
                                     << 1U))));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__edge_clk__0 
        = vlSelfRef.tb_sync_modules__DOT__edge_clk;
    if ((2ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_h26c1e9c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h26c1e9c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h26c1e9c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h26c1e9c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h26c1e9c6__0.ready(__VeventDescription);
    }
    if ((0x0000000000000400ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_h26c1ea7b__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h26c1ea7b__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
}

void Vtb_sync_modules___024root____VbeforeTrig_hdb7f31bd__0(Vtb_sync_modules___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root____VbeforeTrig_hdb7f31bd__0\n"); );
    Vtb_sync_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 1> __VTmp;
    // Body
    __VTmp[0U] = (QData)((IData)(((((~ (IData)(vlSelfRef.tb_sync_modules__DOT__sync_clk)) 
                                    & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__sync_clk__0)) 
                                   << 9U) | (((IData)(vlSelfRef.tb_sync_modules__DOT__sync_clk) 
                                              & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__sync_clk__0))) 
                                             << 3U))));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__sync_clk__0 
        = vlSelfRef.tb_sync_modules__DOT__sync_clk;
    if ((8ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_hdb7f3314__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_hdb7f3314__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_hdb7f3314__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_hdb7f3314__0.ready(__VeventDescription);
    }
    if ((0x0000000000000200ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_hdb7f31bd__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_hdb7f31bd__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
}

void Vtb_sync_modules___024root____VbeforeTrig_h26c1ea7b__0(Vtb_sync_modules___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root____VbeforeTrig_h26c1ea7b__0\n"); );
    Vtb_sync_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 1> __VTmp;
    // Body
    __VTmp[0U] = (QData)((IData)(((((~ (IData)(vlSelfRef.tb_sync_modules__DOT__edge_clk)) 
                                    & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__edge_clk__0)) 
                                   << 0x0000000aU) 
                                  | (((IData)(vlSelfRef.tb_sync_modules__DOT__edge_clk) 
                                      & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__edge_clk__0))) 
                                     << 1U))));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_sync_modules__DOT__edge_clk__0 
        = vlSelfRef.tb_sync_modules__DOT__edge_clk;
    if ((2ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_h26c1e9c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h26c1e9c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h26c1e9c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h26c1e9c6__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h26c1e9c6__0.ready(__VeventDescription);
    }
    if ((0x0000000000000400ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_h26c1ea7b__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h26c1ea7b__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
}

#ifdef VL_DEBUG
void Vtb_sync_modules___024root___eval_debug_assertions(Vtb_sync_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_sync_modules___024root___eval_debug_assertions\n"); );
    Vtb_sync_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
