// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_apb_extra.h for the primary calling header

#include "Vtb_apb_extra__pch.h"

VlCoroutine Vtb_apb_extra___024root___eval_initial__TOP__Vtiming__0(Vtb_apb_extra___024root* vlSelf);
VlCoroutine Vtb_apb_extra___024root___eval_initial__TOP__Vtiming__1(Vtb_apb_extra___024root* vlSelf);

void Vtb_apb_extra___024root___eval_initial(Vtb_apb_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root___eval_initial\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_apb_extra___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    Vtb_apb_extra___024root___eval_initial__TOP__Vtiming__1(vlSelf);
}

void Vtb_apb_extra___024root___eval_sample(Vtb_apb_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root___eval_sample\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_apb_extra___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

bool Vtb_apb_extra___024root___eval_ico(Vtb_apb_extra___024root* vlSelf, CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root___eval_ico\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VicoTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VicoTriggered[0U]) 
                                     | (IData)((IData)(firstIteration)));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_apb_extra___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
    }
#endif
    return (0U);
}

void Vtb_apb_extra___024root___timing_ready(Vtb_apb_extra___024root* vlSelf);
void Vtb_apb_extra___024root___trigger_orInto__act_vec_vec(VlUnpacked<QData/*63:0*/, 1> &out, const VlUnpacked<QData/*63:0*/, 1> &in);
#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_apb_extra___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG
bool Vtb_apb_extra___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in);
void Vtb_apb_extra___024root___timing_resume(Vtb_apb_extra___024root* vlSelf);
void Vtb_apb_extra___024root___act_comb__TOP__0(Vtb_apb_extra___024root* vlSelf);

bool Vtb_apb_extra___024root___eval_act(Vtb_apb_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root___eval_act\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VactExecute;
    // Body
    {
        // Inlined CFunc: _eval_triggers_vec__act
        vlSelfRef.__VactTriggered[0U] = (QData)((IData)(
                                                        ((vlSelfRef.__VdlySched.awaitingCurrentTime() 
                                                          << 2U) 
                                                         | ((((~ (IData)(vlSelfRef.tb_apb_extra__DOT__reset_n)) 
                                                              & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_apb_extra__DOT__reset_n__0)) 
                                                             << 1U) 
                                                            | ((IData)(vlSelfRef.tb_apb_extra__DOT__clk) 
                                                               & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_apb_extra__DOT__clk__0)))))));
        vlSelfRef.__Vtrigprevexpr___TOP__tb_apb_extra__DOT__clk__0 
            = vlSelfRef.tb_apb_extra__DOT__clk;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_apb_extra__DOT__reset_n__0 
            = vlSelfRef.tb_apb_extra__DOT__reset_n;
    }
    Vtb_apb_extra___024root___timing_ready(vlSelf);
    Vtb_apb_extra___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VactTriggered, vlSelfRef.__VactTriggeredAcc);
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_apb_extra___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
    }
#endif
    Vtb_apb_extra___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VnbaTriggered, vlSelfRef.__VactTriggered);
    __VactExecute = Vtb_apb_extra___024root___trigger_anySet__act(vlSelfRef.__VactTriggered);
    if (__VactExecute) {
        vlSelfRef.__VactTriggeredAcc.fill(0ULL);
        Vtb_apb_extra___024root___timing_resume(vlSelf);
        {
            // Inlined CFunc: _eval_body__act
            if ((5ULL & vlSelfRef.__VactTriggered[0U])) {
                Vtb_apb_extra___024root___act_comb__TOP__0(vlSelf);
                vlSelfRef.__Vm_traceActivity[1U] = 1U;
            }
        }
    }
    return (__VactExecute);
}

bool Vtb_apb_extra___024root___eval_inact(Vtb_apb_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root___eval_inact\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VinactExecute;
    // Body
    __VinactExecute = vlSelfRef.__VdlySched.awaitingZeroDelay();
    if (__VinactExecute) {
        VL_FATAL_MT("tb_apb_extra.sv", 3, "", "ZERODLY: Design Verilated with '--no-sched-zero-delay', but #0 delay executed at runtime");
    }
    return (__VinactExecute);
}

void Vtb_apb_extra___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 1> &out);

bool Vtb_apb_extra___024root___eval_nba(Vtb_apb_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root___eval_nba\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = Vtb_apb_extra___024root___trigger_anySet__act(vlSelfRef.__VnbaTriggered);
    if (__VnbaExecute) {
        {
            // Inlined CFunc: _eval_body__nba
            if ((3ULL & vlSelfRef.__VnbaTriggered[0U])) {
                {
                    // Inlined CFunc: _nba_sequent__TOP__0
                    vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__rr_ptr_q 
                        = ((IData)(vlSelfRef.tb_apb_extra__DOT__reset_n) 
                           && (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__rr_ptr_d));
                }
            }
            if ((7ULL & vlSelfRef.__VnbaTriggered[0U])) {
                Vtb_apb_extra___024root___act_comb__TOP__0(vlSelf);
                vlSelfRef.__Vm_traceActivity[2U] = 1U;
            }
        }
        Vtb_apb_extra___024root___trigger_clear__act(vlSelfRef.__VnbaTriggered);
    }
    return (__VnbaExecute);
}

bool Vtb_apb_extra___024root___eval_obs(Vtb_apb_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root___eval_obs\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vtb_apb_extra___024root___eval_react(Vtb_apb_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root___eval_react\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

void Vtb_apb_extra___024root___eval_postponed(Vtb_apb_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root___eval_postponed\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

void Vtb_apb_extra___024root____VbeforeTrig_h8e4e1fcb__0(Vtb_apb_extra___024root* vlSelf, const char* __VeventDescription);

VlCoroutine Vtb_apb_extra___024root___eval_initial__TOP__Vtiming__0(Vtb_apb_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root___eval_initial__TOP__Vtiming__0\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ tb_apb_extra__DOT__unnamedblk1_1__DOT____Vrepeat0;
    tb_apb_extra__DOT__unnamedblk1_1__DOT____Vrepeat0 = 0;
    IData/*31:0*/ tb_apb_extra__DOT__unnamedblk1_2__DOT____Vrepeat1;
    tb_apb_extra__DOT__unnamedblk1_2__DOT____Vrepeat1 = 0;
    // Body
    vlSymsp->_vm_contextp__->dumpfile("wave.vcd"s);
    vlSymsp->_traceDumpOpen();
    vlSelfRef.tb_apb_extra__DOT__master_addr = (0x00000120U 
                                                | (0x00fff000U 
                                                   & vlSelfRef.tb_apb_extra__DOT__master_addr));
    vlSelfRef.tb_apb_extra__DOT__master_wdata = (0x000000001234abcdULL 
                                                 | (0xffffffff00000000ULL 
                                                    & vlSelfRef.tb_apb_extra__DOT__master_wdata));
    vlSelfRef.tb_apb_extra__DOT__master_write = (1U 
                                                 | (IData)(vlSelfRef.tb_apb_extra__DOT__master_write));
    vlSelfRef.tb_apb_extra__DOT__master_valid = (1U 
                                                 | (IData)(vlSelfRef.tb_apb_extra__DOT__master_valid));
    tb_apb_extra__DOT__unnamedblk1_1__DOT____Vrepeat0 = 2U;
    while (VL_LTS_III(32, 0U, tb_apb_extra__DOT__unnamedblk1_1__DOT____Vrepeat0)) {
        Vtb_apb_extra___024root____VbeforeTrig_h8e4e1fcb__0(vlSelf, 
                                                            "@(posedge tb_apb_extra.clk)");
        co_await vlSelfRef.__VtrigSched_h8e4e1fcb__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_apb_extra.clk)", 
                                                             "tb_apb_extra.sv", 
                                                             55);
        tb_apb_extra__DOT__unnamedblk1_1__DOT____Vrepeat0 
            = (tb_apb_extra__DOT__unnamedblk1_1__DOT____Vrepeat0 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_apb_extra.sv", 
                                         56);
    vlSelfRef.tb_apb_extra__DOT__reset_n = 1U;
    tb_apb_extra__DOT__unnamedblk1_2__DOT____Vrepeat1 = 2U;
    while (VL_LTS_III(32, 0U, tb_apb_extra__DOT__unnamedblk1_2__DOT____Vrepeat1)) {
        Vtb_apb_extra___024root____VbeforeTrig_h8e4e1fcb__0(vlSelf, 
                                                            "@(posedge tb_apb_extra.clk)");
        co_await vlSelfRef.__VtrigSched_h8e4e1fcb__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge tb_apb_extra.clk)", 
                                                             "tb_apb_extra.sv", 
                                                             58);
        tb_apb_extra__DOT__unnamedblk1_2__DOT____Vrepeat1 
            = (tb_apb_extra__DOT__unnamedblk1_2__DOT____Vrepeat1 
               - (IData)(1U));
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_apb_extra.sv", 
                                         59);
    if (VL_UNLIKELY(((1U & (~ (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__master_grant_valid)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_apb_extra.sv:61: Assertion failed in %m: APB interconnect did not route a valid master request\n",3, 'M',vlSymsp->name(),"tb_apb_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_apb_extra.sv", 61, "", false);
    }
    if (VL_UNLIKELY(((((IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__slave_addr_offset) 
                       != (0x00000fffU & vlSelfRef.tb_apb_extra__DOT__master_addr)) 
                      | (vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__pwdata_s[0U] 
                         != (IData)(vlSelfRef.tb_apb_extra__DOT__master_wdata)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_apb_extra.sv:63: Assertion failed in %m: APB interconnect did not forward address/data to slave zero\n",3, 'M',vlSymsp->name(),"tb_apb_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_apb_extra.sv", 63, "", false);
    }
    if (VL_UNLIKELY(((1U & (~ (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__arbiter_grant)))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_apb_extra.sv:65: Assertion failed in %m: APB interconnect did not return ready to granted master\n",3, 'M',vlSymsp->name(),"tb_apb_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_apb_extra.sv", 65, "", false);
    }
    VL_WRITEF_NX("PASS: tb_apb_extra (APB request routing and ready response)\n",0);
    VL_FINISH_MT("tb_apb_extra.sv", 68, "");
    co_return;
}

VlCoroutine Vtb_apb_extra___024root___eval_initial__TOP__Vtiming__1(Vtb_apb_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root___eval_initial__TOP__Vtiming__1\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (VL_LIKELY(!vlSymsp->_vm_contextp__->gotFinish())) {
        co_await vlSelfRef.__VdlySched.delay(0x0000000000001388ULL, 
                                             nullptr, 
                                             "tb_apb_extra.sv", 
                                             22);
        vlSelfRef.tb_apb_extra__DOT__clk = (1U & (~ (IData)(vlSelfRef.tb_apb_extra__DOT__clk)));
    }
    co_return;
}

bool Vtb_apb_extra___024root___trigger_anySet__ico(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root___trigger_anySet__ico\n"); );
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

bool Vtb_apb_extra___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root___trigger_anySet__act\n"); );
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

void Vtb_apb_extra___024root___act_comb__TOP__0(Vtb_apb_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root___act_comb__TOP__0\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__gen_round_robin__DOT__rotated_req 
        = ((2U & (((IData)(vlSelfRef.tb_apb_extra__DOT__master_valid) 
                   >> (1U & ((IData)(1U) + (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__rr_ptr_q)))) 
                  << 1U)) | (1U & ((IData)(vlSelfRef.tb_apb_extra__DOT__master_valid) 
                                   >> (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__rr_ptr_q))));
    vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__gen_round_robin__DOT__rotated_grant = 0U;
    vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__master_grant_valid = 0U;
    if ((1U & (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__gen_round_robin__DOT__rotated_req))) {
        vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__gen_round_robin__DOT__rotated_grant 
            = (1U | (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__gen_round_robin__DOT__rotated_grant));
        vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__master_grant_valid = 1U;
    }
    if ((IData)((((IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__gen_round_robin__DOT__rotated_req) 
                  >> 1U) & (~ (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__master_grant_valid))))) {
        vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__gen_round_robin__DOT__rotated_grant 
            = (2U | (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__gen_round_robin__DOT__rotated_grant));
        vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__master_grant_valid = 1U;
    }
    vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__arbiter_grant 
        = (((~ ((IData)(1U) << (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__rr_ptr_q))) 
            & (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__arbiter_grant)) 
           | (3U & ((1U & (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__gen_round_robin__DOT__rotated_grant)) 
                    << (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__rr_ptr_q))));
    vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__arbiter_grant 
        = (((~ ((IData)(1U) << (1U & ((IData)(1U) + (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__rr_ptr_q))))) 
            & (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__arbiter_grant)) 
           | (3U & ((1U & ((IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__gen_round_robin__DOT__rotated_grant) 
                           >> 1U)) << (1U & ((IData)(1U) 
                                             + (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__rr_ptr_q))))));
    if (vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__master_grant_valid) {
        if ((1U & (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__arbiter_grant))) {
            vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__rr_ptr_d = 1U;
        }
        if ((2U & (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__arbiter_grant))) {
            vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__rr_ptr_d = 0U;
        }
    } else {
        vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__rr_ptr_d 
            = vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__rr_ptr_q;
    }
    vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master 
        = (IData)((2U == (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__arbiter_grant)));
    vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__pwdata_s[0U] 
        = (IData)((vlSelfRef.tb_apb_extra__DOT__master_wdata 
                   >> ((IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master) 
                       << 5U)));
    vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__pwdata_s[1U] 
        = (IData)((vlSelfRef.tb_apb_extra__DOT__master_wdata 
                   >> ((IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master) 
                       << 5U)));
    vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__pwdata_s[2U] 
        = (IData)((vlSelfRef.tb_apb_extra__DOT__master_wdata 
                   >> ((IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master) 
                       << 5U)));
    vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__pwdata_s[3U] 
        = (IData)((vlSelfRef.tb_apb_extra__DOT__master_wdata 
                   >> ((IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master) 
                       << 5U)));
    vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__slave_addr_offset 
        = ((0x17U >= (0x0000001fU & ((IData)(0x0000000cU) 
                                     * (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master))))
            ? (0x00000fffU & (vlSelfRef.tb_apb_extra__DOT__master_addr 
                              >> (0x0000001fU & ((IData)(0x0000000cU) 
                                                 * (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master)))))
            : 0U);
}

void Vtb_apb_extra___024root___timing_ready(Vtb_apb_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root___timing_ready\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VtrigSched_h8e4e1fcb__0.ready("@(posedge tb_apb_extra.clk)");
    }
}

void Vtb_apb_extra___024root___timing_resume(Vtb_apb_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root___timing_resume\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VtrigSched_h8e4e1fcb__0.moveToResumeQueue(
                                                          "@(posedge tb_apb_extra.clk)");
    vlSelfRef.__VtrigSched_h8e4e1fcb__0.resume("@(posedge tb_apb_extra.clk)");
    if ((4ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VdlySched.resume();
    }
}

void Vtb_apb_extra___024root___trigger_orInto__act_vec_vec(VlUnpacked<QData/*63:0*/, 1> &out, const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root___trigger_orInto__act_vec_vec\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = (out[n] | in[n]);
        n = ((IData)(1U) + n);
    } while ((0U >= n));
}

void Vtb_apb_extra___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 1> &out) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root___trigger_clear__act\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = 0ULL;
        n = ((IData)(1U) + n);
    } while ((1U > n));
}

void Vtb_apb_extra___024root____VbeforeTrig_h8e4e1fcb__0(Vtb_apb_extra___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root____VbeforeTrig_h8e4e1fcb__0\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 1> __VTmp;
    // Body
    __VTmp[0U] = (QData)((IData)(((IData)(vlSelfRef.tb_apb_extra__DOT__clk) 
                                  & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_apb_extra__DOT__clk__0)))));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_apb_extra__DOT__clk__0 
        = vlSelfRef.tb_apb_extra__DOT__clk;
    if ((1ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_h8e4e1fcb__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_h8e4e1fcb__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
}

#ifdef VL_DEBUG
void Vtb_apb_extra___024root___eval_debug_assertions(Vtb_apb_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root___eval_debug_assertions\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
