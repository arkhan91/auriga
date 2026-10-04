// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_crc_parity_pipeline.h for the primary calling header

#include "Vtb_crc_parity_pipeline__pch.h"

VlCoroutine Vtb_crc_parity_pipeline___024root___eval_initial__TOP__Vtiming__0(Vtb_crc_parity_pipeline___024root* vlSelf);
VlCoroutine Vtb_crc_parity_pipeline___024root___eval_initial__TOP__Vtiming__1(Vtb_crc_parity_pipeline___024root* vlSelf);
VlCoroutine Vtb_crc_parity_pipeline___024root___eval_initial__TOP__Vtiming__2(Vtb_crc_parity_pipeline___024root* vlSelf);

void Vtb_crc_parity_pipeline___024root___eval_initial(Vtb_crc_parity_pipeline___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root___eval_initial\n"); );
    Vtb_crc_parity_pipeline__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_crc_parity_pipeline___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    vlSelfRef.__Vm_traceActivity[2U] = 1U;
    Vtb_crc_parity_pipeline___024root___eval_initial__TOP__Vtiming__1(vlSelf);
    Vtb_crc_parity_pipeline___024root___eval_initial__TOP__Vtiming__2(vlSelf);
}

void Vtb_crc_parity_pipeline___024root___eval_sample(Vtb_crc_parity_pipeline___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root___eval_sample\n"); );
    Vtb_crc_parity_pipeline__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_crc_parity_pipeline___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

bool Vtb_crc_parity_pipeline___024root___eval_ico(Vtb_crc_parity_pipeline___024root* vlSelf, CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root___eval_ico\n"); );
    Vtb_crc_parity_pipeline__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VicoTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VicoTriggered[0U]) 
                                     | (IData)((IData)(firstIteration)));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_crc_parity_pipeline___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
    }
#endif
    return (0U);
}

void Vtb_crc_parity_pipeline___024root___timing_ready(Vtb_crc_parity_pipeline___024root* vlSelf);
void Vtb_crc_parity_pipeline___024root___trigger_orInto__act_vec_vec(VlUnpacked<QData/*63:0*/, 1> &out, const VlUnpacked<QData/*63:0*/, 1> &in);
#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_crc_parity_pipeline___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG
bool Vtb_crc_parity_pipeline___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in);
void Vtb_crc_parity_pipeline___024root___timing_resume(Vtb_crc_parity_pipeline___024root* vlSelf);
void Vtb_crc_parity_pipeline___024root___act_comb__TOP__0(Vtb_crc_parity_pipeline___024root* vlSelf);

bool Vtb_crc_parity_pipeline___024root___eval_act(Vtb_crc_parity_pipeline___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root___eval_act\n"); );
    Vtb_crc_parity_pipeline__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VactExecute;
    // Body
    {
        // Inlined CFunc: _eval_triggers_vec__act
        vlSelfRef.__VactTriggered[0U] = (QData)((IData)(
                                                        (((((~ (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__clk)) 
                                                            & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_crc_parity_pipeline__DOT__clk__0)) 
                                                           << 3U) 
                                                          | (vlSelfRef.__VdlySched.awaitingCurrentTime() 
                                                             << 2U)) 
                                                         | ((((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__clk) 
                                                              & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_crc_parity_pipeline__DOT__clk__0))) 
                                                             << 1U) 
                                                            | ((~ (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__arst_n)) 
                                                               & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_crc_parity_pipeline__DOT__arst_n__0))))));
        vlSelfRef.__Vtrigprevexpr___TOP__tb_crc_parity_pipeline__DOT__arst_n__0 
            = vlSelfRef.tb_crc_parity_pipeline__DOT__arst_n;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_crc_parity_pipeline__DOT__clk__0 
            = vlSelfRef.tb_crc_parity_pipeline__DOT__clk;
    }
    Vtb_crc_parity_pipeline___024root___timing_ready(vlSelf);
    Vtb_crc_parity_pipeline___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VactTriggered, vlSelfRef.__VactTriggeredAcc);
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_crc_parity_pipeline___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
    }
#endif
    Vtb_crc_parity_pipeline___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VnbaTriggered, vlSelfRef.__VactTriggered);
    __VactExecute = Vtb_crc_parity_pipeline___024root___trigger_anySet__act(vlSelfRef.__VactTriggered);
    if (__VactExecute) {
        vlSelfRef.__VactTriggeredAcc.fill(0ULL);
        Vtb_crc_parity_pipeline___024root___timing_resume(vlSelf);
        {
            // Inlined CFunc: _eval_body__act
            if ((0x000000000000000eULL & vlSelfRef.__VactTriggered[0U])) {
                Vtb_crc_parity_pipeline___024root___act_comb__TOP__0(vlSelf);
            }
        }
    }
    return (__VactExecute);
}

bool Vtb_crc_parity_pipeline___024root___eval_inact(Vtb_crc_parity_pipeline___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root___eval_inact\n"); );
    Vtb_crc_parity_pipeline__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VinactExecute;
    // Body
    __VinactExecute = vlSelfRef.__VdlySched.awaitingZeroDelay();
    if (__VinactExecute) {
        VL_FATAL_MT("tb_crc_parity_pipeline.sv", 3, "", "ZERODLY: Design Verilated with '--no-sched-zero-delay', but #0 delay executed at runtime");
    }
    return (__VinactExecute);
}

void Vtb_crc_parity_pipeline___024root___nba_comb__TOP__0(Vtb_crc_parity_pipeline___024root* vlSelf);
void Vtb_crc_parity_pipeline___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 1> &out);

bool Vtb_crc_parity_pipeline___024root___eval_nba(Vtb_crc_parity_pipeline___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root___eval_nba\n"); );
    Vtb_crc_parity_pipeline__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = Vtb_crc_parity_pipeline___024root___trigger_anySet__act(vlSelfRef.__VnbaTriggered);
    if (__VnbaExecute) {
        {
            // Inlined CFunc: _eval_body__nba
            if ((3ULL & vlSelfRef.__VnbaTriggered[0U])) {
                {
                    // Inlined CFunc: _nba_sequent__TOP__0
                    CData/*1:0*/ __Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___Vdly__tb_crc_parity_pipeline__DOT__u_pipeline__DOT__valid_q;
                    __Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___Vdly__tb_crc_parity_pipeline__DOT__u_pipeline__DOT__valid_q = 0;
                    CData/*7:0*/ __Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___VdlyVal__tb_crc_parity_pipeline__DOT__u_pipeline__DOT__data_q__v0;
                    __Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___VdlyVal__tb_crc_parity_pipeline__DOT__u_pipeline__DOT__data_q__v0 = 0;
                    CData/*0:0*/ __Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___VdlySet__tb_crc_parity_pipeline__DOT__u_pipeline__DOT__data_q__v0;
                    __Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___VdlySet__tb_crc_parity_pipeline__DOT__u_pipeline__DOT__data_q__v0 = 0;
                    CData/*7:0*/ __Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___VdlyVal__tb_crc_parity_pipeline__DOT__u_pipeline__DOT__data_q__v1;
                    __Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___VdlyVal__tb_crc_parity_pipeline__DOT__u_pipeline__DOT__data_q__v1 = 0;
                    CData/*0:0*/ __Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___VdlySet__tb_crc_parity_pipeline__DOT__u_pipeline__DOT__data_q__v1;
                    __Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___VdlySet__tb_crc_parity_pipeline__DOT__u_pipeline__DOT__data_q__v1 = 0;
                    CData/*0:0*/ __Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___VdlySet__tb_crc_parity_pipeline__DOT__u_pipeline__DOT__data_q__v2;
                    __Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___VdlySet__tb_crc_parity_pipeline__DOT__u_pipeline__DOT__data_q__v2 = 0;
                    __Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___Vdly__tb_crc_parity_pipeline__DOT__u_pipeline__DOT__valid_q 
                        = vlSelfRef.tb_crc_parity_pipeline__DOT__u_pipeline__DOT__valid_q;
                    __Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___VdlySet__tb_crc_parity_pipeline__DOT__u_pipeline__DOT__data_q__v0 = 0U;
                    __Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___VdlySet__tb_crc_parity_pipeline__DOT__u_pipeline__DOT__data_q__v1 = 0U;
                    __Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___VdlySet__tb_crc_parity_pipeline__DOT__u_pipeline__DOT__data_q__v2 = 0U;
                    if (vlSelfRef.tb_crc_parity_pipeline__DOT__arst_n) {
                        if ((1U & (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_pipeline__DOT__stage_ready))) {
                            __Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___Vdly__tb_crc_parity_pipeline__DOT__u_pipeline__DOT__valid_q 
                                = ((2U & __Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___Vdly__tb_crc_parity_pipeline__DOT__u_pipeline__DOT__valid_q) 
                                   | (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__valid_in));
                            if (vlSelfRef.tb_crc_parity_pipeline__DOT__valid_in) {
                                __Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___VdlyVal__tb_crc_parity_pipeline__DOT__u_pipeline__DOT__data_q__v0 
                                    = vlSelfRef.tb_crc_parity_pipeline__DOT__pipeline_data_in;
                                __Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___VdlySet__tb_crc_parity_pipeline__DOT__u_pipeline__DOT__data_q__v0 = 1U;
                            }
                        }
                        if ((2U & (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_pipeline__DOT__stage_ready))) {
                            __Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___Vdly__tb_crc_parity_pipeline__DOT__u_pipeline__DOT__valid_q 
                                = ((1U & __Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___Vdly__tb_crc_parity_pipeline__DOT__u_pipeline__DOT__valid_q) 
                                   | (2U & ((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_pipeline__DOT__valid_q) 
                                            << 1U)));
                            if ((1U & (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_pipeline__DOT__valid_q))) {
                                __Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___VdlyVal__tb_crc_parity_pipeline__DOT__u_pipeline__DOT__data_q__v1 
                                    = vlSelfRef.tb_crc_parity_pipeline__DOT__u_pipeline__DOT__data_q[0U];
                                __Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___VdlySet__tb_crc_parity_pipeline__DOT__u_pipeline__DOT__data_q__v1 = 1U;
                            }
                        }
                    } else {
                        __Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___Vdly__tb_crc_parity_pipeline__DOT__u_pipeline__DOT__valid_q = 0U;
                        __Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___VdlySet__tb_crc_parity_pipeline__DOT__u_pipeline__DOT__data_q__v2 = 1U;
                    }
                    if (__Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___VdlySet__tb_crc_parity_pipeline__DOT__u_pipeline__DOT__data_q__v0) {
                        vlSelfRef.tb_crc_parity_pipeline__DOT__u_pipeline__DOT__data_q[0U] 
                            = __Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___VdlyVal__tb_crc_parity_pipeline__DOT__u_pipeline__DOT__data_q__v0;
                    }
                    if (__Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___VdlySet__tb_crc_parity_pipeline__DOT__u_pipeline__DOT__data_q__v1) {
                        vlSelfRef.tb_crc_parity_pipeline__DOT__u_pipeline__DOT__data_q[1U] 
                            = __Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___VdlyVal__tb_crc_parity_pipeline__DOT__u_pipeline__DOT__data_q__v1;
                    }
                    if (__Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___VdlySet__tb_crc_parity_pipeline__DOT__u_pipeline__DOT__data_q__v2) {
                        vlSelfRef.tb_crc_parity_pipeline__DOT__u_pipeline__DOT__data_q[0U] = 0U;
                        vlSelfRef.tb_crc_parity_pipeline__DOT__u_pipeline__DOT__data_q[1U] = 0U;
                    }
                    vlSelfRef.tb_crc_parity_pipeline__DOT__u_pipeline__DOT__valid_q 
                        = __Vinline_0__eval_body__nba___Vinline_0__nba_sequent__TOP__0___Vdly__tb_crc_parity_pipeline__DOT__u_pipeline__DOT__valid_q;
                }
                vlSelfRef.__Vm_traceActivity[4U] = 1U;
            }
            if ((0x000000000000000eULL & vlSelfRef.__VnbaTriggered[0U])) {
                Vtb_crc_parity_pipeline___024root___nba_comb__TOP__0(vlSelf);
            }
            if ((0x000000000000000fULL & vlSelfRef.__VnbaTriggered[0U])) {
                {
                    // Inlined CFunc: _nba_comb__TOP__1
                    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_30 
                        = (1U & ((~ ((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_pipeline__DOT__valid_q) 
                                     >> 1U)) | (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__ready_out)));
                    vlSelfRef.tb_crc_parity_pipeline__DOT__u_pipeline__DOT__stage_ready 
                        = (((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__ready_out) 
                            << 2U) | (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_30) 
                                       << 1U) | (1U 
                                                 & ((~ (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_pipeline__DOT__valid_q)) 
                                                    | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_30)))));
                }
            }
        }
        Vtb_crc_parity_pipeline___024root___trigger_clear__act(vlSelfRef.__VnbaTriggered);
    }
    return (__VnbaExecute);
}

bool Vtb_crc_parity_pipeline___024root___eval_obs(Vtb_crc_parity_pipeline___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root___eval_obs\n"); );
    Vtb_crc_parity_pipeline__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vtb_crc_parity_pipeline___024root___eval_react(Vtb_crc_parity_pipeline___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root___eval_react\n"); );
    Vtb_crc_parity_pipeline__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

void Vtb_crc_parity_pipeline___024root___eval_postponed(Vtb_crc_parity_pipeline___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root___eval_postponed\n"); );
    Vtb_crc_parity_pipeline__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

void Vtb_crc_parity_pipeline___024root____VbeforeTrig_h2b3b6d9d__0(Vtb_crc_parity_pipeline___024root* vlSelf, const char* __VeventDescription);
void Vtb_crc_parity_pipeline___024root____VbeforeTrig_h2b3b6c74__0(Vtb_crc_parity_pipeline___024root* vlSelf, const char* __VeventDescription);

VlCoroutine Vtb_crc_parity_pipeline___024root___eval_initial__TOP__Vtiming__0(Vtb_crc_parity_pipeline___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root___eval_initial__TOP__Vtiming__0\n"); );
    Vtb_crc_parity_pipeline__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ tb_crc_parity_pipeline__DOT__unnamedblk1__DOT__i;
    tb_crc_parity_pipeline__DOT__unnamedblk1__DOT__i = 0;
    IData/*31:0*/ tb_crc_parity_pipeline__DOT__unnamedblk1_1__DOT____Vrepeat0;
    tb_crc_parity_pipeline__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    // Body
    vlSymsp->_vm_contextp__->dumpfile("wave.vcd"s);
    vlSymsp->_traceDumpOpen();
    vlSelfRef.tb_crc_parity_pipeline__DOT__crc_state = 0U;
    tb_crc_parity_pipeline__DOT__unnamedblk1__DOT__i = 0U;
    while (VL_GTS_III(32, 9U, tb_crc_parity_pipeline__DOT__unnamedblk1__DOT__i)) {
        vlSelfRef.tb_crc_parity_pipeline__DOT__crc_data 
            = ((8U >= (0x0000000fU & tb_crc_parity_pipeline__DOT__unnamedblk1__DOT__i))
                ? vlSelfRef.tb_crc_parity_pipeline__DOT__message
               [(0x0000000fU & tb_crc_parity_pipeline__DOT__unnamedblk1__DOT__i)]
                : 0U);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "tb_crc_parity_pipeline.sv", 
                                             72);
        vlSelfRef.__Vm_traceActivity[3U] = 1U;
        vlSelfRef.tb_crc_parity_pipeline__DOT__crc_state 
            = vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next;
        tb_crc_parity_pipeline__DOT__unnamedblk1__DOT__i 
            = ((IData)(1U) + tb_crc_parity_pipeline__DOT__unnamedblk1__DOT__i);
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_crc_parity_pipeline.sv", 
                                         75);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    if (VL_UNLIKELY(((0xf4U != (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__crc_state))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_crc_parity_pipeline.sv:77: Assertion failed in %m: CRC-8/ATM check value mismatch: expected F4, got %h\n",4, 'M',vlSymsp->name(),"tb_crc_parity_pipeline", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000)
                     , '#',8,(IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__crc_state));
        VL_STOP_MT("tb_crc_parity_pipeline.sv", 77, "", false);
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_crc_parity_pipeline.sv", 
                                         79);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    if (VL_UNLIKELY((((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_even_parity__DOT__error_o) 
                      | (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_odd_parity__DOT__error_o))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_crc_parity_pipeline.sv:82: Assertion failed in %m: Parity generator/checker rejected valid parity bits\n",3, 'M',vlSymsp->name(),"tb_crc_parity_pipeline", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_crc_parity_pipeline.sv", 82, "", false);
    }
    vlSelfRef.tb_crc_parity_pipeline__DOT__even_parity_in = 1U;
    vlSelfRef.tb_crc_parity_pipeline__DOT__odd_parity_in = 0U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_crc_parity_pipeline.sv", 
                                         85);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    if (VL_UNLIKELY(((1U & ((~ (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_even_parity__DOT__error_o)) 
                            | (~ (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_odd_parity__DOT__error_o))))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_crc_parity_pipeline.sv:87: Assertion failed in %m: Parity checker did not detect flipped parity bits\n",3, 'M',vlSymsp->name(),"tb_crc_parity_pipeline", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_crc_parity_pipeline.sv", 87, "", false);
    }
    tb_crc_parity_pipeline__DOT__unnamedblk1_1__DOT____Vrepeat0 = 2U;
    while (VL_LTS_III(32, 0U, tb_crc_parity_pipeline__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_crc_parity_pipeline___024root____VbeforeTrig_h2b3b6d9d__0(vlSelf, 
                                                                      "@(posedge tb_crc_parity_pipeline.clk)");
        co_await vlSelfRef.__VtrigSched_h2b3b6d9d__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_crc_parity_pipeline.clk)", 
                                                             "tb_crc_parity_pipeline.sv", 
                                                             89);
        vlSelfRef.__Vm_traceActivity[3U] = 1U;
        tb_crc_parity_pipeline__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (tb_crc_parity_pipeline__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_crc_parity_pipeline.sv", 
                                         90);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    vlSelfRef.tb_crc_parity_pipeline__DOT__arst_n = 1U;
    if (VL_UNLIKELY(((2U & (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_pipeline__DOT__valid_q))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_crc_parity_pipeline.sv:92: Assertion failed in %m: Pipeline valid was not cleared by reset\n",3, 'M',vlSymsp->name(),"tb_crc_parity_pipeline", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_crc_parity_pipeline.sv", 92, "", false);
    }
    Vtb_crc_parity_pipeline___024root____VbeforeTrig_h2b3b6c74__0(vlSelf, 
                                                                  "@(negedge tb_crc_parity_pipeline.clk)");
    co_await vlSelfRef.__VtrigSched_h2b3b6c74__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_crc_parity_pipeline.clk)", 
                                                         "tb_crc_parity_pipeline.sv", 
                                                         95);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    vlSelfRef.tb_crc_parity_pipeline__DOT__pipeline_data_in = 0xa1U;
    vlSelfRef.tb_crc_parity_pipeline__DOT__valid_in = 1U;
    if (VL_UNLIKELY(((1U & (~ ((~ (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_pipeline__DOT__valid_q)) 
                               | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_30))))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_crc_parity_pipeline.sv:99: Assertion failed in %m: Empty pipeline did not assert input ready\n",3, 'M',vlSymsp->name(),"tb_crc_parity_pipeline", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_crc_parity_pipeline.sv", 99, "", false);
    }
    Vtb_crc_parity_pipeline___024root____VbeforeTrig_h2b3b6d9d__0(vlSelf, 
                                                                  "@(posedge tb_crc_parity_pipeline.clk)");
    co_await vlSelfRef.__VtrigSched_h2b3b6d9d__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_crc_parity_pipeline.clk)", 
                                                         "tb_crc_parity_pipeline.sv", 
                                                         100);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_crc_parity_pipeline.sv", 
                                         101);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    if (VL_UNLIKELY(((2U & (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_pipeline__DOT__valid_q))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_crc_parity_pipeline.sv:103: Assertion failed in %m: Two-stage pipeline produced data before two clock edges\n",3, 'M',vlSymsp->name(),"tb_crc_parity_pipeline", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_crc_parity_pipeline.sv", 103, "", false);
    }
    Vtb_crc_parity_pipeline___024root____VbeforeTrig_h2b3b6c74__0(vlSelf, 
                                                                  "@(negedge tb_crc_parity_pipeline.clk)");
    co_await vlSelfRef.__VtrigSched_h2b3b6c74__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_crc_parity_pipeline.clk)", 
                                                         "tb_crc_parity_pipeline.sv", 
                                                         104);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    vlSelfRef.tb_crc_parity_pipeline__DOT__valid_in = 0U;
    Vtb_crc_parity_pipeline___024root____VbeforeTrig_h2b3b6d9d__0(vlSelf, 
                                                                  "@(posedge tb_crc_parity_pipeline.clk)");
    co_await vlSelfRef.__VtrigSched_h2b3b6d9d__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_crc_parity_pipeline.clk)", 
                                                         "tb_crc_parity_pipeline.sv", 
                                                         106);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_crc_parity_pipeline.sv", 
                                         107);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    if (VL_UNLIKELY(((1U & ((~ ((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_pipeline__DOT__valid_q) 
                                >> 1U)) | (0xa1U != vlSelfRef.tb_crc_parity_pipeline__DOT__u_pipeline__DOT__data_q[1U])))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_crc_parity_pipeline.sv:109: Assertion failed in %m: Pipeline did not deliver its input after two stages\n",3, 'M',vlSymsp->name(),"tb_crc_parity_pipeline", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_crc_parity_pipeline.sv", 109, "", false);
    }
    Vtb_crc_parity_pipeline___024root____VbeforeTrig_h2b3b6c74__0(vlSelf, 
                                                                  "@(negedge tb_crc_parity_pipeline.clk)");
    co_await vlSelfRef.__VtrigSched_h2b3b6c74__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_crc_parity_pipeline.clk)", 
                                                         "tb_crc_parity_pipeline.sv", 
                                                         111);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    vlSelfRef.tb_crc_parity_pipeline__DOT__ready_out = 0U;
    vlSelfRef.tb_crc_parity_pipeline__DOT__pipeline_data_in = 0xb2U;
    vlSelfRef.tb_crc_parity_pipeline__DOT__valid_in = 1U;
    Vtb_crc_parity_pipeline___024root____VbeforeTrig_h2b3b6d9d__0(vlSelf, 
                                                                  "@(posedge tb_crc_parity_pipeline.clk)");
    co_await vlSelfRef.__VtrigSched_h2b3b6d9d__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_crc_parity_pipeline.clk)", 
                                                         "tb_crc_parity_pipeline.sv", 
                                                         115);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    Vtb_crc_parity_pipeline___024root____VbeforeTrig_h2b3b6c74__0(vlSelf, 
                                                                  "@(negedge tb_crc_parity_pipeline.clk)");
    co_await vlSelfRef.__VtrigSched_h2b3b6c74__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_crc_parity_pipeline.clk)", 
                                                         "tb_crc_parity_pipeline.sv", 
                                                         116);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    vlSelfRef.tb_crc_parity_pipeline__DOT__valid_in = 0U;
    Vtb_crc_parity_pipeline___024root____VbeforeTrig_h2b3b6d9d__0(vlSelf, 
                                                                  "@(posedge tb_crc_parity_pipeline.clk)");
    co_await vlSelfRef.__VtrigSched_h2b3b6d9d__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_crc_parity_pipeline.clk)", 
                                                         "tb_crc_parity_pipeline.sv", 
                                                         118);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_crc_parity_pipeline.sv", 
                                         119);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    if (VL_UNLIKELY(((1U & (IData)((((3U != (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_pipeline__DOT__valid_q)) 
                                     | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_30)) 
                                    | (0xa1U != vlSelfRef.tb_crc_parity_pipeline__DOT__u_pipeline__DOT__data_q[1U]))))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_crc_parity_pipeline.sv:121: Assertion failed in %m: Pipeline did not hold output/backpressure when downstream stalled\n",3, 'M',vlSymsp->name(),"tb_crc_parity_pipeline", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_crc_parity_pipeline.sv", 121, "", false);
    }
    Vtb_crc_parity_pipeline___024root____VbeforeTrig_h2b3b6c74__0(vlSelf, 
                                                                  "@(negedge tb_crc_parity_pipeline.clk)");
    co_await vlSelfRef.__VtrigSched_h2b3b6c74__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_crc_parity_pipeline.clk)", 
                                                         "tb_crc_parity_pipeline.sv", 
                                                         123);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    vlSelfRef.tb_crc_parity_pipeline__DOT__pipeline_data_in = 0xc3U;
    vlSelfRef.tb_crc_parity_pipeline__DOT__valid_in = 1U;
    vlSelfRef.tb_crc_parity_pipeline__DOT__ready_out = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_crc_parity_pipeline.sv", 
                                         127);
    if (VL_UNLIKELY(((1U & (~ ((~ (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_pipeline__DOT__valid_q)) 
                               | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_30))))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_crc_parity_pipeline.sv:129: Assertion failed in %m: Pipeline failed to accept data while draining a full stage\n",3, 'M',vlSymsp->name(),"tb_crc_parity_pipeline", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_crc_parity_pipeline.sv", 129, "", false);
    }
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    Vtb_crc_parity_pipeline___024root____VbeforeTrig_h2b3b6d9d__0(vlSelf, 
                                                                  "@(posedge tb_crc_parity_pipeline.clk)");
    co_await vlSelfRef.__VtrigSched_h2b3b6d9d__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_crc_parity_pipeline.clk)", 
                                                         "tb_crc_parity_pipeline.sv", 
                                                         130);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_crc_parity_pipeline.sv", 
                                         131);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    if (VL_UNLIKELY(((1U & ((~ ((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_pipeline__DOT__valid_q) 
                                >> 1U)) | (0xb2U != vlSelfRef.tb_crc_parity_pipeline__DOT__u_pipeline__DOT__data_q[1U])))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_crc_parity_pipeline.sv:133: Assertion failed in %m: Pipeline did not preserve FIFO order under backpressure\n",3, 'M',vlSymsp->name(),"tb_crc_parity_pipeline", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_crc_parity_pipeline.sv", 133, "", false);
    }
    Vtb_crc_parity_pipeline___024root____VbeforeTrig_h2b3b6c74__0(vlSelf, 
                                                                  "@(negedge tb_crc_parity_pipeline.clk)");
    co_await vlSelfRef.__VtrigSched_h2b3b6c74__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(negedge tb_crc_parity_pipeline.clk)", 
                                                         "tb_crc_parity_pipeline.sv", 
                                                         135);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    vlSelfRef.tb_crc_parity_pipeline__DOT__valid_in = 0U;
    Vtb_crc_parity_pipeline___024root____VbeforeTrig_h2b3b6d9d__0(vlSelf, 
                                                                  "@(posedge tb_crc_parity_pipeline.clk)");
    co_await vlSelfRef.__VtrigSched_h2b3b6d9d__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_crc_parity_pipeline.clk)", 
                                                         "tb_crc_parity_pipeline.sv", 
                                                         137);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_crc_parity_pipeline.sv", 
                                         138);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    if (VL_UNLIKELY(((1U & ((~ ((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_pipeline__DOT__valid_q) 
                                >> 1U)) | (0xc3U != vlSelfRef.tb_crc_parity_pipeline__DOT__u_pipeline__DOT__data_q[1U])))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_crc_parity_pipeline.sv:140: Assertion failed in %m: Pipeline lost the final queued item\n",3, 'M',vlSymsp->name(),"tb_crc_parity_pipeline", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_crc_parity_pipeline.sv", 140, "", false);
    }
    Vtb_crc_parity_pipeline___024root____VbeforeTrig_h2b3b6d9d__0(vlSelf, 
                                                                  "@(posedge tb_crc_parity_pipeline.clk)");
    co_await vlSelfRef.__VtrigSched_h2b3b6d9d__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_crc_parity_pipeline.clk)", 
                                                         "tb_crc_parity_pipeline.sv", 
                                                         141);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_crc_parity_pipeline.sv", 
                                         142);
    if (VL_UNLIKELY(((2U & (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_pipeline__DOT__valid_q))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_crc_parity_pipeline.sv:144: Assertion failed in %m: Pipeline valid did not clear after draining\n",3, 'M',vlSymsp->name(),"tb_crc_parity_pipeline", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_crc_parity_pipeline.sv", 144, "", false);
    }
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    VL_WRITEF_NX("PASS: CRC-8 vector, even/odd parity errors, two-stage elastic pipeline\n",0);
    VL_FINISH_MT("tb_crc_parity_pipeline.sv", 147, "");
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    co_return;
}

VlCoroutine Vtb_crc_parity_pipeline___024root___eval_initial__TOP__Vtiming__1(Vtb_crc_parity_pipeline___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root___eval_initial__TOP__Vtiming__1\n"); );
    Vtb_crc_parity_pipeline__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    co_await vlSelfRef.__VdlySched.delay(0x000000000007a120ULL, 
                                         nullptr, "tb_crc_parity_pipeline.sv", 
                                         151);
    VL_WRITEF_NX("[%0t] %%Fatal: tb_crc_parity_pipeline.sv:152: Assertion failed in %m: CRC/parity/pipeline testbench timed out\n",3, 'M',vlSymsp->name(),"tb_crc_parity_pipeline", 'T',-9
                 , '#',64,VL_TIME_UNITED_Q(1000));
    VL_STOP_MT("tb_crc_parity_pipeline.sv", 152, "", false);
    co_return;
}

VlCoroutine Vtb_crc_parity_pipeline___024root___eval_initial__TOP__Vtiming__2(Vtb_crc_parity_pipeline___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root___eval_initial__TOP__Vtiming__2\n"); );
    Vtb_crc_parity_pipeline__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (VL_LIKELY(!vlSymsp->_vm_contextp__->gotFinish())) {
        co_await vlSelfRef.__VdlySched.delay(0x0000000000001388ULL, 
                                             nullptr, 
                                             "tb_crc_parity_pipeline.sv", 
                                             28);
        vlSelfRef.tb_crc_parity_pipeline__DOT__clk 
            = (1U & (~ (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__clk)));
    }
    co_return;
}

bool Vtb_crc_parity_pipeline___024root___trigger_anySet__ico(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root___trigger_anySet__ico\n"); );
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

bool Vtb_crc_parity_pipeline___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root___trigger_anySet__act\n"); );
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

void Vtb_crc_parity_pipeline___024root___act_comb__TOP__0(Vtb_crc_parity_pipeline___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root___act_comb__TOP__0\n"); );
    Vtb_crc_parity_pipeline__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_odd_parity__DOT__error_o 
        = (1U & (~ (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__odd_parity_in)));
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_even_parity__DOT__error_o 
        = vlSelfRef.tb_crc_parity_pipeline__DOT__even_parity_in;
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next 
        = vlSelfRef.tb_crc_parity_pipeline__DOT__crc_state;
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__feedback 
        = (1U & (((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next) 
                  ^ (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__crc_data)) 
                 >> 7U));
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next 
        = (0x000000ffU & ((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next) 
                          << 1U));
    if (vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__feedback) {
        vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next 
            = (7U ^ (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next));
    }
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__feedback 
        = (1U & (((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next) 
                  >> 7U) ^ ((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__crc_data) 
                            >> 6U)));
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next 
        = (0x000000ffU & ((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next) 
                          << 1U));
    if (vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__feedback) {
        vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next 
            = (7U ^ (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next));
    }
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__feedback 
        = (1U & (((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next) 
                  >> 7U) ^ ((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__crc_data) 
                            >> 5U)));
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next 
        = (0x000000ffU & ((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next) 
                          << 1U));
    if (vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__feedback) {
        vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next 
            = (7U ^ (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next));
    }
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__feedback 
        = (1U & (((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next) 
                  >> 7U) ^ ((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__crc_data) 
                            >> 4U)));
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next 
        = (0x000000ffU & ((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next) 
                          << 1U));
    if (vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__feedback) {
        vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next 
            = (7U ^ (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next));
    }
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__feedback 
        = (1U & (((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next) 
                  >> 7U) ^ ((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__crc_data) 
                            >> 3U)));
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next 
        = (0x000000ffU & ((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next) 
                          << 1U));
    if (vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__feedback) {
        vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next 
            = (7U ^ (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next));
    }
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__feedback 
        = (1U & (((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next) 
                  >> 7U) ^ ((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__crc_data) 
                            >> 2U)));
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next 
        = (0x000000ffU & ((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next) 
                          << 1U));
    if (vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__feedback) {
        vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next 
            = (7U ^ (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next));
    }
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__feedback 
        = (1U & (((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next) 
                  >> 7U) ^ ((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__crc_data) 
                            >> 1U)));
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next 
        = (0x000000ffU & ((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next) 
                          << 1U));
    if (vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__feedback) {
        vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next 
            = (7U ^ (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next));
    }
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__feedback 
        = (1U & (((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next) 
                  >> 7U) ^ (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__crc_data)));
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next 
        = (0x000000ffU & ((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next) 
                          << 1U));
    if (vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__feedback) {
        vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next 
            = (7U ^ (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next));
    }
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_30 = (1U 
                                                 & ((~ 
                                                     ((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_pipeline__DOT__valid_q) 
                                                      >> 1U)) 
                                                    | (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__ready_out)));
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_pipeline__DOT__stage_ready 
        = (((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__ready_out) 
            << 2U) | (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_30) 
                       << 1U) | (1U & ((~ (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_pipeline__DOT__valid_q)) 
                                       | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_30)))));
}

void Vtb_crc_parity_pipeline___024root___nba_comb__TOP__0(Vtb_crc_parity_pipeline___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root___nba_comb__TOP__0\n"); );
    Vtb_crc_parity_pipeline__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_odd_parity__DOT__error_o 
        = (1U & (~ (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__odd_parity_in)));
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_even_parity__DOT__error_o 
        = vlSelfRef.tb_crc_parity_pipeline__DOT__even_parity_in;
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next 
        = vlSelfRef.tb_crc_parity_pipeline__DOT__crc_state;
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__feedback 
        = (1U & (((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next) 
                  ^ (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__crc_data)) 
                 >> 7U));
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next 
        = (0x000000ffU & ((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next) 
                          << 1U));
    if (vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__feedback) {
        vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next 
            = (7U ^ (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next));
    }
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__feedback 
        = (1U & (((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next) 
                  >> 7U) ^ ((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__crc_data) 
                            >> 6U)));
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next 
        = (0x000000ffU & ((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next) 
                          << 1U));
    if (vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__feedback) {
        vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next 
            = (7U ^ (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next));
    }
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__feedback 
        = (1U & (((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next) 
                  >> 7U) ^ ((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__crc_data) 
                            >> 5U)));
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next 
        = (0x000000ffU & ((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next) 
                          << 1U));
    if (vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__feedback) {
        vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next 
            = (7U ^ (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next));
    }
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__feedback 
        = (1U & (((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next) 
                  >> 7U) ^ ((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__crc_data) 
                            >> 4U)));
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next 
        = (0x000000ffU & ((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next) 
                          << 1U));
    if (vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__feedback) {
        vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next 
            = (7U ^ (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next));
    }
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__feedback 
        = (1U & (((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next) 
                  >> 7U) ^ ((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__crc_data) 
                            >> 3U)));
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next 
        = (0x000000ffU & ((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next) 
                          << 1U));
    if (vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__feedback) {
        vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next 
            = (7U ^ (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next));
    }
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__feedback 
        = (1U & (((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next) 
                  >> 7U) ^ ((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__crc_data) 
                            >> 2U)));
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next 
        = (0x000000ffU & ((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next) 
                          << 1U));
    if (vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__feedback) {
        vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next 
            = (7U ^ (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next));
    }
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__feedback 
        = (1U & (((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next) 
                  >> 7U) ^ ((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__crc_data) 
                            >> 1U)));
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next 
        = (0x000000ffU & ((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next) 
                          << 1U));
    if (vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__feedback) {
        vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next 
            = (7U ^ (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next));
    }
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__feedback 
        = (1U & (((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next) 
                  >> 7U) ^ (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__crc_data)));
    vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next 
        = (0x000000ffU & ((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next) 
                          << 1U));
    if (vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__feedback) {
        vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next 
            = (7U ^ (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next));
    }
}

void Vtb_crc_parity_pipeline___024root___timing_ready(Vtb_crc_parity_pipeline___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root___timing_ready\n"); );
    Vtb_crc_parity_pipeline__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((2ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VtrigSched_h2b3b6d9d__0.ready("@(posedge tb_crc_parity_pipeline.clk)");
    }
    if ((8ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VtrigSched_h2b3b6c74__0.ready("@(negedge tb_crc_parity_pipeline.clk)");
    }
}

void Vtb_crc_parity_pipeline___024root___timing_resume(Vtb_crc_parity_pipeline___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root___timing_resume\n"); );
    Vtb_crc_parity_pipeline__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VtrigSched_h2b3b6d9d__0.moveToResumeQueue(
                                                          "@(posedge tb_crc_parity_pipeline.clk)");
    vlSelfRef.__VtrigSched_h2b3b6c74__0.moveToResumeQueue(
                                                          "@(negedge tb_crc_parity_pipeline.clk)");
    vlSelfRef.__VtrigSched_h2b3b6d9d__0.resume("@(posedge tb_crc_parity_pipeline.clk)");
    vlSelfRef.__VtrigSched_h2b3b6c74__0.resume("@(negedge tb_crc_parity_pipeline.clk)");
    if ((4ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VdlySched.resume();
    }
}

void Vtb_crc_parity_pipeline___024root___trigger_orInto__act_vec_vec(VlUnpacked<QData/*63:0*/, 1> &out, const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root___trigger_orInto__act_vec_vec\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = (out[n] | in[n]);
        n = ((IData)(1U) + n);
    } while ((0U >= n));
}

void Vtb_crc_parity_pipeline___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 1> &out) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root___trigger_clear__act\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = 0ULL;
        n = ((IData)(1U) + n);
    } while ((1U > n));
}

void Vtb_crc_parity_pipeline___024root____VbeforeTrig_h2b3b6d9d__0(Vtb_crc_parity_pipeline___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root____VbeforeTrig_h2b3b6d9d__0\n"); );
    Vtb_crc_parity_pipeline__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 1> __VTmp;
    // Body
    __VTmp[0U] = (QData)((IData)(((((~ (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__clk)) 
                                    & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_crc_parity_pipeline__DOT__clk__0)) 
                                   << 3U) | (((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__clk) 
                                              & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_crc_parity_pipeline__DOT__clk__0))) 
                                             << 1U))));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_crc_parity_pipeline__DOT__clk__0 
        = vlSelfRef.tb_crc_parity_pipeline__DOT__clk;
    if ((2ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_h2b3b6d9d__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h2b3b6d9d__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h2b3b6d9d__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h2b3b6d9d__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h2b3b6d9d__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h2b3b6d9d__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h2b3b6d9d__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h2b3b6d9d__0.ready(__VeventDescription);
    }
    if ((8ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_h2b3b6c74__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h2b3b6c74__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h2b3b6c74__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h2b3b6c74__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h2b3b6c74__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h2b3b6c74__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
}

void Vtb_crc_parity_pipeline___024root____VbeforeTrig_h2b3b6c74__0(Vtb_crc_parity_pipeline___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root____VbeforeTrig_h2b3b6c74__0\n"); );
    Vtb_crc_parity_pipeline__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 1> __VTmp;
    // Body
    __VTmp[0U] = (QData)((IData)(((((~ (IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__clk)) 
                                    & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_crc_parity_pipeline__DOT__clk__0)) 
                                   << 3U) | (((IData)(vlSelfRef.tb_crc_parity_pipeline__DOT__clk) 
                                              & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_crc_parity_pipeline__DOT__clk__0))) 
                                             << 1U))));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_crc_parity_pipeline__DOT__clk__0 
        = vlSelfRef.tb_crc_parity_pipeline__DOT__clk;
    if ((2ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_h2b3b6d9d__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h2b3b6d9d__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h2b3b6d9d__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h2b3b6d9d__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h2b3b6d9d__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h2b3b6d9d__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h2b3b6d9d__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h2b3b6d9d__0.ready(__VeventDescription);
    }
    if ((8ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_h2b3b6c74__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h2b3b6c74__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h2b3b6c74__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h2b3b6c74__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h2b3b6c74__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h2b3b6c74__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
}

#ifdef VL_DEBUG
void Vtb_crc_parity_pipeline___024root___eval_debug_assertions(Vtb_crc_parity_pipeline___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_crc_parity_pipeline___024root___eval_debug_assertions\n"); );
    Vtb_crc_parity_pipeline__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
