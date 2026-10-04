// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_cdc_extra.h for the primary calling header

#include "Vtb_cdc_extra__pch.h"

VlCoroutine Vtb_cdc_extra___024root___eval_initial__TOP__Vtiming__0(Vtb_cdc_extra___024root* vlSelf);
VlCoroutine Vtb_cdc_extra___024root___eval_initial__TOP__Vtiming__1(Vtb_cdc_extra___024root* vlSelf);
VlCoroutine Vtb_cdc_extra___024root___eval_initial__TOP__Vtiming__2(Vtb_cdc_extra___024root* vlSelf);

void Vtb_cdc_extra___024root___eval_initial(Vtb_cdc_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root___eval_initial\n"); );
    Vtb_cdc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_cdc_extra___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    Vtb_cdc_extra___024root___eval_initial__TOP__Vtiming__1(vlSelf);
    Vtb_cdc_extra___024root___eval_initial__TOP__Vtiming__2(vlSelf);
}

void Vtb_cdc_extra___024root___eval_sample(Vtb_cdc_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root___eval_sample\n"); );
    Vtb_cdc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cdc_extra___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

bool Vtb_cdc_extra___024root___eval_ico(Vtb_cdc_extra___024root* vlSelf, CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root___eval_ico\n"); );
    Vtb_cdc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VicoTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VicoTriggered[0U]) 
                                     | (IData)((IData)(firstIteration)));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_cdc_extra___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
    }
#endif
    return (0U);
}

void Vtb_cdc_extra___024root___timing_ready(Vtb_cdc_extra___024root* vlSelf);
void Vtb_cdc_extra___024root___trigger_orInto__act_vec_vec(VlUnpacked<QData/*63:0*/, 1> &out, const VlUnpacked<QData/*63:0*/, 1> &in);
#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cdc_extra___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG
bool Vtb_cdc_extra___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in);
void Vtb_cdc_extra___024root___timing_resume(Vtb_cdc_extra___024root* vlSelf);

bool Vtb_cdc_extra___024root___eval_act(Vtb_cdc_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root___eval_act\n"); );
    Vtb_cdc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VactExecute;
    // Body
    {
        // Inlined CFunc: _eval_triggers_vec__act
        vlSelfRef.__VactTriggered[0U] = (QData)((IData)(
                                                        ((vlSelfRef.__VdlySched.awaitingCurrentTime() 
                                                          << 4U) 
                                                         | (((((~ (IData)(vlSelfRef.tb_cdc_extra__DOT__rarst_n)) 
                                                               & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_extra__DOT__rarst_n__0)) 
                                                              << 3U) 
                                                             | (((IData)(vlSelfRef.tb_cdc_extra__DOT__wclk) 
                                                                 & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_extra__DOT__wclk__0))) 
                                                                << 2U)) 
                                                            | ((((~ (IData)(vlSelfRef.tb_cdc_extra__DOT__warst_n)) 
                                                                 & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_extra__DOT__warst_n__0)) 
                                                                << 1U) 
                                                               | ((IData)(vlSelfRef.tb_cdc_extra__DOT__rclk) 
                                                                  & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_extra__DOT__rclk__0))))))));
        vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_extra__DOT__rclk__0 
            = vlSelfRef.tb_cdc_extra__DOT__rclk;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_extra__DOT__warst_n__0 
            = vlSelfRef.tb_cdc_extra__DOT__warst_n;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_extra__DOT__wclk__0 
            = vlSelfRef.tb_cdc_extra__DOT__wclk;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_extra__DOT__rarst_n__0 
            = vlSelfRef.tb_cdc_extra__DOT__rarst_n;
    }
    Vtb_cdc_extra___024root___timing_ready(vlSelf);
    Vtb_cdc_extra___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VactTriggered, vlSelfRef.__VactTriggeredAcc);
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_cdc_extra___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
    }
#endif
    Vtb_cdc_extra___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VnbaTriggered, vlSelfRef.__VactTriggered);
    __VactExecute = Vtb_cdc_extra___024root___trigger_anySet__act(vlSelfRef.__VactTriggered);
    if (__VactExecute) {
        vlSelfRef.__VactTriggeredAcc.fill(0ULL);
        Vtb_cdc_extra___024root___timing_resume(vlSelf);
        {
            // Inlined CFunc: _eval_body__act
            if ((0x0000000000000015ULL & vlSelfRef.__VactTriggered[0U])) {
                {
                    // Inlined CFunc: _act_comb__TOP__0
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
                }
            }
        }
    }
    return (__VactExecute);
}

bool Vtb_cdc_extra___024root___eval_inact(Vtb_cdc_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root___eval_inact\n"); );
    Vtb_cdc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VinactExecute;
    // Body
    __VinactExecute = vlSelfRef.__VdlySched.awaitingZeroDelay();
    if (__VinactExecute) {
        VL_FATAL_MT("tb_cdc_extra.sv", 3, "", "ZERODLY: Design Verilated with '--no-sched-zero-delay', but #0 delay executed at runtime");
    }
    return (__VinactExecute);
}

void Vtb_cdc_extra___024root___eval_body__nba(Vtb_cdc_extra___024root* vlSelf);
void Vtb_cdc_extra___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 1> &out);

bool Vtb_cdc_extra___024root___eval_nba(Vtb_cdc_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root___eval_nba\n"); );
    Vtb_cdc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = Vtb_cdc_extra___024root___trigger_anySet__act(vlSelfRef.__VnbaTriggered);
    if (__VnbaExecute) {
        Vtb_cdc_extra___024root___eval_body__nba(vlSelf);
        Vtb_cdc_extra___024root___trigger_clear__act(vlSelfRef.__VnbaTriggered);
    }
    return (__VnbaExecute);
}

bool Vtb_cdc_extra___024root___eval_obs(Vtb_cdc_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root___eval_obs\n"); );
    Vtb_cdc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vtb_cdc_extra___024root___eval_react(Vtb_cdc_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root___eval_react\n"); );
    Vtb_cdc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

void Vtb_cdc_extra___024root___eval_postponed(Vtb_cdc_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root___eval_postponed\n"); );
    Vtb_cdc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

void Vtb_cdc_extra___024root____VbeforeTrig_h4eb50268__0(Vtb_cdc_extra___024root* vlSelf, const char* __VeventDescription);
void Vtb_cdc_extra___024root____VbeforeTrig_h01af9d7f__0(Vtb_cdc_extra___024root* vlSelf, const char* __VeventDescription);

VlCoroutine Vtb_cdc_extra___024root___eval_initial__TOP__Vtiming__0(Vtb_cdc_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root___eval_initial__TOP__Vtiming__0\n"); );
    Vtb_cdc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ tb_cdc_extra__DOT__unnamedblk1_1__DOT____Vrepeat0;
    tb_cdc_extra__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    // Body
    vlSymsp->_vm_contextp__->dumpfile("wave.vcd"s);
    vlSymsp->_traceDumpOpen();
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_cdc_extra.sv", 
                                         68);
    if (VL_UNLIKELY(((IData)((((0U != (0xff00U & (IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_data_q))) 
                               | (0U != (0xff00U & (IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_data_q)))) 
                              | (0U != (IData)(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__read_data_q))))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cdc_extra.sv:70: Assertion failed in %m: CDC module reset outputs were not clear\n",3, 'M',vlSymsp->name(),"tb_cdc_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_cdc_extra.sv", 70, "", false);
    }
    vlSelfRef.tb_cdc_extra__DOT__warst_n = 1U;
    vlSelfRef.tb_cdc_extra__DOT__rarst_n = 1U;
    vlSelfRef.tb_cdc_extra__DOT__stream_in = 0xa6U;
    vlSelfRef.tb_cdc_extra__DOT__enable_in = 1U;
    vlSelfRef.tb_cdc_extra__DOT__bus_in = 0x3cU;
    vlSelfRef.tb_cdc_extra__DOT__write_pulse = 1U;
    Vtb_cdc_extra___024root____VbeforeTrig_h4eb50268__0(vlSelf, 
                                                        "@(posedge tb_cdc_extra.wclk)");
    co_await vlSelfRef.__VtrigSched_h4eb50268__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_cdc_extra.wclk)", 
                                                         "tb_cdc_extra.sv", 
                                                         78);
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_cdc_extra.sv", 
                                         79);
    vlSelfRef.tb_cdc_extra__DOT__write_pulse = 0U;
    tb_cdc_extra__DOT__unnamedblk1_1__DOT____Vrepeat0 = 8U;
    while (VL_LTS_III(32, 0U, tb_cdc_extra__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_cdc_extra___024root____VbeforeTrig_h01af9d7f__0(vlSelf, 
                                                            "@(posedge tb_cdc_extra.rclk)");
        co_await vlSelfRef.__VtrigSched_h01af9d7f__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_cdc_extra.rclk)", 
                                                             "tb_cdc_extra.sv", 
                                                             82);
        tb_cdc_extra__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (tb_cdc_extra__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_cdc_extra.sv", 
                                         83);
    if (VL_UNLIKELY(((0xa6U != (0x000000ffU & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_data_q) 
                                               >> 8U)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cdc_extra.sv:85: Assertion failed in %m: async_ff_en data transfer mismatch: got %h\n",4, 'M',vlSymsp->name(),"tb_cdc_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000)
                     , '#',8,(0x000000ffU & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_data_q) 
                                             >> 8U)));
        VL_STOP_MT("tb_cdc_extra.sv", 85, "", false);
    }
    if (VL_UNLIKELY(((0xa6U != (0x000000ffU & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_data_q) 
                                               >> 8U)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cdc_extra.sv:87: Assertion failed in %m: async_ff_en_ack data transfer mismatch: got %h\n",4, 'M',vlSymsp->name(),"tb_cdc_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000)
                     , '#',8,(0x000000ffU & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_data_q) 
                                             >> 8U)));
        VL_STOP_MT("tb_cdc_extra.sv", 87, "", false);
    }
    if (VL_UNLIKELY(((1U & ((~ ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_en_q) 
                                >> 1U)) | (~ ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_en_q) 
                                              >> 8U))))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cdc_extra.sv:89: Assertion failed in %m: Enabled CDC transfer did not propagate its enable: en=%b ack_en=%b\n",5, 'M',vlSymsp->name(),"tb_cdc_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000)
                     , '#',1,(1U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_en_q) 
                                    >> 1U)), '#',1,
                     (1U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_en_q) 
                            >> 8U)));
        VL_STOP_MT("tb_cdc_extra.sv", 89, "", false);
    }
    if (VL_UNLIKELY(((1U & (~ ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__feed_back_q) 
                               >> 1U)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cdc_extra.sv:92: Assertion failed in %m: async_ff_en_ack did not assert its acknowledgement\n",3, 'M',vlSymsp->name(),"tb_cdc_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_cdc_extra.sv", 92, "", false);
    }
    if (VL_UNLIKELY(((0x3cU != (IData)(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__read_data_q))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cdc_extra.sv:94: Assertion failed in %m: bus_sync data transfer mismatch: got %h\n",4, 'M',vlSymsp->name(),"tb_cdc_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000)
                     , '#',8,(IData)(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__read_data_q));
        VL_STOP_MT("tb_cdc_extra.sv", 94, "", false);
    }
    if (VL_UNLIKELY(((1U & ((~ (IData)(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__wack_o)) 
                            | (~ (IData)(vlSelfRef.tb_cdc_extra__DOT__saw_read_pulse))))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cdc_extra.sv:96: Assertion failed in %m: bus_sync did not complete its request/acknowledge handshake\n",3, 'M',vlSymsp->name(),"tb_cdc_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_cdc_extra.sv", 96, "", false);
    }
    vlSelfRef.tb_cdc_extra__DOT__write_pulse = 0U;
    vlSelfRef.tb_cdc_extra__DOT__enable_in = 0U;
    VL_WRITEF_NX("PASS: tb_cdc_extra (async_ff_en, async_ff_en_ack, bus_sync)\n",0);
    VL_FINISH_MT("tb_cdc_extra.sv", 101, "");
    co_return;
}

VlCoroutine Vtb_cdc_extra___024root___eval_initial__TOP__Vtiming__1(Vtb_cdc_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root___eval_initial__TOP__Vtiming__1\n"); );
    Vtb_cdc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (VL_LIKELY(!vlSymsp->_vm_contextp__->gotFinish())) {
        co_await vlSelfRef.__VdlySched.delay(0x0000000000001b58ULL, 
                                             nullptr, 
                                             "tb_cdc_extra.sv", 
                                             23);
        vlSelfRef.tb_cdc_extra__DOT__rclk = (1U & (~ (IData)(vlSelfRef.tb_cdc_extra__DOT__rclk)));
    }
    co_return;
}

VlCoroutine Vtb_cdc_extra___024root___eval_initial__TOP__Vtiming__2(Vtb_cdc_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root___eval_initial__TOP__Vtiming__2\n"); );
    Vtb_cdc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (VL_LIKELY(!vlSymsp->_vm_contextp__->gotFinish())) {
        co_await vlSelfRef.__VdlySched.delay(0x0000000000001388ULL, 
                                             nullptr, 
                                             "tb_cdc_extra.sv", 
                                             22);
        vlSelfRef.tb_cdc_extra__DOT__wclk = (1U & (~ (IData)(vlSelfRef.tb_cdc_extra__DOT__wclk)));
    }
    co_return;
}

bool Vtb_cdc_extra___024root___trigger_anySet__ico(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root___trigger_anySet__ico\n"); );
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

bool Vtb_cdc_extra___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root___trigger_anySet__act\n"); );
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

void Vtb_cdc_extra___024root___eval_body__nba(Vtb_cdc_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root___eval_body__nba\n"); );
    Vtb_cdc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((6ULL & vlSelfRef.__VnbaTriggered[0U])) {
        {
            // Inlined CFunc: _nba_sequent__TOP__0
            vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__u_edge_detector__DOT__data_stream_q 
                = ((IData)(vlSelfRef.tb_cdc_extra__DOT__warst_n) 
                   && (1U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                             >> 1U)));
            vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__u_edge_detector__DOT__data_stream_q 
                = ((IData)(vlSelfRef.tb_cdc_extra__DOT__warst_n) 
                   && (1U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                             >> 1U)));
            if (vlSelfRef.tb_cdc_extra__DOT__warst_n) {
                if (((IData)(vlSelfRef.tb_cdc_extra__DOT__write_pulse) 
                     & (IData)(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__wack_o))) {
                    vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__request_toggle_q 
                        = (1U & (~ (IData)(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__request_toggle_q)));
                }
                vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__feed_back_q 
                    = ((2U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__feed_back_q) 
                              << 1U)) | (1U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                                               >> 1U)));
                vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__u_acknowledge_sync__DOT__sync_q 
                    = vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__u_acknowledge_sync__DOT__sync_d;
                vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q 
                    = vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_d;
                vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q 
                    = vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_d;
            } else {
                vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__request_toggle_q = 0U;
                vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__feed_back_q = 0U;
                vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__u_acknowledge_sync__DOT__sync_q = 0U;
                vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q = 0U;
                vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q = 0U;
            }
        }
        vlSelfRef.__Vm_traceActivity[1U] = 1U;
    }
    if ((9ULL & vlSelfRef.__VnbaTriggered[0U])) {
        {
            // Inlined CFunc: _nba_sequent__TOP__1
            vlSelfRef.__Vdly__tb_cdc_extra__DOT__u_bus_sync__DOT__request_seen_q 
                = vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__request_seen_q;
            if (vlSelfRef.tb_cdc_extra__DOT__rarst_n) {
                if (((1U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__u_request_sync__DOT__sync_q) 
                            >> 1U)) != (IData)(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__request_seen_q))) {
                    vlSelfRef.__Vdly__tb_cdc_extra__DOT__u_bus_sync__DOT__request_seen_q 
                        = (1U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__u_request_sync__DOT__sync_q) 
                                 >> 1U));
                    vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__acknowledge_toggle_q 
                        = (1U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__u_request_sync__DOT__sync_q) 
                                 >> 1U));
                    vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__read_data_q 
                        = vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__write_data_q;
                }
            } else {
                vlSelfRef.__Vdly__tb_cdc_extra__DOT__u_bus_sync__DOT__request_seen_q = 0U;
                vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__acknowledge_toggle_q = 0U;
                vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__read_data_q = 0U;
            }
        }
    }
    if ((1ULL & vlSelfRef.__VnbaTriggered[0U])) {
        {
            // Inlined CFunc: _nba_sequent__TOP__3
            if (vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__pulse_q) {
                vlSelfRef.tb_cdc_extra__DOT__saw_read_pulse = 1U;
            }
        }
    }
    if ((0x0000000000000017ULL & vlSelfRef.__VnbaTriggered[0U])) {
        {
            // Inlined CFunc: _nba_comb__TOP__0
            vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_d 
                = ((2U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                          << 1U)) | (IData)(vlSelfRef.tb_cdc_extra__DOT__enable_in));
            vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_d 
                = ((2U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                          << 1U)) | (IData)(vlSelfRef.tb_cdc_extra__DOT__enable_in));
        }
    }
    if ((6ULL & vlSelfRef.__VnbaTriggered[0U])) {
        {
            // Inlined CFunc: _nba_sequent__TOP__4
            vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_data_q 
                = ((0xff00U & (IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_data_q)) 
                   | ((IData)(vlSelfRef.tb_cdc_extra__DOT__warst_n)
                       ? (0x000000ffU & (IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_data_d))
                       : 0U));
            vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_en_q 
                = ((0xff00U & (IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_en_q)) 
                   | ((IData)(vlSelfRef.tb_cdc_extra__DOT__warst_n)
                       ? (0x000000ffU & (IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_en_d))
                       : 0U));
            vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_data_q 
                = ((0xff00U & (IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_data_q)) 
                   | ((IData)(vlSelfRef.tb_cdc_extra__DOT__warst_n)
                       ? (0x000000ffU & (IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_data_d))
                       : 0U));
            vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_en_q 
                = ((2U & (IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_en_q)) 
                   | ((IData)(vlSelfRef.tb_cdc_extra__DOT__warst_n) 
                      && (1U & (IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_en_d))));
            if (vlSelfRef.tb_cdc_extra__DOT__warst_n) {
                if (((IData)(vlSelfRef.tb_cdc_extra__DOT__write_pulse) 
                     & (IData)(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__wack_o))) {
                    vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__write_data_q 
                        = vlSelfRef.tb_cdc_extra__DOT__bus_in;
                }
            } else {
                vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__write_data_q = 0U;
            }
            vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__wack_o 
                = ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__request_toggle_q) 
                   == (1U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__u_acknowledge_sync__DOT__sync_q) 
                             >> 1U)));
        }
        vlSelfRef.__Vm_traceActivity[2U] = 1U;
    }
    if ((0x000000000000000fULL & vlSelfRef.__VnbaTriggered[0U])) {
        {
            // Inlined CFunc: _nba_comb__TOP__1
            vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__u_acknowledge_sync__DOT__sync_d 
                = ((2U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__u_acknowledge_sync__DOT__sync_q) 
                          << 1U)) | (IData)(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__acknowledge_toggle_q));
        }
    }
    if ((9ULL & vlSelfRef.__VnbaTriggered[0U])) {
        {
            // Inlined CFunc: _nba_sequent__TOP__5
            vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__pulse_q 
                = ((IData)(vlSelfRef.tb_cdc_extra__DOT__rarst_n) 
                   && ((1U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__u_request_sync__DOT__sync_q) 
                              >> 1U)) != (IData)(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__request_seen_q)));
            if (vlSelfRef.tb_cdc_extra__DOT__rarst_n) {
                if (vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__rising_edge) {
                    vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_data_q 
                        = ((0x00ffU & (IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_data_q)) 
                           | (0x0000ff00U & (IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_data_d)));
                    vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_en_q 
                        = ((0x00ffU & (IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_en_q)) 
                           | (0x0000ff00U & (IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_en_d)));
                }
                if (vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__rising_edge) {
                    vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_data_q 
                        = ((0x00ffU & (IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_data_q)) 
                           | (0x0000ff00U & (IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_data_d)));
                    vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_en_q 
                        = ((1U & (IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_en_q)) 
                           | (2U & (IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_en_d)));
                }
                vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__u_request_sync__DOT__sync_q 
                    = vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__u_request_sync__DOT__sync_d;
            } else {
                vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_data_q 
                    = (0x00ffU & (IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_data_q));
                vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_en_q 
                    = (0x00ffU & (IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_en_q));
                vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_data_q 
                    = (0x00ffU & (IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_data_q));
                vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_en_q 
                    = (1U & (IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_en_q));
                vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__u_request_sync__DOT__sync_q = 0U;
            }
            vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__request_seen_q 
                = vlSelfRef.__Vdly__tb_cdc_extra__DOT__u_bus_sync__DOT__request_seen_q;
        }
        vlSelfRef.__Vm_traceActivity[3U] = 1U;
    }
    if ((6ULL & vlSelfRef.__VnbaTriggered[0U])) {
        {
            // Inlined CFunc: _nba_sequent__TOP__7
            vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__rising_edge 
                = ((~ (IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__u_edge_detector__DOT__data_stream_q)) 
                   & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                      >> 1U));
            vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__rising_edge 
                = ((~ (IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__u_edge_detector__DOT__data_stream_q)) 
                   & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q) 
                      >> 1U));
        }
    }
    if ((0x000000000000000fULL & vlSelfRef.__VnbaTriggered[0U])) {
        {
            // Inlined CFunc: _nba_comb__TOP__2
            vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__u_request_sync__DOT__sync_d 
                = ((2U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__u_request_sync__DOT__sync_q) 
                          << 1U)) | (IData)(vlSelfRef.tb_cdc_extra__DOT__u_bus_sync__DOT__request_toggle_q));
        }
    }
    if ((0x000000000000001fULL & vlSelfRef.__VnbaTriggered[0U])) {
        {
            // Inlined CFunc: _nba_comb__TOP__3
            vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_data_d 
                = ((0x0000ff00U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_data_q) 
                                   << 8U)) | (IData)(vlSelfRef.tb_cdc_extra__DOT__stream_in));
            vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_en_d 
                = ((0x0000ff00U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_en_q) 
                                   << 8U)) | (IData)(vlSelfRef.tb_cdc_extra__DOT__enable_in));
            vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_data_d 
                = ((0x0000ff00U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_data_q) 
                                   << 8U)) | (IData)(vlSelfRef.tb_cdc_extra__DOT__stream_in));
            vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_en_d 
                = ((2U & ((IData)(vlSelfRef.tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_en_q) 
                          << 1U)) | (IData)(vlSelfRef.tb_cdc_extra__DOT__enable_in));
        }
    }
}

void Vtb_cdc_extra___024root___timing_ready(Vtb_cdc_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root___timing_ready\n"); );
    Vtb_cdc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((4ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VtrigSched_h4eb50268__0.ready("@(posedge tb_cdc_extra.wclk)");
    }
    if ((1ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VtrigSched_h01af9d7f__0.ready("@(posedge tb_cdc_extra.rclk)");
    }
}

void Vtb_cdc_extra___024root___timing_resume(Vtb_cdc_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root___timing_resume\n"); );
    Vtb_cdc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VtrigSched_h4eb50268__0.moveToResumeQueue(
                                                          "@(posedge tb_cdc_extra.wclk)");
    vlSelfRef.__VtrigSched_h01af9d7f__0.moveToResumeQueue(
                                                          "@(posedge tb_cdc_extra.rclk)");
    vlSelfRef.__VtrigSched_h4eb50268__0.resume("@(posedge tb_cdc_extra.wclk)");
    vlSelfRef.__VtrigSched_h01af9d7f__0.resume("@(posedge tb_cdc_extra.rclk)");
    if ((0x0000000000000010ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VdlySched.resume();
    }
}

void Vtb_cdc_extra___024root___trigger_orInto__act_vec_vec(VlUnpacked<QData/*63:0*/, 1> &out, const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root___trigger_orInto__act_vec_vec\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = (out[n] | in[n]);
        n = ((IData)(1U) + n);
    } while ((0U >= n));
}

void Vtb_cdc_extra___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 1> &out) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root___trigger_clear__act\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = 0ULL;
        n = ((IData)(1U) + n);
    } while ((1U > n));
}

void Vtb_cdc_extra___024root____VbeforeTrig_h4eb50268__0(Vtb_cdc_extra___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root____VbeforeTrig_h4eb50268__0\n"); );
    Vtb_cdc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 1> __VTmp;
    // Body
    __VTmp[0U] = (QData)((IData)((((IData)(vlSelfRef.tb_cdc_extra__DOT__wclk) 
                                   & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_extra__DOT__wclk__0))) 
                                  << 2U)));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_extra__DOT__wclk__0 
        = vlSelfRef.tb_cdc_extra__DOT__wclk;
    if ((4ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_h4eb50268__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
}

void Vtb_cdc_extra___024root____VbeforeTrig_h01af9d7f__0(Vtb_cdc_extra___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root____VbeforeTrig_h01af9d7f__0\n"); );
    Vtb_cdc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 1> __VTmp;
    // Body
    __VTmp[0U] = (QData)((IData)(((IData)(vlSelfRef.tb_cdc_extra__DOT__rclk) 
                                  & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_extra__DOT__rclk__0)))));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_extra__DOT__rclk__0 
        = vlSelfRef.tb_cdc_extra__DOT__rclk;
    if ((1ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_h01af9d7f__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
}

#ifdef VL_DEBUG
void Vtb_cdc_extra___024root___eval_debug_assertions(Vtb_cdc_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_extra___024root___eval_debug_assertions\n"); );
    Vtb_cdc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
