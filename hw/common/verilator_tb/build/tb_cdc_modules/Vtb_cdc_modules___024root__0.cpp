// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_cdc_modules.h for the primary calling header

#include "Vtb_cdc_modules__pch.h"

VlCoroutine Vtb_cdc_modules___024root___eval_initial__TOP__Vtiming__0(Vtb_cdc_modules___024root* vlSelf);
VlCoroutine Vtb_cdc_modules___024root___eval_initial__TOP__Vtiming__1(Vtb_cdc_modules___024root* vlSelf);
VlCoroutine Vtb_cdc_modules___024root___eval_initial__TOP__Vtiming__2(Vtb_cdc_modules___024root* vlSelf);
VlCoroutine Vtb_cdc_modules___024root___eval_initial__TOP__Vtiming__3(Vtb_cdc_modules___024root* vlSelf);

void Vtb_cdc_modules___024root___eval_initial(Vtb_cdc_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root___eval_initial\n"); );
    Vtb_cdc_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_cdc_modules___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    vlSelfRef.__Vm_traceActivity[2U] = 1U;
    Vtb_cdc_modules___024root___eval_initial__TOP__Vtiming__1(vlSelf);
    Vtb_cdc_modules___024root___eval_initial__TOP__Vtiming__2(vlSelf);
    Vtb_cdc_modules___024root___eval_initial__TOP__Vtiming__3(vlSelf);
}

void Vtb_cdc_modules___024root___eval_sample(Vtb_cdc_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root___eval_sample\n"); );
    Vtb_cdc_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cdc_modules___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

bool Vtb_cdc_modules___024root___eval_ico(Vtb_cdc_modules___024root* vlSelf, CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root___eval_ico\n"); );
    Vtb_cdc_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VicoTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VicoTriggered[0U]) 
                                     | (IData)((IData)(firstIteration)));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_cdc_modules___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
    }
#endif
    return (0U);
}

void Vtb_cdc_modules___024root___timing_ready(Vtb_cdc_modules___024root* vlSelf);
void Vtb_cdc_modules___024root___trigger_orInto__act_vec_vec(VlUnpacked<QData/*63:0*/, 1> &out, const VlUnpacked<QData/*63:0*/, 1> &in);
#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_cdc_modules___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG
bool Vtb_cdc_modules___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in);
void Vtb_cdc_modules___024root___timing_resume(Vtb_cdc_modules___024root* vlSelf);

bool Vtb_cdc_modules___024root___eval_act(Vtb_cdc_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root___eval_act\n"); );
    Vtb_cdc_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VactExecute;
    // Body
    {
        // Inlined CFunc: _eval_triggers_vec__act
        vlSelfRef.__VactTriggered[0U] = (QData)((IData)(
                                                        (((((~ (IData)(vlSelfRef.tb_cdc_modules__DOT__rclk)) 
                                                            & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_modules__DOT__rclk__0)) 
                                                           << 6U) 
                                                          | ((((~ (IData)(vlSelfRef.tb_cdc_modules__DOT__wclk)) 
                                                               & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_modules__DOT__wclk__0)) 
                                                              << 5U) 
                                                             | (vlSelfRef.__VdlySched.awaitingCurrentTime() 
                                                                << 4U))) 
                                                         | (((((~ (IData)(vlSelfRef.tb_cdc_modules__DOT__warst_n)) 
                                                               & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_modules__DOT__warst_n__0)) 
                                                              << 3U) 
                                                             | (((~ (IData)(vlSelfRef.tb_cdc_modules__DOT__rarst_n)) 
                                                                 & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_modules__DOT__rarst_n__0)) 
                                                                << 2U)) 
                                                            | ((((IData)(vlSelfRef.tb_cdc_modules__DOT__wclk) 
                                                                 & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_modules__DOT__wclk__0))) 
                                                                << 1U) 
                                                               | ((IData)(vlSelfRef.tb_cdc_modules__DOT__rclk) 
                                                                  & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_modules__DOT__rclk__0))))))));
        vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_modules__DOT__rclk__0 
            = vlSelfRef.tb_cdc_modules__DOT__rclk;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_modules__DOT__wclk__0 
            = vlSelfRef.tb_cdc_modules__DOT__wclk;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_modules__DOT__rarst_n__0 
            = vlSelfRef.tb_cdc_modules__DOT__rarst_n;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_modules__DOT__warst_n__0 
            = vlSelfRef.tb_cdc_modules__DOT__warst_n;
    }
    Vtb_cdc_modules___024root___timing_ready(vlSelf);
    Vtb_cdc_modules___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VactTriggered, vlSelfRef.__VactTriggeredAcc);
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_cdc_modules___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
    }
#endif
    Vtb_cdc_modules___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VnbaTriggered, vlSelfRef.__VactTriggered);
    __VactExecute = Vtb_cdc_modules___024root___trigger_anySet__act(vlSelfRef.__VactTriggered);
    if (__VactExecute) {
        vlSelfRef.__VactTriggeredAcc.fill(0ULL);
        Vtb_cdc_modules___024root___timing_resume(vlSelf);
    }
    return (__VactExecute);
}

bool Vtb_cdc_modules___024root___eval_inact(Vtb_cdc_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root___eval_inact\n"); );
    Vtb_cdc_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VinactExecute;
    // Body
    __VinactExecute = vlSelfRef.__VdlySched.awaitingZeroDelay();
    if (__VinactExecute) {
        VL_FATAL_MT("/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 4, "", "ZERODLY: Design Verilated with '--no-sched-zero-delay', but #0 delay executed at runtime");
    }
    return (__VinactExecute);
}

void Vtb_cdc_modules___024root___eval_body__nba(Vtb_cdc_modules___024root* vlSelf);
void Vtb_cdc_modules___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 1> &out);

bool Vtb_cdc_modules___024root___eval_nba(Vtb_cdc_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root___eval_nba\n"); );
    Vtb_cdc_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = Vtb_cdc_modules___024root___trigger_anySet__act(vlSelfRef.__VnbaTriggered);
    if (__VnbaExecute) {
        Vtb_cdc_modules___024root___eval_body__nba(vlSelf);
        Vtb_cdc_modules___024root___trigger_clear__act(vlSelfRef.__VnbaTriggered);
    }
    return (__VnbaExecute);
}

bool Vtb_cdc_modules___024root___eval_obs(Vtb_cdc_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root___eval_obs\n"); );
    Vtb_cdc_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vtb_cdc_modules___024root___eval_react(Vtb_cdc_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root___eval_react\n"); );
    Vtb_cdc_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

void Vtb_cdc_modules___024root___eval_postponed(Vtb_cdc_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root___eval_postponed\n"); );
    Vtb_cdc_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

void Vtb_cdc_modules___024root____VbeforeTrig_h33f51bbb__0(Vtb_cdc_modules___024root* vlSelf, const char* __VeventDescription);
void Vtb_cdc_modules___024root____VbeforeTrig_hae74f80e__0(Vtb_cdc_modules___024root* vlSelf, const char* __VeventDescription);
void Vtb_cdc_modules___024root____VbeforeTrig_h33f51c86__0(Vtb_cdc_modules___024root* vlSelf, const char* __VeventDescription);
void Vtb_cdc_modules___024root____VbeforeTrig_hae74f623__0(Vtb_cdc_modules___024root* vlSelf, const char* __VeventDescription);

VlCoroutine Vtb_cdc_modules___024root___eval_initial__TOP__Vtiming__0(Vtb_cdc_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root___eval_initial__TOP__Vtiming__0\n"); );
    Vtb_cdc_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ tb_cdc_modules__DOT__unnamedblk1_1__DOT____Vrepeat0;
    tb_cdc_modules__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ tb_cdc_modules__DOT__unnamedblk1_2__DOT____Vrepeat1;
    tb_cdc_modules__DOT__unnamedblk1_2__DOT____Vrepeat1 = 0;
    IData/*31:0*/ tb_cdc_modules__DOT__unnamedblk1_3__DOT____Vrepeat2;
    tb_cdc_modules__DOT__unnamedblk1_3__DOT____Vrepeat2 = 0;
    IData/*31:0*/ tb_cdc_modules__DOT__unnamedblk1_4__DOT____Vrepeat3;
    tb_cdc_modules__DOT__unnamedblk1_4__DOT____Vrepeat3 = 0;
    IData/*31:0*/ tb_cdc_modules__DOT__unnamedblk1_5__DOT____Vrepeat4;
    tb_cdc_modules__DOT__unnamedblk1_5__DOT____Vrepeat4 = 0;
    IData/*31:0*/ tb_cdc_modules__DOT__unnamedblk1_6__DOT____Vrepeat5;
    tb_cdc_modules__DOT__unnamedblk1_6__DOT____Vrepeat5 = 0;
    IData/*31:0*/ tb_cdc_modules__DOT__unnamedblk1_7__DOT____Vrepeat6;
    tb_cdc_modules__DOT__unnamedblk1_7__DOT____Vrepeat6 = 0;
    IData/*31:0*/ tb_cdc_modules__DOT__unnamedblk1_8__DOT____Vrepeat7;
    tb_cdc_modules__DOT__unnamedblk1_8__DOT____Vrepeat7 = 0;
    IData/*31:0*/ tb_cdc_modules__DOT__unnamedblk1_9__DOT____Vrepeat8;
    tb_cdc_modules__DOT__unnamedblk1_9__DOT____Vrepeat8 = 0;
    IData/*31:0*/ tb_cdc_modules__DOT__unnamedblk1_10__DOT____Vrepeat9;
    tb_cdc_modules__DOT__unnamedblk1_10__DOT____Vrepeat9 = 0;
    IData/*31:0*/ tb_cdc_modules__DOT__unnamedblk1_11__DOT____Vrepeat10;
    tb_cdc_modules__DOT__unnamedblk1_11__DOT____Vrepeat10 = 0;
    IData/*31:0*/ tb_cdc_modules__DOT__unnamedblk1_12__DOT____Vrepeat11;
    tb_cdc_modules__DOT__unnamedblk1_12__DOT____Vrepeat11 = 0;
    // Body
    vlSymsp->_vm_contextp__->dumpfile("wave.vcd"s);
    vlSymsp->_traceDumpOpen();
    tb_cdc_modules__DOT__unnamedblk1_1__DOT____Vrepeat0 = 3U;
    while (VL_LTS_III(32, 0U, tb_cdc_modules__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_cdc_modules___024root____VbeforeTrig_h33f51bbb__0(vlSelf, 
                                                              "@(posedge tb_cdc_modules.wclk)");
        co_await vlSelfRef.__VtrigSched_h33f51bbb__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_cdc_modules.wclk)", 
                                                             "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 
                                                             103);
        vlSelfRef.__Vm_traceActivity[3U] = 1U;
        tb_cdc_modules__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (tb_cdc_modules__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    tb_cdc_modules__DOT__unnamedblk1_2__DOT____Vrepeat1 = 3U;
    while (VL_LTS_III(32, 0U, tb_cdc_modules__DOT__unnamedblk1_2__DOT____Vrepeat1)) {
        Vtb_cdc_modules___024root____VbeforeTrig_hae74f80e__0(vlSelf, 
                                                              "@(posedge tb_cdc_modules.rclk)");
        co_await vlSelfRef.__VtrigSched_hae74f80e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_cdc_modules.rclk)", 
                                                             "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 
                                                             104);
        vlSelfRef.__Vm_traceActivity[3U] = 1U;
        tb_cdc_modules__DOT__unnamedblk1_2__DOT____Vrepeat1 
            = (tb_cdc_modules__DOT__unnamedblk1_2__DOT____Vrepeat1 
               - (IData)(1U));
    }
    vlSelfRef.tb_cdc_modules__DOT__warst_n = 1U;
    vlSelfRef.tb_cdc_modules__DOT__rarst_n = 1U;
    tb_cdc_modules__DOT__unnamedblk1_3__DOT____Vrepeat2 = 4U;
    while (VL_LTS_III(32, 0U, tb_cdc_modules__DOT__unnamedblk1_3__DOT____Vrepeat2)) {
        Vtb_cdc_modules___024root____VbeforeTrig_hae74f80e__0(vlSelf, 
                                                              "@(posedge tb_cdc_modules.rclk)");
        co_await vlSelfRef.__VtrigSched_hae74f80e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_cdc_modules.rclk)", 
                                                             "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 
                                                             107);
        vlSelfRef.__Vm_traceActivity[3U] = 1U;
        tb_cdc_modules__DOT__unnamedblk1_3__DOT____Vrepeat2 
            = (tb_cdc_modules__DOT__unnamedblk1_3__DOT____Vrepeat2 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 
                                         108);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    if (VL_UNLIKELY(((0U != vlSelfRef.tb_cdc_modules__DOT__u_gray_ptr__DOT__wptr_gray_sync[1U])))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cdc_modules.sv:111: Assertion failed in %m: Gray pointer reset value mismatch: got %b\n",4, 'M',vlSymsp->name(),"tb_cdc_modules", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000)
                     , '#',4,vlSelfRef.tb_cdc_modules__DOT__u_gray_ptr__DOT__wptr_gray_sync[1U]);
        VL_STOP_MT("/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 111, "", false);
    }
    vlSelfRef.tb_cdc_modules__DOT__write_pointer = 1U;
    tb_cdc_modules__DOT__unnamedblk1_4__DOT____Vrepeat3 = 4U;
    while (VL_LTS_III(32, 0U, tb_cdc_modules__DOT__unnamedblk1_4__DOT____Vrepeat3)) {
        Vtb_cdc_modules___024root____VbeforeTrig_hae74f80e__0(vlSelf, 
                                                              "@(posedge tb_cdc_modules.rclk)");
        co_await vlSelfRef.__VtrigSched_hae74f80e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_cdc_modules.rclk)", 
                                                             "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 
                                                             114);
        vlSelfRef.__Vm_traceActivity[3U] = 1U;
        tb_cdc_modules__DOT__unnamedblk1_4__DOT____Vrepeat3 
            = (tb_cdc_modules__DOT__unnamedblk1_4__DOT____Vrepeat3 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 
                                         115);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    if (VL_UNLIKELY(((1U != vlSelfRef.tb_cdc_modules__DOT__u_gray_ptr__DOT__wptr_gray_sync[1U])))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cdc_modules.sv:117: Assertion failed in %m: Binary pointer 1 did not synchronize as Gray 0001: got %b\n",4, 'M',vlSymsp->name(),"tb_cdc_modules", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000)
                     , '#',4,vlSelfRef.tb_cdc_modules__DOT__u_gray_ptr__DOT__wptr_gray_sync[1U]);
        VL_STOP_MT("/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 117, "", false);
    }
    vlSelfRef.tb_cdc_modules__DOT__write_pointer = 3U;
    tb_cdc_modules__DOT__unnamedblk1_5__DOT____Vrepeat4 = 4U;
    while (VL_LTS_III(32, 0U, tb_cdc_modules__DOT__unnamedblk1_5__DOT____Vrepeat4)) {
        Vtb_cdc_modules___024root____VbeforeTrig_hae74f80e__0(vlSelf, 
                                                              "@(posedge tb_cdc_modules.rclk)");
        co_await vlSelfRef.__VtrigSched_hae74f80e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_cdc_modules.rclk)", 
                                                             "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 
                                                             121);
        vlSelfRef.__Vm_traceActivity[3U] = 1U;
        tb_cdc_modules__DOT__unnamedblk1_5__DOT____Vrepeat4 
            = (tb_cdc_modules__DOT__unnamedblk1_5__DOT____Vrepeat4 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 
                                         122);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    if (VL_UNLIKELY(((2U != vlSelfRef.tb_cdc_modules__DOT__u_gray_ptr__DOT__wptr_gray_sync[1U])))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cdc_modules.sv:124: Assertion failed in %m: Binary pointer 3 did not synchronize as Gray 0010: got %b\n",4, 'M',vlSymsp->name(),"tb_cdc_modules", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000)
                     , '#',4,vlSelfRef.tb_cdc_modules__DOT__u_gray_ptr__DOT__wptr_gray_sync[1U]);
        VL_STOP_MT("/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 124, "", false);
    }
    Vtb_cdc_modules___024root____VbeforeTrig_h33f51c86__0(vlSelf, 
                                                          "@(negedge tb_cdc_modules.wclk)");
    co_await vlSelfRef.__VtrigSched_h33f51c86__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cdc_modules.wclk)", 
                                                         "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 
                                                         127);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    vlSelfRef.tb_cdc_modules__DOT__pulse_src = 1U;
    Vtb_cdc_modules___024root____VbeforeTrig_h33f51c86__0(vlSelf, 
                                                          "@(negedge tb_cdc_modules.wclk)");
    co_await vlSelfRef.__VtrigSched_h33f51c86__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cdc_modules.wclk)", 
                                                         "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 
                                                         129);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    vlSelfRef.tb_cdc_modules__DOT__pulse_src = 0U;
    tb_cdc_modules__DOT__unnamedblk1_6__DOT____Vrepeat5 = 3U;
    while (VL_LTS_III(32, 0U, tb_cdc_modules__DOT__unnamedblk1_6__DOT____Vrepeat5)) {
        Vtb_cdc_modules___024root____VbeforeTrig_h33f51bbb__0(vlSelf, 
                                                              "@(posedge tb_cdc_modules.wclk)");
        co_await vlSelfRef.__VtrigSched_h33f51bbb__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_cdc_modules.wclk)", 
                                                             "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 
                                                             131);
        vlSelfRef.__Vm_traceActivity[3U] = 1U;
        tb_cdc_modules__DOT__unnamedblk1_6__DOT____Vrepeat5 
            = (tb_cdc_modules__DOT__unnamedblk1_6__DOT____Vrepeat5 
               - (IData)(1U));
    }
    Vtb_cdc_modules___024root____VbeforeTrig_h33f51c86__0(vlSelf, 
                                                          "@(negedge tb_cdc_modules.wclk)");
    co_await vlSelfRef.__VtrigSched_h33f51c86__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cdc_modules.wclk)", 
                                                         "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 
                                                         132);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    vlSelfRef.tb_cdc_modules__DOT__pulse_src = 1U;
    Vtb_cdc_modules___024root____VbeforeTrig_h33f51c86__0(vlSelf, 
                                                          "@(negedge tb_cdc_modules.wclk)");
    co_await vlSelfRef.__VtrigSched_h33f51c86__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cdc_modules.wclk)", 
                                                         "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 
                                                         134);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    vlSelfRef.tb_cdc_modules__DOT__pulse_src = 0U;
    tb_cdc_modules__DOT__unnamedblk1_7__DOT____Vrepeat6 = 0x0000000aU;
    while (VL_LTS_III(32, 0U, tb_cdc_modules__DOT__unnamedblk1_7__DOT____Vrepeat6)) {
        Vtb_cdc_modules___024root____VbeforeTrig_hae74f80e__0(vlSelf, 
                                                              "@(posedge tb_cdc_modules.rclk)");
        co_await vlSelfRef.__VtrigSched_hae74f80e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_cdc_modules.rclk)", 
                                                             "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 
                                                             136);
        vlSelfRef.__Vm_traceActivity[3U] = 1U;
        tb_cdc_modules__DOT__unnamedblk1_7__DOT____Vrepeat6 
            = (tb_cdc_modules__DOT__unnamedblk1_7__DOT____Vrepeat6 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 
                                         137);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    if (VL_UNLIKELY(((2U != vlSelfRef.tb_cdc_modules__DOT__pulse_count)))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cdc_modules.sv:139: Assertion failed in %m: Expected exactly two synchronized pulses, observed %0d\n",4, 'M',vlSymsp->name(),"tb_cdc_modules", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000)
                     , '~',32,vlSelfRef.tb_cdc_modules__DOT__pulse_count);
        VL_STOP_MT("/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 139, "", false);
    }
    vlSelfRef.tb_cdc_modules__DOT__data_src = 0xabU;
    Vtb_cdc_modules___024root____VbeforeTrig_h33f51c86__0(vlSelf, 
                                                          "@(negedge tb_cdc_modules.wclk)");
    co_await vlSelfRef.__VtrigSched_h33f51c86__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cdc_modules.wclk)", 
                                                         "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 
                                                         142);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    vlSelfRef.tb_cdc_modules__DOT__req_src = 1U;
    tb_cdc_modules__DOT__unnamedblk1_8__DOT____Vrepeat7 = 8U;
    while (VL_LTS_III(32, 0U, tb_cdc_modules__DOT__unnamedblk1_8__DOT____Vrepeat7)) {
        Vtb_cdc_modules___024root____VbeforeTrig_hae74f80e__0(vlSelf, 
                                                              "@(posedge tb_cdc_modules.rclk)");
        co_await vlSelfRef.__VtrigSched_hae74f80e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_cdc_modules.rclk)", 
                                                             "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 
                                                             144);
        vlSelfRef.__Vm_traceActivity[3U] = 1U;
        tb_cdc_modules__DOT__unnamedblk1_8__DOT____Vrepeat7 
            = (tb_cdc_modules__DOT__unnamedblk1_8__DOT____Vrepeat7 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 
                                         145);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    if (VL_UNLIKELY(((1U & (~ ((IData)(vlSelfRef.tb_cdc_modules__DOT__u_handshake__DOT__req_sync_q) 
                               >> 1U)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cdc_modules.sv:147: Assertion failed in %m: Handshake request did not reach destination domain\n",3, 'M',vlSymsp->name(),"tb_cdc_modules", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 147, "", false);
    }
    if (VL_UNLIKELY(((0xabU != (IData)(vlSelfRef.tb_cdc_modules__DOT__u_handshake__DOT__data_stable_q))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cdc_modules.sv:149: Assertion failed in %m: Handshake data mismatch: expected AB, got %h\n",4, 'M',vlSymsp->name(),"tb_cdc_modules", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000)
                     , '#',8,(IData)(vlSelfRef.tb_cdc_modules__DOT__u_handshake__DOT__data_stable_q));
        VL_STOP_MT("/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 149, "", false);
    }
    Vtb_cdc_modules___024root____VbeforeTrig_hae74f623__0(vlSelf, 
                                                          "@(negedge tb_cdc_modules.rclk)");
    co_await vlSelfRef.__VtrigSched_hae74f623__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cdc_modules.rclk)", 
                                                         "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 
                                                         151);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    vlSelfRef.tb_cdc_modules__DOT__resp_dst = 1U;
    tb_cdc_modules__DOT__unnamedblk1_9__DOT____Vrepeat8 = 8U;
    while (VL_LTS_III(32, 0U, tb_cdc_modules__DOT__unnamedblk1_9__DOT____Vrepeat8)) {
        Vtb_cdc_modules___024root____VbeforeTrig_h33f51bbb__0(vlSelf, 
                                                              "@(posedge tb_cdc_modules.wclk)");
        co_await vlSelfRef.__VtrigSched_h33f51bbb__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_cdc_modules.wclk)", 
                                                             "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 
                                                             153);
        vlSelfRef.__Vm_traceActivity[3U] = 1U;
        tb_cdc_modules__DOT__unnamedblk1_9__DOT____Vrepeat8 
            = (tb_cdc_modules__DOT__unnamedblk1_9__DOT____Vrepeat8 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 
                                         154);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    if (VL_UNLIKELY(((1U & (~ ((IData)(vlSelfRef.tb_cdc_modules__DOT__u_handshake__DOT__resp_sync_q) 
                               >> 1U)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cdc_modules.sv:156: Assertion failed in %m: Handshake acknowledge did not return to source domain\n",3, 'M',vlSymsp->name(),"tb_cdc_modules", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 156, "", false);
    }
    Vtb_cdc_modules___024root____VbeforeTrig_h33f51c86__0(vlSelf, 
                                                          "@(negedge tb_cdc_modules.wclk)");
    co_await vlSelfRef.__VtrigSched_h33f51c86__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cdc_modules.wclk)", 
                                                         "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 
                                                         158);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    vlSelfRef.tb_cdc_modules__DOT__req_src = 0U;
    Vtb_cdc_modules___024root____VbeforeTrig_hae74f623__0(vlSelf, 
                                                          "@(negedge tb_cdc_modules.rclk)");
    co_await vlSelfRef.__VtrigSched_hae74f623__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cdc_modules.rclk)", 
                                                         "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 
                                                         160);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    vlSelfRef.tb_cdc_modules__DOT__resp_dst = 0U;
    tb_cdc_modules__DOT__unnamedblk1_10__DOT____Vrepeat9 = 8U;
    while (VL_LTS_III(32, 0U, tb_cdc_modules__DOT__unnamedblk1_10__DOT____Vrepeat9)) {
        Vtb_cdc_modules___024root____VbeforeTrig_hae74f80e__0(vlSelf, 
                                                              "@(posedge tb_cdc_modules.rclk)");
        co_await vlSelfRef.__VtrigSched_hae74f80e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_cdc_modules.rclk)", 
                                                             "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 
                                                             162);
        vlSelfRef.__Vm_traceActivity[3U] = 1U;
        tb_cdc_modules__DOT__unnamedblk1_10__DOT____Vrepeat9 
            = (tb_cdc_modules__DOT__unnamedblk1_10__DOT____Vrepeat9 
               - (IData)(1U));
    }
    tb_cdc_modules__DOT__unnamedblk1_11__DOT____Vrepeat10 = 8U;
    while (VL_LTS_III(32, 0U, tb_cdc_modules__DOT__unnamedblk1_11__DOT____Vrepeat10)) {
        Vtb_cdc_modules___024root____VbeforeTrig_h33f51bbb__0(vlSelf, 
                                                              "@(posedge tb_cdc_modules.wclk)");
        co_await vlSelfRef.__VtrigSched_h33f51bbb__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_cdc_modules.wclk)", 
                                                             "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 
                                                             163);
        vlSelfRef.__Vm_traceActivity[3U] = 1U;
        tb_cdc_modules__DOT__unnamedblk1_11__DOT____Vrepeat10 
            = (tb_cdc_modules__DOT__unnamedblk1_11__DOT____Vrepeat10 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 
                                         164);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    if (VL_UNLIKELY(((2U & ((IData)(vlSelfRef.tb_cdc_modules__DOT__u_handshake__DOT__req_sync_q) 
                            | (IData)(vlSelfRef.tb_cdc_modules__DOT__u_handshake__DOT__resp_sync_q)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cdc_modules.sv:166: Assertion failed in %m: Handshake request/acknowledge did not return to idle\n",3, 'M',vlSymsp->name(),"tb_cdc_modules", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 166, "", false);
    }
    vlSelfRef.tb_cdc_modules__DOT__stable_data_src = 0x42U;
    Vtb_cdc_modules___024root____VbeforeTrig_h33f51c86__0(vlSelf, 
                                                          "@(negedge tb_cdc_modules.wclk)");
    co_await vlSelfRef.__VtrigSched_h33f51c86__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cdc_modules.wclk)", 
                                                         "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 
                                                         169);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    vlSelfRef.tb_cdc_modules__DOT__data_valid_src = 1U;
    Vtb_cdc_modules___024root____VbeforeTrig_h33f51c86__0(vlSelf, 
                                                          "@(negedge tb_cdc_modules.wclk)");
    co_await vlSelfRef.__VtrigSched_h33f51c86__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_cdc_modules.wclk)", 
                                                         "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 
                                                         171);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    vlSelfRef.tb_cdc_modules__DOT__data_valid_src = 0U;
    tb_cdc_modules__DOT__unnamedblk1_12__DOT____Vrepeat11 = 0x0000000cU;
    while (VL_LTS_III(32, 0U, tb_cdc_modules__DOT__unnamedblk1_12__DOT____Vrepeat11)) {
        Vtb_cdc_modules___024root____VbeforeTrig_hae74f80e__0(vlSelf, 
                                                              "@(posedge tb_cdc_modules.rclk)");
        co_await vlSelfRef.__VtrigSched_hae74f80e__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_cdc_modules.rclk)", 
                                                             "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 
                                                             173);
        vlSelfRef.__Vm_traceActivity[3U] = 1U;
        tb_cdc_modules__DOT__unnamedblk1_12__DOT____Vrepeat11 
            = (tb_cdc_modules__DOT__unnamedblk1_12__DOT____Vrepeat11 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 
                                         174);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    if (VL_UNLIKELY(((1U & (~ (IData)(vlSelfRef.tb_cdc_modules__DOT__stable_data_seen)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cdc_modules.sv:176: Assertion failed in %m: Stabilized data valid was never asserted\n",3, 'M',vlSymsp->name(),"tb_cdc_modules", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 176, "", false);
    }
    if (VL_UNLIKELY(((0x42U != (IData)(vlSelfRef.tb_cdc_modules__DOT__stable_data_observed))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_cdc_modules.sv:178: Assertion failed in %m: Stabilized data mismatch: expected 42, got %h\n",4, 'M',vlSymsp->name(),"tb_cdc_modules", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000)
                     , '#',8,(IData)(vlSelfRef.tb_cdc_modules__DOT__stable_data_observed));
        VL_STOP_MT("/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 178, "", false);
    }
    VL_WRITEF_NX("PASS: tb_cdc_modules (Gray pointer, pulse count, handshake, stable data)\n",0);
    VL_FINISH_MT("/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 182, "");
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    co_return;
}

VlCoroutine Vtb_cdc_modules___024root___eval_initial__TOP__Vtiming__1(Vtb_cdc_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root___eval_initial__TOP__Vtiming__1\n"); );
    Vtb_cdc_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    co_await vlSelfRef.__VdlySched.delay(0x00000000001e8480ULL, 
                                         nullptr, "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 
                                         186);
    VL_WRITEF_NX("[%0t] %%Fatal: tb_cdc_modules.sv:187: Assertion failed in %m: CDC testbench timed out\n",3, 'M',vlSymsp->name(),"tb_cdc_modules", 'T',-9
                 , '#',64,VL_TIME_UNITED_Q(1000));
    VL_STOP_MT("/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 187, "", false);
    co_return;
}

VlCoroutine Vtb_cdc_modules___024root___eval_initial__TOP__Vtiming__2(Vtb_cdc_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root___eval_initial__TOP__Vtiming__2\n"); );
    Vtb_cdc_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (VL_LIKELY(!vlSymsp->_vm_contextp__->gotFinish())) {
        co_await vlSelfRef.__VdlySched.delay(0x0000000000001d4cULL, 
                                             nullptr, 
                                             "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 
                                             36);
        vlSelfRef.tb_cdc_modules__DOT__rclk = (1U & 
                                               (~ (IData)(vlSelfRef.tb_cdc_modules__DOT__rclk)));
    }
    co_return;
}

VlCoroutine Vtb_cdc_modules___024root___eval_initial__TOP__Vtiming__3(Vtb_cdc_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root___eval_initial__TOP__Vtiming__3\n"); );
    Vtb_cdc_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (VL_LIKELY(!vlSymsp->_vm_contextp__->gotFinish())) {
        co_await vlSelfRef.__VdlySched.delay(0x0000000000001388ULL, 
                                             nullptr, 
                                             "/mnt/d/Development/hardware/auriga/hw/common/tb/tb_cdc_modules.sv", 
                                             35);
        vlSelfRef.tb_cdc_modules__DOT__wclk = (1U & 
                                               (~ (IData)(vlSelfRef.tb_cdc_modules__DOT__wclk)));
    }
    co_return;
}

bool Vtb_cdc_modules___024root___trigger_anySet__ico(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root___trigger_anySet__ico\n"); );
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

bool Vtb_cdc_modules___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root___trigger_anySet__act\n"); );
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

extern const VlUnpacked<CData/*1:0*/, 64> Vtb_cdc_modules__ConstPool__TABLE_0;
extern const VlUnpacked<CData/*0:0*/, 64> Vtb_cdc_modules__ConstPool__TABLE_1;
extern const VlUnpacked<CData/*2:0*/, 64> Vtb_cdc_modules__ConstPool__TABLE_2;

void Vtb_cdc_modules___024root___eval_body__nba(Vtb_cdc_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root___eval_body__nba\n"); );
    Vtb_cdc_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((0x000000000000000aULL & vlSelfRef.__VnbaTriggered[0U])) {
        {
            // Inlined CFunc: _nba_sequent__TOP__0
            CData/*5:0*/ __Vinline_0__nba_sequent__TOP__0___Vtableidx1;
            __Vinline_0__nba_sequent__TOP__0___Vtableidx1 = 0;
            CData/*3:0*/ __Vinline_0__nba_sequent__TOP__0___VdlyVal__tb_cdc_modules__DOT__u_gray_ptr__DOT__rptr_gray_sync__v0;
            __Vinline_0__nba_sequent__TOP__0___VdlyVal__tb_cdc_modules__DOT__u_gray_ptr__DOT__rptr_gray_sync__v0 = 0;
            CData/*0:0*/ __Vinline_0__nba_sequent__TOP__0___VdlySet__tb_cdc_modules__DOT__u_gray_ptr__DOT__rptr_gray_sync__v0;
            __Vinline_0__nba_sequent__TOP__0___VdlySet__tb_cdc_modules__DOT__u_gray_ptr__DOT__rptr_gray_sync__v0 = 0;
            CData/*3:0*/ __Vinline_0__nba_sequent__TOP__0___VdlyVal__tb_cdc_modules__DOT__u_gray_ptr__DOT__rptr_gray_sync__v1;
            __Vinline_0__nba_sequent__TOP__0___VdlyVal__tb_cdc_modules__DOT__u_gray_ptr__DOT__rptr_gray_sync__v1 = 0;
            CData/*0:0*/ __Vinline_0__nba_sequent__TOP__0___VdlySet__tb_cdc_modules__DOT__u_gray_ptr__DOT__rptr_gray_sync__v2;
            __Vinline_0__nba_sequent__TOP__0___VdlySet__tb_cdc_modules__DOT__u_gray_ptr__DOT__rptr_gray_sync__v2 = 0;
            vlSelfRef.__Vdly__tb_cdc_modules__DOT__u_handshake__DOT__resp_sync_q 
                = vlSelfRef.tb_cdc_modules__DOT__u_handshake__DOT__resp_sync_q;
            vlSelfRef.__Vdly__tb_cdc_modules__DOT__u_pulse_sync__DOT__pulse_level_q 
                = vlSelfRef.tb_cdc_modules__DOT__u_pulse_sync__DOT__pulse_level_q;
            __Vinline_0__nba_sequent__TOP__0___VdlySet__tb_cdc_modules__DOT__u_gray_ptr__DOT__rptr_gray_sync__v0 = 0U;
            __Vinline_0__nba_sequent__TOP__0___VdlySet__tb_cdc_modules__DOT__u_gray_ptr__DOT__rptr_gray_sync__v2 = 0U;
            if (vlSelfRef.tb_cdc_modules__DOT__warst_n) {
                vlSelfRef.__Vdly__tb_cdc_modules__DOT__u_handshake__DOT__resp_sync_q 
                    = ((2U & ((IData)(vlSelfRef.tb_cdc_modules__DOT__u_handshake__DOT__resp_sync_q) 
                              << 1U)) | (IData)(vlSelfRef.tb_cdc_modules__DOT__resp_dst));
                __Vinline_0__nba_sequent__TOP__0___VdlyVal__tb_cdc_modules__DOT__u_gray_ptr__DOT__rptr_gray_sync__v0 
                    = vlSelfRef.tb_cdc_modules__DOT__u_gray_ptr__DOT__rptr_gray;
                __Vinline_0__nba_sequent__TOP__0___VdlySet__tb_cdc_modules__DOT__u_gray_ptr__DOT__rptr_gray_sync__v0 = 1U;
                __Vinline_0__nba_sequent__TOP__0___VdlyVal__tb_cdc_modules__DOT__u_gray_ptr__DOT__rptr_gray_sync__v1 
                    = vlSelfRef.tb_cdc_modules__DOT__u_gray_ptr__DOT__rptr_gray_sync[0U];
            } else {
                vlSelfRef.__Vdly__tb_cdc_modules__DOT__u_handshake__DOT__resp_sync_q = 0U;
                __Vinline_0__nba_sequent__TOP__0___VdlySet__tb_cdc_modules__DOT__u_gray_ptr__DOT__rptr_gray_sync__v2 = 1U;
            }
            __Vinline_0__nba_sequent__TOP__0___Vtableidx1 
                = (((IData)(vlSelfRef.tb_cdc_modules__DOT__u_pulse_sync__DOT__pulse_hold_count_q) 
                    << 3U) | (((IData)(vlSelfRef.tb_cdc_modules__DOT__u_pulse_sync__DOT__pulse_level_q) 
                               << 2U) | (((IData)(vlSelfRef.tb_cdc_modules__DOT__pulse_src) 
                                          << 1U) | (IData)(vlSelfRef.tb_cdc_modules__DOT__warst_n))));
            if ((0U != (1U & Vtb_cdc_modules__ConstPool__TABLE_0
                        [__Vinline_0__nba_sequent__TOP__0___Vtableidx1]))) {
                vlSelfRef.__Vdly__tb_cdc_modules__DOT__u_pulse_sync__DOT__pulse_level_q 
                    = Vtb_cdc_modules__ConstPool__TABLE_1
                    [__Vinline_0__nba_sequent__TOP__0___Vtableidx1];
            }
            if ((0U != (2U & Vtb_cdc_modules__ConstPool__TABLE_0
                        [__Vinline_0__nba_sequent__TOP__0___Vtableidx1]))) {
                vlSelfRef.tb_cdc_modules__DOT__u_pulse_sync__DOT__pulse_hold_count_q 
                    = Vtb_cdc_modules__ConstPool__TABLE_2
                    [__Vinline_0__nba_sequent__TOP__0___Vtableidx1];
            }
            if (__Vinline_0__nba_sequent__TOP__0___VdlySet__tb_cdc_modules__DOT__u_gray_ptr__DOT__rptr_gray_sync__v0) {
                vlSelfRef.tb_cdc_modules__DOT__u_gray_ptr__DOT__rptr_gray_sync[0U] 
                    = __Vinline_0__nba_sequent__TOP__0___VdlyVal__tb_cdc_modules__DOT__u_gray_ptr__DOT__rptr_gray_sync__v0;
                vlSelfRef.tb_cdc_modules__DOT__u_gray_ptr__DOT__rptr_gray_sync[1U] 
                    = __Vinline_0__nba_sequent__TOP__0___VdlyVal__tb_cdc_modules__DOT__u_gray_ptr__DOT__rptr_gray_sync__v1;
            }
            if (__Vinline_0__nba_sequent__TOP__0___VdlySet__tb_cdc_modules__DOT__u_gray_ptr__DOT__rptr_gray_sync__v2) {
                vlSelfRef.tb_cdc_modules__DOT__u_gray_ptr__DOT__rptr_gray_sync[0U] = 0U;
                vlSelfRef.tb_cdc_modules__DOT__u_gray_ptr__DOT__rptr_gray_sync[1U] = 0U;
            }
        }
        vlSelfRef.__Vm_traceActivity[4U] = 1U;
    }
    if ((5ULL & vlSelfRef.__VnbaTriggered[0U])) {
        {
            // Inlined CFunc: _nba_sequent__TOP__1
            CData/*1:0*/ __Vinline_0__nba_sequent__TOP__1___Vdly__tb_cdc_modules__DOT__u_handshake__DOT__req_sync_q;
            __Vinline_0__nba_sequent__TOP__1___Vdly__tb_cdc_modules__DOT__u_handshake__DOT__req_sync_q = 0;
            CData/*3:0*/ __Vinline_0__nba_sequent__TOP__1___VdlyVal__tb_cdc_modules__DOT__u_gray_ptr__DOT__wptr_gray_sync__v0;
            __Vinline_0__nba_sequent__TOP__1___VdlyVal__tb_cdc_modules__DOT__u_gray_ptr__DOT__wptr_gray_sync__v0 = 0;
            CData/*0:0*/ __Vinline_0__nba_sequent__TOP__1___VdlySet__tb_cdc_modules__DOT__u_gray_ptr__DOT__wptr_gray_sync__v0;
            __Vinline_0__nba_sequent__TOP__1___VdlySet__tb_cdc_modules__DOT__u_gray_ptr__DOT__wptr_gray_sync__v0 = 0;
            CData/*3:0*/ __Vinline_0__nba_sequent__TOP__1___VdlyVal__tb_cdc_modules__DOT__u_gray_ptr__DOT__wptr_gray_sync__v1;
            __Vinline_0__nba_sequent__TOP__1___VdlyVal__tb_cdc_modules__DOT__u_gray_ptr__DOT__wptr_gray_sync__v1 = 0;
            CData/*0:0*/ __Vinline_0__nba_sequent__TOP__1___VdlySet__tb_cdc_modules__DOT__u_gray_ptr__DOT__wptr_gray_sync__v2;
            __Vinline_0__nba_sequent__TOP__1___VdlySet__tb_cdc_modules__DOT__u_gray_ptr__DOT__wptr_gray_sync__v2 = 0;
            __Vinline_0__nba_sequent__TOP__1___Vdly__tb_cdc_modules__DOT__u_handshake__DOT__req_sync_q 
                = vlSelfRef.tb_cdc_modules__DOT__u_handshake__DOT__req_sync_q;
            vlSelfRef.__Vdly__tb_cdc_modules__DOT__u_pulse_sync__DOT__sync_chain_q 
                = vlSelfRef.tb_cdc_modules__DOT__u_pulse_sync__DOT__sync_chain_q;
            vlSelfRef.__Vdly__tb_cdc_modules__DOT__u_data_stable__DOT__stab_count_q 
                = vlSelfRef.tb_cdc_modules__DOT__u_data_stable__DOT__stab_count_q;
            vlSelfRef.__Vdly__tb_cdc_modules__DOT__u_data_stable__DOT__valid_sync_q 
                = vlSelfRef.tb_cdc_modules__DOT__u_data_stable__DOT__valid_sync_q;
            __Vinline_0__nba_sequent__TOP__1___VdlySet__tb_cdc_modules__DOT__u_gray_ptr__DOT__wptr_gray_sync__v0 = 0U;
            __Vinline_0__nba_sequent__TOP__1___VdlySet__tb_cdc_modules__DOT__u_gray_ptr__DOT__wptr_gray_sync__v2 = 0U;
            if (vlSelfRef.tb_cdc_modules__DOT__rarst_n) {
                __Vinline_0__nba_sequent__TOP__1___Vdly__tb_cdc_modules__DOT__u_handshake__DOT__req_sync_q 
                    = ((2U & ((IData)(vlSelfRef.tb_cdc_modules__DOT__u_handshake__DOT__req_sync_q) 
                              << 1U)) | (IData)(vlSelfRef.tb_cdc_modules__DOT__req_src));
                vlSelfRef.__Vdly__tb_cdc_modules__DOT__u_pulse_sync__DOT__sync_chain_q 
                    = ((2U & ((IData)(vlSelfRef.tb_cdc_modules__DOT__u_pulse_sync__DOT__sync_chain_q) 
                              << 1U)) | (IData)(vlSelfRef.tb_cdc_modules__DOT__u_pulse_sync__DOT__pulse_level_q));
                vlSelfRef.__Vdly__tb_cdc_modules__DOT__u_data_stable__DOT__stab_count_q 
                    = ((((IData)(vlSelfRef.tb_cdc_modules__DOT__u_data_stable__DOT__valid_sync_q) 
                         >> 1U) & (2U > (IData)(vlSelfRef.tb_cdc_modules__DOT__u_data_stable__DOT__stab_count_q)))
                        ? (7U & ((IData)(1U) + (IData)(vlSelfRef.tb_cdc_modules__DOT__u_data_stable__DOT__stab_count_q)))
                        : 0U);
                vlSelfRef.__Vdly__tb_cdc_modules__DOT__u_data_stable__DOT__valid_sync_q 
                    = ((2U & ((IData)(vlSelfRef.tb_cdc_modules__DOT__u_data_stable__DOT__valid_sync_q) 
                              << 1U)) | (IData)(vlSelfRef.tb_cdc_modules__DOT__u_data_stable__DOT__data_valid_level_q));
                __Vinline_0__nba_sequent__TOP__1___VdlyVal__tb_cdc_modules__DOT__u_gray_ptr__DOT__wptr_gray_sync__v0 
                    = ((IData)(vlSelfRef.tb_cdc_modules__DOT__write_pointer) 
                       ^ ((IData)(vlSelfRef.tb_cdc_modules__DOT__write_pointer) 
                          >> 1U));
                __Vinline_0__nba_sequent__TOP__1___VdlySet__tb_cdc_modules__DOT__u_gray_ptr__DOT__wptr_gray_sync__v0 = 1U;
                __Vinline_0__nba_sequent__TOP__1___VdlyVal__tb_cdc_modules__DOT__u_gray_ptr__DOT__wptr_gray_sync__v1 
                    = vlSelfRef.tb_cdc_modules__DOT__u_gray_ptr__DOT__wptr_gray_sync[0U];
                if ((IData)((((IData)(vlSelfRef.tb_cdc_modules__DOT__u_handshake__DOT__req_sync_q) 
                              >> 1U) & (~ ((IData)(vlSelfRef.tb_cdc_modules__DOT__u_handshake__DOT__resp_sync_q) 
                                           >> 1U))))) {
                    vlSelfRef.tb_cdc_modules__DOT__u_handshake__DOT__data_stable_q 
                        = vlSelfRef.tb_cdc_modules__DOT__data_src;
                }
            } else {
                __Vinline_0__nba_sequent__TOP__1___Vdly__tb_cdc_modules__DOT__u_handshake__DOT__req_sync_q = 0U;
                vlSelfRef.__Vdly__tb_cdc_modules__DOT__u_pulse_sync__DOT__sync_chain_q = 0U;
                vlSelfRef.__Vdly__tb_cdc_modules__DOT__u_data_stable__DOT__stab_count_q = 0U;
                vlSelfRef.__Vdly__tb_cdc_modules__DOT__u_data_stable__DOT__valid_sync_q = 0U;
                __Vinline_0__nba_sequent__TOP__1___VdlySet__tb_cdc_modules__DOT__u_gray_ptr__DOT__wptr_gray_sync__v2 = 1U;
                vlSelfRef.tb_cdc_modules__DOT__u_handshake__DOT__data_stable_q = 0U;
            }
            if (__Vinline_0__nba_sequent__TOP__1___VdlySet__tb_cdc_modules__DOT__u_gray_ptr__DOT__wptr_gray_sync__v0) {
                vlSelfRef.tb_cdc_modules__DOT__u_gray_ptr__DOT__wptr_gray_sync[0U] 
                    = __Vinline_0__nba_sequent__TOP__1___VdlyVal__tb_cdc_modules__DOT__u_gray_ptr__DOT__wptr_gray_sync__v0;
                vlSelfRef.tb_cdc_modules__DOT__u_gray_ptr__DOT__wptr_gray_sync[1U] 
                    = __Vinline_0__nba_sequent__TOP__1___VdlyVal__tb_cdc_modules__DOT__u_gray_ptr__DOT__wptr_gray_sync__v1;
            }
            if (__Vinline_0__nba_sequent__TOP__1___VdlySet__tb_cdc_modules__DOT__u_gray_ptr__DOT__wptr_gray_sync__v2) {
                vlSelfRef.tb_cdc_modules__DOT__u_gray_ptr__DOT__wptr_gray_sync[0U] = 0U;
                vlSelfRef.tb_cdc_modules__DOT__u_gray_ptr__DOT__wptr_gray_sync[1U] = 0U;
            }
            vlSelfRef.tb_cdc_modules__DOT__u_handshake__DOT__req_sync_q 
                = __Vinline_0__nba_sequent__TOP__1___Vdly__tb_cdc_modules__DOT__u_handshake__DOT__req_sync_q;
        }
        vlSelfRef.__Vm_traceActivity[5U] = 1U;
    }
    if ((1ULL & vlSelfRef.__VnbaTriggered[0U])) {
        {
            // Inlined CFunc: _nba_sequent__TOP__2
            if (((~ (IData)(vlSelfRef.tb_cdc_modules__DOT__u_pulse_sync__DOT__pulse_prev_q)) 
                 & ((IData)(vlSelfRef.tb_cdc_modules__DOT__u_pulse_sync__DOT__sync_chain_q) 
                    >> 1U))) {
                vlSelfRef.tb_cdc_modules__DOT__pulse_count 
                    = ((IData)(1U) + vlSelfRef.tb_cdc_modules__DOT__pulse_count);
            }
            if ((2U == (IData)(vlSelfRef.tb_cdc_modules__DOT__u_data_stable__DOT__stab_count_q))) {
                vlSelfRef.tb_cdc_modules__DOT__stable_data_seen = 1U;
                vlSelfRef.tb_cdc_modules__DOT__stable_data_observed 
                    = vlSelfRef.tb_cdc_modules__DOT__u_data_stable__DOT__data_stable_q;
            }
        }
    }
    if ((0x000000000000000aULL & vlSelfRef.__VnbaTriggered[0U])) {
        {
            // Inlined CFunc: _nba_sequent__TOP__3
            vlSelfRef.tb_cdc_modules__DOT__u_pulse_sync__DOT__pulse_level_q 
                = vlSelfRef.__Vdly__tb_cdc_modules__DOT__u_pulse_sync__DOT__pulse_level_q;
            vlSelfRef.tb_cdc_modules__DOT__u_handshake__DOT__resp_sync_q 
                = vlSelfRef.__Vdly__tb_cdc_modules__DOT__u_handshake__DOT__resp_sync_q;
        }
        vlSelfRef.__Vm_traceActivity[6U] = 1U;
    }
    if ((2ULL & vlSelfRef.__VnbaTriggered[0U])) {
        {
            // Inlined CFunc: _nba_sequent__TOP__4
            if (vlSelfRef.tb_cdc_modules__DOT__data_valid_src) {
                vlSelfRef.tb_cdc_modules__DOT__u_data_stable__DOT__data_valid_level_q = 1U;
            }
        }
    }
    if ((5ULL & vlSelfRef.__VnbaTriggered[0U])) {
        {
            // Inlined CFunc: _nba_sequent__TOP__5
            vlSelfRef.tb_cdc_modules__DOT__u_pulse_sync__DOT__pulse_prev_q 
                = ((IData)(vlSelfRef.tb_cdc_modules__DOT__rarst_n) 
                   && (1U & ((IData)(vlSelfRef.tb_cdc_modules__DOT__u_pulse_sync__DOT__sync_chain_q) 
                             >> 1U)));
            if (vlSelfRef.tb_cdc_modules__DOT__rarst_n) {
                if ((((IData)(vlSelfRef.tb_cdc_modules__DOT__u_data_stable__DOT__valid_sync_q) 
                      >> 1U) & (2U > (IData)(vlSelfRef.tb_cdc_modules__DOT__u_data_stable__DOT__stab_count_q)))) {
                    vlSelfRef.tb_cdc_modules__DOT__u_data_stable__DOT__data_stable_q 
                        = vlSelfRef.tb_cdc_modules__DOT__u_data_stable__DOT__data_captured_q;
                }
            } else {
                vlSelfRef.tb_cdc_modules__DOT__u_data_stable__DOT__data_stable_q = 0U;
            }
            vlSelfRef.tb_cdc_modules__DOT__u_pulse_sync__DOT__sync_chain_q 
                = vlSelfRef.__Vdly__tb_cdc_modules__DOT__u_pulse_sync__DOT__sync_chain_q;
            vlSelfRef.tb_cdc_modules__DOT__u_data_stable__DOT__valid_sync_q 
                = vlSelfRef.__Vdly__tb_cdc_modules__DOT__u_data_stable__DOT__valid_sync_q;
            vlSelfRef.tb_cdc_modules__DOT__u_data_stable__DOT__stab_count_q 
                = vlSelfRef.__Vdly__tb_cdc_modules__DOT__u_data_stable__DOT__stab_count_q;
        }
        vlSelfRef.__Vm_traceActivity[7U] = 1U;
    }
    if ((2ULL & vlSelfRef.__VnbaTriggered[0U])) {
        {
            // Inlined CFunc: _nba_sequent__TOP__6
            if (vlSelfRef.tb_cdc_modules__DOT__data_valid_src) {
                vlSelfRef.tb_cdc_modules__DOT__u_data_stable__DOT__data_captured_q 
                    = vlSelfRef.tb_cdc_modules__DOT__stable_data_src;
            }
        }
    }
}

void Vtb_cdc_modules___024root___timing_ready(Vtb_cdc_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root___timing_ready\n"); );
    Vtb_cdc_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((2ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VtrigSched_h33f51bbb__0.ready("@(posedge tb_cdc_modules.wclk)");
    }
    if ((1ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VtrigSched_hae74f80e__0.ready("@(posedge tb_cdc_modules.rclk)");
    }
    if ((0x0000000000000020ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VtrigSched_h33f51c86__0.ready("@(negedge tb_cdc_modules.wclk)");
    }
    if ((0x0000000000000040ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VtrigSched_hae74f623__0.ready("@(negedge tb_cdc_modules.rclk)");
    }
}

void Vtb_cdc_modules___024root___timing_resume(Vtb_cdc_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root___timing_resume\n"); );
    Vtb_cdc_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VtrigSched_h33f51bbb__0.moveToResumeQueue(
                                                          "@(posedge tb_cdc_modules.wclk)");
    vlSelfRef.__VtrigSched_hae74f80e__0.moveToResumeQueue(
                                                          "@(posedge tb_cdc_modules.rclk)");
    vlSelfRef.__VtrigSched_h33f51c86__0.moveToResumeQueue(
                                                          "@(negedge tb_cdc_modules.wclk)");
    vlSelfRef.__VtrigSched_hae74f623__0.moveToResumeQueue(
                                                          "@(negedge tb_cdc_modules.rclk)");
    vlSelfRef.__VtrigSched_h33f51bbb__0.resume("@(posedge tb_cdc_modules.wclk)");
    vlSelfRef.__VtrigSched_hae74f80e__0.resume("@(posedge tb_cdc_modules.rclk)");
    vlSelfRef.__VtrigSched_h33f51c86__0.resume("@(negedge tb_cdc_modules.wclk)");
    vlSelfRef.__VtrigSched_hae74f623__0.resume("@(negedge tb_cdc_modules.rclk)");
    if ((0x0000000000000010ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VdlySched.resume();
    }
}

void Vtb_cdc_modules___024root___trigger_orInto__act_vec_vec(VlUnpacked<QData/*63:0*/, 1> &out, const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root___trigger_orInto__act_vec_vec\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = (out[n] | in[n]);
        n = ((IData)(1U) + n);
    } while ((0U >= n));
}

void Vtb_cdc_modules___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 1> &out) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root___trigger_clear__act\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = 0ULL;
        n = ((IData)(1U) + n);
    } while ((1U > n));
}

void Vtb_cdc_modules___024root____VbeforeTrig_h33f51bbb__0(Vtb_cdc_modules___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root____VbeforeTrig_h33f51bbb__0\n"); );
    Vtb_cdc_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 1> __VTmp;
    // Body
    __VTmp[0U] = (QData)((IData)(((((~ (IData)(vlSelfRef.tb_cdc_modules__DOT__wclk)) 
                                    & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_modules__DOT__wclk__0)) 
                                   << 5U) | (((IData)(vlSelfRef.tb_cdc_modules__DOT__wclk) 
                                              & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_modules__DOT__wclk__0))) 
                                             << 1U))));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_modules__DOT__wclk__0 
        = vlSelfRef.tb_cdc_modules__DOT__wclk;
    if ((2ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_h33f51bbb__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h33f51bbb__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h33f51bbb__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h33f51bbb__0.ready(__VeventDescription);
    }
    if ((0x0000000000000020ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_h33f51c86__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h33f51c86__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h33f51c86__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h33f51c86__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h33f51c86__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h33f51c86__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h33f51c86__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h33f51c86__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
}

void Vtb_cdc_modules___024root____VbeforeTrig_hae74f80e__0(Vtb_cdc_modules___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root____VbeforeTrig_hae74f80e__0\n"); );
    Vtb_cdc_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 1> __VTmp;
    // Body
    __VTmp[0U] = (QData)((IData)(((((~ (IData)(vlSelfRef.tb_cdc_modules__DOT__rclk)) 
                                    & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_modules__DOT__rclk__0)) 
                                   << 6U) | ((IData)(vlSelfRef.tb_cdc_modules__DOT__rclk) 
                                             & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_modules__DOT__rclk__0))))));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_modules__DOT__rclk__0 
        = vlSelfRef.tb_cdc_modules__DOT__rclk;
    if ((1ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_hae74f80e__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_hae74f80e__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_hae74f80e__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_hae74f80e__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_hae74f80e__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_hae74f80e__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_hae74f80e__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_hae74f80e__0.ready(__VeventDescription);
    }
    if ((0x0000000000000040ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_hae74f623__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_hae74f623__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
}

void Vtb_cdc_modules___024root____VbeforeTrig_h33f51c86__0(Vtb_cdc_modules___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root____VbeforeTrig_h33f51c86__0\n"); );
    Vtb_cdc_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 1> __VTmp;
    // Body
    __VTmp[0U] = (QData)((IData)(((((~ (IData)(vlSelfRef.tb_cdc_modules__DOT__wclk)) 
                                    & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_modules__DOT__wclk__0)) 
                                   << 5U) | (((IData)(vlSelfRef.tb_cdc_modules__DOT__wclk) 
                                              & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_modules__DOT__wclk__0))) 
                                             << 1U))));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_modules__DOT__wclk__0 
        = vlSelfRef.tb_cdc_modules__DOT__wclk;
    if ((2ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_h33f51bbb__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h33f51bbb__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h33f51bbb__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h33f51bbb__0.ready(__VeventDescription);
    }
    if ((0x0000000000000020ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_h33f51c86__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h33f51c86__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h33f51c86__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h33f51c86__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h33f51c86__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h33f51c86__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h33f51c86__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h33f51c86__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
}

void Vtb_cdc_modules___024root____VbeforeTrig_hae74f623__0(Vtb_cdc_modules___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root____VbeforeTrig_hae74f623__0\n"); );
    Vtb_cdc_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 1> __VTmp;
    // Body
    __VTmp[0U] = (QData)((IData)(((((~ (IData)(vlSelfRef.tb_cdc_modules__DOT__rclk)) 
                                    & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_modules__DOT__rclk__0)) 
                                   << 6U) | ((IData)(vlSelfRef.tb_cdc_modules__DOT__rclk) 
                                             & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_modules__DOT__rclk__0))))));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_cdc_modules__DOT__rclk__0 
        = vlSelfRef.tb_cdc_modules__DOT__rclk;
    if ((1ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_hae74f80e__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_hae74f80e__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_hae74f80e__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_hae74f80e__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_hae74f80e__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_hae74f80e__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_hae74f80e__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_hae74f80e__0.ready(__VeventDescription);
    }
    if ((0x0000000000000040ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_hae74f623__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_hae74f623__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
}

#ifdef VL_DEBUG
void Vtb_cdc_modules___024root___eval_debug_assertions(Vtb_cdc_modules___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_cdc_modules___024root___eval_debug_assertions\n"); );
    Vtb_cdc_modules__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
