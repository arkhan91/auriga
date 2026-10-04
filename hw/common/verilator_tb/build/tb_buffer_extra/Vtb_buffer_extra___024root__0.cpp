// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_buffer_extra.h for the primary calling header

#include "Vtb_buffer_extra__pch.h"

VlCoroutine Vtb_buffer_extra___024root___eval_initial__TOP__Vtiming__0(Vtb_buffer_extra___024root* vlSelf);
VlCoroutine Vtb_buffer_extra___024root___eval_initial__TOP__Vtiming__1(Vtb_buffer_extra___024root* vlSelf);

void Vtb_buffer_extra___024root___eval_initial(Vtb_buffer_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root___eval_initial\n"); );
    Vtb_buffer_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_buffer_extra___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    vlSelfRef.__Vm_traceActivity[2U] = 1U;
    Vtb_buffer_extra___024root___eval_initial__TOP__Vtiming__1(vlSelf);
}

void Vtb_buffer_extra___024root___eval_sample(Vtb_buffer_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root___eval_sample\n"); );
    Vtb_buffer_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_buffer_extra___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

bool Vtb_buffer_extra___024root___eval_ico(Vtb_buffer_extra___024root* vlSelf, CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root___eval_ico\n"); );
    Vtb_buffer_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VicoTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VicoTriggered[0U]) 
                                     | (IData)((IData)(firstIteration)));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_buffer_extra___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
    }
#endif
    return (0U);
}

void Vtb_buffer_extra___024root___timing_ready(Vtb_buffer_extra___024root* vlSelf);
void Vtb_buffer_extra___024root___trigger_orInto__act_vec_vec(VlUnpacked<QData/*63:0*/, 1> &out, const VlUnpacked<QData/*63:0*/, 1> &in);
#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_buffer_extra___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG
bool Vtb_buffer_extra___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in);
void Vtb_buffer_extra___024root___timing_resume(Vtb_buffer_extra___024root* vlSelf);
void Vtb_buffer_extra___024root___act_comb__TOP__0(Vtb_buffer_extra___024root* vlSelf);

bool Vtb_buffer_extra___024root___eval_act(Vtb_buffer_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root___eval_act\n"); );
    Vtb_buffer_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VactExecute;
    // Body
    {
        // Inlined CFunc: _eval_triggers_vec__act
        vlSelfRef.__VactTriggered[0U] = (QData)((IData)(
                                                        ((vlSelfRef.__VdlySched.awaitingCurrentTime() 
                                                          << 2U) 
                                                         | ((((IData)(vlSelfRef.tb_buffer_extra__DOT__clk) 
                                                              & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_buffer_extra__DOT__clk__0))) 
                                                             << 1U) 
                                                            | ((~ (IData)(vlSelfRef.tb_buffer_extra__DOT__arst_n)) 
                                                               & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_buffer_extra__DOT__arst_n__0))))));
        vlSelfRef.__Vtrigprevexpr___TOP__tb_buffer_extra__DOT__arst_n__0 
            = vlSelfRef.tb_buffer_extra__DOT__arst_n;
        vlSelfRef.__Vtrigprevexpr___TOP__tb_buffer_extra__DOT__clk__0 
            = vlSelfRef.tb_buffer_extra__DOT__clk;
    }
    Vtb_buffer_extra___024root___timing_ready(vlSelf);
    Vtb_buffer_extra___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VactTriggered, vlSelfRef.__VactTriggeredAcc);
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_buffer_extra___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
    }
#endif
    Vtb_buffer_extra___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VnbaTriggered, vlSelfRef.__VactTriggered);
    __VactExecute = Vtb_buffer_extra___024root___trigger_anySet__act(vlSelfRef.__VactTriggered);
    if (__VactExecute) {
        vlSelfRef.__VactTriggeredAcc.fill(0ULL);
        Vtb_buffer_extra___024root___timing_resume(vlSelf);
        {
            // Inlined CFunc: _eval_body__act
            if ((6ULL & vlSelfRef.__VactTriggered[0U])) {
                Vtb_buffer_extra___024root___act_comb__TOP__0(vlSelf);
                vlSelfRef.__Vm_traceActivity[4U] = 1U;
            }
        }
    }
    return (__VactExecute);
}

bool Vtb_buffer_extra___024root___eval_inact(Vtb_buffer_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root___eval_inact\n"); );
    Vtb_buffer_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VinactExecute;
    // Body
    __VinactExecute = vlSelfRef.__VdlySched.awaitingZeroDelay();
    if (__VinactExecute) {
        VL_FATAL_MT("tb_buffer_extra.sv", 3, "", "ZERODLY: Design Verilated with '--no-sched-zero-delay', but #0 delay executed at runtime");
    }
    return (__VinactExecute);
}

void Vtb_buffer_extra___024root___eval_body__nba(Vtb_buffer_extra___024root* vlSelf);
void Vtb_buffer_extra___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 1> &out);

bool Vtb_buffer_extra___024root___eval_nba(Vtb_buffer_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root___eval_nba\n"); );
    Vtb_buffer_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = Vtb_buffer_extra___024root___trigger_anySet__act(vlSelfRef.__VnbaTriggered);
    if (__VnbaExecute) {
        Vtb_buffer_extra___024root___eval_body__nba(vlSelf);
        Vtb_buffer_extra___024root___trigger_clear__act(vlSelfRef.__VnbaTriggered);
    }
    return (__VnbaExecute);
}

bool Vtb_buffer_extra___024root___eval_obs(Vtb_buffer_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root___eval_obs\n"); );
    Vtb_buffer_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vtb_buffer_extra___024root___eval_react(Vtb_buffer_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root___eval_react\n"); );
    Vtb_buffer_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

void Vtb_buffer_extra___024root___eval_postponed(Vtb_buffer_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root___eval_postponed\n"); );
    Vtb_buffer_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

void Vtb_buffer_extra___024root____VbeforeTrig_hd2e5038f__0(Vtb_buffer_extra___024root* vlSelf, const char* __VeventDescription);
extern const VlUnpacked<CData/*1:0*/, 16> Vtb_buffer_extra__ConstPool__TABLE_1;

VlCoroutine Vtb_buffer_extra___024root___eval_initial__TOP__Vtiming__0(Vtb_buffer_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root___eval_initial__TOP__Vtiming__0\n"); );
    Vtb_buffer_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSymsp->_vm_contextp__->dumpfile("wave.vcd"s);
    vlSymsp->_traceDumpOpen();
    vlSelfRef.tb_buffer_extra__DOT__mux_inputs = 0x44332211U;
    vlSelfRef.tb_buffer_extra__DOT__mux_select = 2U;
    vlSelfRef.tb_buffer_extra__DOT__demux_input = 0xa5U;
    vlSelfRef.tb_buffer_extra__DOT__demux_select = 1U;
    vlSelfRef.tb_buffer_extra__DOT__input_valid = (4U 
                                                   | (IData)(vlSelfRef.tb_buffer_extra__DOT__input_valid));
    vlSelfRef.tb_buffer_extra__DOT__input_data = (0x00c30000U 
                                                  | (0xff00ffffU 
                                                     & vlSelfRef.tb_buffer_extra__DOT__input_data));
    vlSelfRef.tb_buffer_extra__DOT__output_ready = 1U;
    vlSelfRef.tb_buffer_extra__DOT__arst_n = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_buffer_extra.sv", 
                                         92);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    Vtb_buffer_extra___024root____VbeforeTrig_hd2e5038f__0(vlSelf, 
                                                           "@(posedge tb_buffer_extra.clk)");
    co_await vlSelfRef.__VtrigSched_hd2e5038f__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_buffer_extra.clk)", 
                                                         "tb_buffer_extra.sv", 
                                                         72);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_buffer_extra.sv", 
                                         73);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    Vtb_buffer_extra___024root____VbeforeTrig_hd2e5038f__0(vlSelf, 
                                                           "@(posedge tb_buffer_extra.clk)");
    co_await vlSelfRef.__VtrigSched_hd2e5038f__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_buffer_extra.clk)", 
                                                         "tb_buffer_extra.sv", 
                                                         72);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_buffer_extra.sv", 
                                         73);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    if (VL_UNLIKELY(((0x33U != vlSelfRef.tb_buffer_extra__DOT__u_mux_pipe__DOT__gen_pipe__DOT__pipe_q[1U])))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_buffer_extra.sv:96: Assertion failed in %m: mux_pipe selected incorrect data\n",3, 'M',vlSymsp->name(),"tb_buffer_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_buffer_extra.sv", 96, "", false);
    }
    Vtb_buffer_extra___024root____VbeforeTrig_hd2e5038f__0(vlSelf, 
                                                           "@(posedge tb_buffer_extra.clk)");
    co_await vlSelfRef.__VtrigSched_hd2e5038f__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_buffer_extra.clk)", 
                                                         "tb_buffer_extra.sv", 
                                                         72);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_buffer_extra.sv", 
                                         73);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    if (VL_UNLIKELY((((2U != vlSelfRef.tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_valid_q[1U]) 
                      | (0xa5U != (0x000000ffU & (vlSelfRef.tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_data_q[1U] 
                                                  >> 8U))))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_buffer_extra.sv:99: Assertion failed in %m: demux_pipe selected incorrect output\n",3, 'M',vlSymsp->name(),"tb_buffer_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_buffer_extra.sv", 99, "", false);
    }
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_buffer_extra.sv", 
                                         101);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    if (VL_UNLIKELY(((1U & ((((~ (IData)(vlSelfRef.tb_buffer_extra__DOT__output_valid)) 
                              | (0xc3U != (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__data_o))) 
                             | (2U != Vtb_buffer_extra__ConstPool__TABLE_1
                                [vlSelfRef.tb_buffer_extra__DOT__input_valid])) 
                            | (4U != (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__ready_o))))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_buffer_extra.sv:104: Assertion failed in %m: mux_controller failed to route the valid ready input\n",3, 'M',vlSymsp->name(),"tb_buffer_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_buffer_extra.sv", 104, "", false);
    }
    vlSelfRef.tb_buffer_extra__DOT__write_address = 6U;
    vlSelfRef.tb_buffer_extra__DOT__write_data = 0x5aU;
    vlSelfRef.tb_buffer_extra__DOT__write_enable = 1U;
    Vtb_buffer_extra___024root____VbeforeTrig_hd2e5038f__0(vlSelf, 
                                                           "@(posedge tb_buffer_extra.clk)");
    co_await vlSelfRef.__VtrigSched_hd2e5038f__0.trigger(0U, 
                                                         nullptr, 
                                                         "@(posedge tb_buffer_extra.clk)", 
                                                         "tb_buffer_extra.sv", 
                                                         72);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_buffer_extra.sv", 
                                         73);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    vlSelfRef.tb_buffer_extra__DOT__write_enable = 0U;
    vlSelfRef.tb_buffer_extra__DOT__read_address = 6U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_buffer_extra.sv", 
                                         112);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    if (VL_UNLIKELY(((0x5aU != vlSelfRef.tb_buffer_extra__DOT__u_instruction_buffer__DOT__ram_q
                      [vlSelfRef.tb_buffer_extra__DOT__read_address])))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_buffer_extra.sv:114: Assertion failed in %m: instruction_buffer readback mismatch: got %h\n",4, 'M',vlSymsp->name(),"tb_buffer_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000)
                     , '#',8,vlSelfRef.tb_buffer_extra__DOT__u_instruction_buffer__DOT__ram_q
                     [vlSelfRef.tb_buffer_extra__DOT__read_address]);
        VL_STOP_MT("tb_buffer_extra.sv", 114, "", false);
    }
    vlSelfRef.tb_buffer_extra__DOT__arst_n = 0U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_buffer_extra.sv", 
                                         117);
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    if (VL_UNLIKELY((((0U != vlSelfRef.tb_buffer_extra__DOT__u_mux_pipe__DOT__gen_pipe__DOT__pipe_q[1U]) 
                      | (0U != vlSelfRef.tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_valid_q[1U]))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_buffer_extra.sv:119: Assertion failed in %m: Pipelined mux/demux reset failed\n",3, 'M',vlSymsp->name(),"tb_buffer_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_buffer_extra.sv", 119, "", false);
    }
    VL_WRITEF_NX("PASS: tb_buffer_extra (mux_pipe, demux_pipe, mux_controller, instruction_buffer)\n",0);
    VL_FINISH_MT("tb_buffer_extra.sv", 122, "");
    vlSelfRef.__Vm_traceActivity[3U] = 1U;
    co_return;
}

VlCoroutine Vtb_buffer_extra___024root___eval_initial__TOP__Vtiming__1(Vtb_buffer_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root___eval_initial__TOP__Vtiming__1\n"); );
    Vtb_buffer_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (VL_LIKELY(!vlSymsp->_vm_contextp__->gotFinish())) {
        co_await vlSelfRef.__VdlySched.delay(0x0000000000001388ULL, 
                                             nullptr, 
                                             "tb_buffer_extra.sv", 
                                             29);
        vlSelfRef.tb_buffer_extra__DOT__clk = (1U & 
                                               (~ (IData)(vlSelfRef.tb_buffer_extra__DOT__clk)));
    }
    co_return;
}

bool Vtb_buffer_extra___024root___trigger_anySet__ico(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root___trigger_anySet__ico\n"); );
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

bool Vtb_buffer_extra___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root___trigger_anySet__act\n"); );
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

extern const VlUnpacked<CData/*1:0*/, 128> Vtb_buffer_extra__ConstPool__TABLE_3;
extern const VlUnpacked<CData/*1:0*/, 128> Vtb_buffer_extra__ConstPool__TABLE_4;

void Vtb_buffer_extra___024root___act_comb__TOP__0(Vtb_buffer_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root___act_comb__TOP__0\n"); );
    Vtb_buffer_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*6:0*/ __Vtableidx2;
    __Vtableidx2 = 0;
    // Body
    vlSelfRef.tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__demux_valid = 0U;
    vlSelfRef.tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__demux_valid 
        = ((IData)(vlSelfRef.tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__demux_valid) 
           | (0x0fU & ((IData)(1U) << (IData)(vlSelfRef.tb_buffer_extra__DOT__demux_select))));
    vlSelfRef.tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__demux_out = 0U;
    vlSelfRef.tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__demux_out 
        = (((~ ((IData)(0x000000ffU) << (0x0000001fU 
                                         & ((IData)(vlSelfRef.tb_buffer_extra__DOT__demux_select) 
                                            << 3U)))) 
            & vlSelfRef.tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__demux_out) 
           | (0x00000000ffffffffULL & ((IData)(vlSelfRef.tb_buffer_extra__DOT__demux_input) 
                                       << (0x0000001fU 
                                           & ((IData)(vlSelfRef.tb_buffer_extra__DOT__demux_select) 
                                              << 3U)))));
    vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__ready_o 
        = (((((IData)(vlSelfRef.tb_buffer_extra__DOT__output_ready) 
              & (3U == Vtb_buffer_extra__ConstPool__TABLE_1
                 [vlSelfRef.tb_buffer_extra__DOT__input_valid])) 
             << 3U) | (((IData)(vlSelfRef.tb_buffer_extra__DOT__output_ready) 
                        & (2U == Vtb_buffer_extra__ConstPool__TABLE_1
                           [vlSelfRef.tb_buffer_extra__DOT__input_valid])) 
                       << 2U)) | ((((IData)(vlSelfRef.tb_buffer_extra__DOT__output_ready) 
                                    & (1U == Vtb_buffer_extra__ConstPool__TABLE_1
                                       [vlSelfRef.tb_buffer_extra__DOT__input_valid])) 
                                   << 1U) | ((IData)(vlSelfRef.tb_buffer_extra__DOT__output_ready) 
                                             & (0U 
                                                == Vtb_buffer_extra__ConstPool__TABLE_1
                                                [vlSelfRef.tb_buffer_extra__DOT__input_valid]))));
    vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__data_o 
        = (0x000000ffU & (vlSelfRef.tb_buffer_extra__DOT__input_data 
                          >> ((IData)(Vtb_buffer_extra__ConstPool__TABLE_1
                                      [vlSelfRef.tb_buffer_extra__DOT__input_valid]) 
                              << 3U)));
    vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_req 
        = ((0x0cU & (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_req)) 
           | ((2U & (((IData)(vlSelfRef.tb_buffer_extra__DOT__input_valid) 
                      >> (3U & ((IData)(1U) + (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__rr_ptr_q)))) 
                     << 1U)) | (1U & ((IData)(vlSelfRef.tb_buffer_extra__DOT__input_valid) 
                                      >> (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__rr_ptr_q)))));
    vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_req 
        = ((3U & (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_req)) 
           | (((2U & (((IData)(vlSelfRef.tb_buffer_extra__DOT__input_valid) 
                       >> (3U & ((IData)(3U) + (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__rr_ptr_q)))) 
                      << 1U)) | (1U & ((IData)(vlSelfRef.tb_buffer_extra__DOT__input_valid) 
                                       >> (3U & ((IData)(2U) 
                                                 + (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__rr_ptr_q)))))) 
              << 2U));
    vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_grant = 0U;
    vlSelfRef.tb_buffer_extra__DOT__output_valid = 0U;
    if ((1U & (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_req))) {
        vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_grant 
            = (1U | (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_grant));
        vlSelfRef.tb_buffer_extra__DOT__output_valid = 1U;
    }
    if ((1U & (((IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_req) 
                >> 1U) & (~ (IData)(vlSelfRef.tb_buffer_extra__DOT__output_valid))))) {
        vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_grant 
            = (2U | (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_grant));
        vlSelfRef.tb_buffer_extra__DOT__output_valid = 1U;
    }
    if ((1U & (((IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_req) 
                >> 2U) & (~ (IData)(vlSelfRef.tb_buffer_extra__DOT__output_valid))))) {
        vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_grant 
            = (4U | (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_grant));
        vlSelfRef.tb_buffer_extra__DOT__output_valid = 1U;
    }
    if ((IData)((((IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_req) 
                  >> 3U) & (~ (IData)(vlSelfRef.tb_buffer_extra__DOT__output_valid))))) {
        vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_grant 
            = (8U | (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_grant));
        vlSelfRef.tb_buffer_extra__DOT__output_valid = 1U;
    }
    vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__arbiter_grant 
        = (((~ ((IData)(1U) << (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__rr_ptr_q))) 
            & (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__arbiter_grant)) 
           | (0x0fU & ((1U & (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_grant)) 
                       << (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__rr_ptr_q))));
    vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__arbiter_grant 
        = (((~ ((IData)(1U) << (3U & ((IData)(1U) + (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__rr_ptr_q))))) 
            & (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__arbiter_grant)) 
           | (0x0fU & ((1U & ((IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_grant) 
                              >> 1U)) << (3U & ((IData)(1U) 
                                                + (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__rr_ptr_q))))));
    vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__arbiter_grant 
        = (((~ ((IData)(1U) << (3U & ((IData)(2U) + (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__rr_ptr_q))))) 
            & (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__arbiter_grant)) 
           | (0x0fU & ((1U & ((IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_grant) 
                              >> 2U)) << (3U & ((IData)(2U) 
                                                + (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__rr_ptr_q))))));
    vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__arbiter_grant 
        = (((~ ((IData)(1U) << (3U & ((IData)(3U) + (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__rr_ptr_q))))) 
            & (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__arbiter_grant)) 
           | (0x0fU & ((1U & ((IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_grant) 
                              >> 3U)) << (3U & ((IData)(3U) 
                                                + (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__rr_ptr_q))))));
    __Vtableidx2 = (((IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__rr_ptr_q) 
                     << 5U) | (((IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__arbiter_grant) 
                                << 1U) | (IData)(vlSelfRef.tb_buffer_extra__DOT__output_valid)));
    if ((0U != (1U & Vtb_buffer_extra__ConstPool__TABLE_3
                [__Vtableidx2]))) {
        vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__rr_ptr_d 
            = Vtb_buffer_extra__ConstPool__TABLE_4[__Vtableidx2];
    }
}

void Vtb_buffer_extra___024root___nba_comb__TOP__1(Vtb_buffer_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root___nba_comb__TOP__1\n"); );
    Vtb_buffer_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*6:0*/ __Vtableidx2;
    __Vtableidx2 = 0;
    // Body
    vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_req 
        = ((0x0cU & (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_req)) 
           | ((2U & (((IData)(vlSelfRef.tb_buffer_extra__DOT__input_valid) 
                      >> (3U & ((IData)(1U) + (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__rr_ptr_q)))) 
                     << 1U)) | (1U & ((IData)(vlSelfRef.tb_buffer_extra__DOT__input_valid) 
                                      >> (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__rr_ptr_q)))));
    vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_req 
        = ((3U & (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_req)) 
           | (((2U & (((IData)(vlSelfRef.tb_buffer_extra__DOT__input_valid) 
                       >> (3U & ((IData)(3U) + (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__rr_ptr_q)))) 
                      << 1U)) | (1U & ((IData)(vlSelfRef.tb_buffer_extra__DOT__input_valid) 
                                       >> (3U & ((IData)(2U) 
                                                 + (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__rr_ptr_q)))))) 
              << 2U));
    vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_grant = 0U;
    vlSelfRef.tb_buffer_extra__DOT__output_valid = 0U;
    if ((1U & (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_req))) {
        vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_grant 
            = (1U | (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_grant));
        vlSelfRef.tb_buffer_extra__DOT__output_valid = 1U;
    }
    if ((1U & (((IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_req) 
                >> 1U) & (~ (IData)(vlSelfRef.tb_buffer_extra__DOT__output_valid))))) {
        vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_grant 
            = (2U | (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_grant));
        vlSelfRef.tb_buffer_extra__DOT__output_valid = 1U;
    }
    if ((1U & (((IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_req) 
                >> 2U) & (~ (IData)(vlSelfRef.tb_buffer_extra__DOT__output_valid))))) {
        vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_grant 
            = (4U | (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_grant));
        vlSelfRef.tb_buffer_extra__DOT__output_valid = 1U;
    }
    if ((IData)((((IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_req) 
                  >> 3U) & (~ (IData)(vlSelfRef.tb_buffer_extra__DOT__output_valid))))) {
        vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_grant 
            = (8U | (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_grant));
        vlSelfRef.tb_buffer_extra__DOT__output_valid = 1U;
    }
    vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__arbiter_grant 
        = (((~ ((IData)(1U) << (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__rr_ptr_q))) 
            & (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__arbiter_grant)) 
           | (0x0fU & ((1U & (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_grant)) 
                       << (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__rr_ptr_q))));
    vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__arbiter_grant 
        = (((~ ((IData)(1U) << (3U & ((IData)(1U) + (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__rr_ptr_q))))) 
            & (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__arbiter_grant)) 
           | (0x0fU & ((1U & ((IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_grant) 
                              >> 1U)) << (3U & ((IData)(1U) 
                                                + (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__rr_ptr_q))))));
    vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__arbiter_grant 
        = (((~ ((IData)(1U) << (3U & ((IData)(2U) + (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__rr_ptr_q))))) 
            & (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__arbiter_grant)) 
           | (0x0fU & ((1U & ((IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_grant) 
                              >> 2U)) << (3U & ((IData)(2U) 
                                                + (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__rr_ptr_q))))));
    vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__arbiter_grant 
        = (((~ ((IData)(1U) << (3U & ((IData)(3U) + (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__rr_ptr_q))))) 
            & (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__arbiter_grant)) 
           | (0x0fU & ((1U & ((IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_grant) 
                              >> 3U)) << (3U & ((IData)(3U) 
                                                + (IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__rr_ptr_q))))));
    __Vtableidx2 = (((IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__rr_ptr_q) 
                     << 5U) | (((IData)(vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__arbiter_grant) 
                                << 1U) | (IData)(vlSelfRef.tb_buffer_extra__DOT__output_valid)));
    if ((0U != (1U & Vtb_buffer_extra__ConstPool__TABLE_3
                [__Vtableidx2]))) {
        vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__rr_ptr_d 
            = Vtb_buffer_extra__ConstPool__TABLE_4[__Vtableidx2];
    }
}

void Vtb_buffer_extra___024root___eval_body__nba(Vtb_buffer_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root___eval_body__nba\n"); );
    Vtb_buffer_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((2ULL & vlSelfRef.__VnbaTriggered[0U])) {
        {
            // Inlined CFunc: _nba_sequent__TOP__0
            CData/*7:0*/ __Vinline_0__nba_sequent__TOP__0___VdlyVal__tb_buffer_extra__DOT__u_instruction_buffer__DOT__ram_q__v0;
            __Vinline_0__nba_sequent__TOP__0___VdlyVal__tb_buffer_extra__DOT__u_instruction_buffer__DOT__ram_q__v0 = 0;
            CData/*3:0*/ __Vinline_0__nba_sequent__TOP__0___VdlyDim0__tb_buffer_extra__DOT__u_instruction_buffer__DOT__ram_q__v0;
            __Vinline_0__nba_sequent__TOP__0___VdlyDim0__tb_buffer_extra__DOT__u_instruction_buffer__DOT__ram_q__v0 = 0;
            CData/*0:0*/ __Vinline_0__nba_sequent__TOP__0___VdlySet__tb_buffer_extra__DOT__u_instruction_buffer__DOT__ram_q__v0;
            __Vinline_0__nba_sequent__TOP__0___VdlySet__tb_buffer_extra__DOT__u_instruction_buffer__DOT__ram_q__v0 = 0;
            __Vinline_0__nba_sequent__TOP__0___VdlySet__tb_buffer_extra__DOT__u_instruction_buffer__DOT__ram_q__v0 = 0U;
            if (vlSelfRef.tb_buffer_extra__DOT__write_enable) {
                __Vinline_0__nba_sequent__TOP__0___VdlyVal__tb_buffer_extra__DOT__u_instruction_buffer__DOT__ram_q__v0 
                    = vlSelfRef.tb_buffer_extra__DOT__write_data;
                __Vinline_0__nba_sequent__TOP__0___VdlyDim0__tb_buffer_extra__DOT__u_instruction_buffer__DOT__ram_q__v0 
                    = vlSelfRef.tb_buffer_extra__DOT__write_address;
                __Vinline_0__nba_sequent__TOP__0___VdlySet__tb_buffer_extra__DOT__u_instruction_buffer__DOT__ram_q__v0 = 1U;
            }
            if (__Vinline_0__nba_sequent__TOP__0___VdlySet__tb_buffer_extra__DOT__u_instruction_buffer__DOT__ram_q__v0) {
                vlSelfRef.tb_buffer_extra__DOT__u_instruction_buffer__DOT__ram_q[__Vinline_0__nba_sequent__TOP__0___VdlyDim0__tb_buffer_extra__DOT__u_instruction_buffer__DOT__ram_q__v0] 
                    = __Vinline_0__nba_sequent__TOP__0___VdlyVal__tb_buffer_extra__DOT__u_instruction_buffer__DOT__ram_q__v0;
            }
        }
    }
    if ((3ULL & vlSelfRef.__VnbaTriggered[0U])) {
        {
            // Inlined CFunc: _nba_sequent__TOP__1
            IData/*31:0*/ __Vinline_0__nba_sequent__TOP__1___VdlyVal__tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_data_q__v0;
            __Vinline_0__nba_sequent__TOP__1___VdlyVal__tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_data_q__v0 = 0;
            CData/*0:0*/ __Vinline_0__nba_sequent__TOP__1___VdlySet__tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_data_q__v0;
            __Vinline_0__nba_sequent__TOP__1___VdlySet__tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_data_q__v0 = 0;
            IData/*31:0*/ __Vinline_0__nba_sequent__TOP__1___VdlyVal__tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_data_q__v1;
            __Vinline_0__nba_sequent__TOP__1___VdlyVal__tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_data_q__v1 = 0;
            CData/*0:0*/ __Vinline_0__nba_sequent__TOP__1___VdlySet__tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_data_q__v2;
            __Vinline_0__nba_sequent__TOP__1___VdlySet__tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_data_q__v2 = 0;
            CData/*3:0*/ __Vinline_0__nba_sequent__TOP__1___VdlyVal__tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_valid_q__v0;
            __Vinline_0__nba_sequent__TOP__1___VdlyVal__tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_valid_q__v0 = 0;
            CData/*0:0*/ __Vinline_0__nba_sequent__TOP__1___VdlySet__tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_valid_q__v0;
            __Vinline_0__nba_sequent__TOP__1___VdlySet__tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_valid_q__v0 = 0;
            CData/*3:0*/ __Vinline_0__nba_sequent__TOP__1___VdlyVal__tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_valid_q__v1;
            __Vinline_0__nba_sequent__TOP__1___VdlyVal__tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_valid_q__v1 = 0;
            CData/*0:0*/ __Vinline_0__nba_sequent__TOP__1___VdlySet__tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_valid_q__v2;
            __Vinline_0__nba_sequent__TOP__1___VdlySet__tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_valid_q__v2 = 0;
            CData/*7:0*/ __Vinline_0__nba_sequent__TOP__1___VdlyVal__tb_buffer_extra__DOT__u_mux_pipe__DOT__gen_pipe__DOT__pipe_q__v0;
            __Vinline_0__nba_sequent__TOP__1___VdlyVal__tb_buffer_extra__DOT__u_mux_pipe__DOT__gen_pipe__DOT__pipe_q__v0 = 0;
            CData/*0:0*/ __Vinline_0__nba_sequent__TOP__1___VdlySet__tb_buffer_extra__DOT__u_mux_pipe__DOT__gen_pipe__DOT__pipe_q__v0;
            __Vinline_0__nba_sequent__TOP__1___VdlySet__tb_buffer_extra__DOT__u_mux_pipe__DOT__gen_pipe__DOT__pipe_q__v0 = 0;
            CData/*7:0*/ __Vinline_0__nba_sequent__TOP__1___VdlyVal__tb_buffer_extra__DOT__u_mux_pipe__DOT__gen_pipe__DOT__pipe_q__v1;
            __Vinline_0__nba_sequent__TOP__1___VdlyVal__tb_buffer_extra__DOT__u_mux_pipe__DOT__gen_pipe__DOT__pipe_q__v1 = 0;
            CData/*0:0*/ __Vinline_0__nba_sequent__TOP__1___VdlySet__tb_buffer_extra__DOT__u_mux_pipe__DOT__gen_pipe__DOT__pipe_q__v2;
            __Vinline_0__nba_sequent__TOP__1___VdlySet__tb_buffer_extra__DOT__u_mux_pipe__DOT__gen_pipe__DOT__pipe_q__v2 = 0;
            __Vinline_0__nba_sequent__TOP__1___VdlySet__tb_buffer_extra__DOT__u_mux_pipe__DOT__gen_pipe__DOT__pipe_q__v0 = 0U;
            __Vinline_0__nba_sequent__TOP__1___VdlySet__tb_buffer_extra__DOT__u_mux_pipe__DOT__gen_pipe__DOT__pipe_q__v2 = 0U;
            __Vinline_0__nba_sequent__TOP__1___VdlySet__tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_valid_q__v0 = 0U;
            __Vinline_0__nba_sequent__TOP__1___VdlySet__tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_valid_q__v2 = 0U;
            __Vinline_0__nba_sequent__TOP__1___VdlySet__tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_data_q__v0 = 0U;
            __Vinline_0__nba_sequent__TOP__1___VdlySet__tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_data_q__v2 = 0U;
            if (vlSelfRef.tb_buffer_extra__DOT__arst_n) {
                __Vinline_0__nba_sequent__TOP__1___VdlyVal__tb_buffer_extra__DOT__u_mux_pipe__DOT__gen_pipe__DOT__pipe_q__v0 
                    = (0x000000ffU & (vlSelfRef.tb_buffer_extra__DOT__mux_inputs 
                                      >> ((IData)(vlSelfRef.tb_buffer_extra__DOT__mux_select) 
                                          << 3U)));
                __Vinline_0__nba_sequent__TOP__1___VdlySet__tb_buffer_extra__DOT__u_mux_pipe__DOT__gen_pipe__DOT__pipe_q__v0 = 1U;
                __Vinline_0__nba_sequent__TOP__1___VdlyVal__tb_buffer_extra__DOT__u_mux_pipe__DOT__gen_pipe__DOT__pipe_q__v1 
                    = vlSelfRef.tb_buffer_extra__DOT__u_mux_pipe__DOT__gen_pipe__DOT__pipe_q[0U];
                __Vinline_0__nba_sequent__TOP__1___VdlyVal__tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_valid_q__v0 
                    = vlSelfRef.tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__demux_valid;
                __Vinline_0__nba_sequent__TOP__1___VdlySet__tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_valid_q__v0 = 1U;
                __Vinline_0__nba_sequent__TOP__1___VdlyVal__tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_valid_q__v1 
                    = vlSelfRef.tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_valid_q[0U];
                __Vinline_0__nba_sequent__TOP__1___VdlyVal__tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_data_q__v0 
                    = vlSelfRef.tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__demux_out;
                __Vinline_0__nba_sequent__TOP__1___VdlySet__tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_data_q__v0 = 1U;
                __Vinline_0__nba_sequent__TOP__1___VdlyVal__tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_data_q__v1 
                    = vlSelfRef.tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_data_q[0U];
                vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__rr_ptr_q 
                    = vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__rr_ptr_d;
            } else {
                __Vinline_0__nba_sequent__TOP__1___VdlySet__tb_buffer_extra__DOT__u_mux_pipe__DOT__gen_pipe__DOT__pipe_q__v2 = 1U;
                __Vinline_0__nba_sequent__TOP__1___VdlySet__tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_valid_q__v2 = 1U;
                __Vinline_0__nba_sequent__TOP__1___VdlySet__tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_data_q__v2 = 1U;
                vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__rr_ptr_q = 0U;
            }
            if (__Vinline_0__nba_sequent__TOP__1___VdlySet__tb_buffer_extra__DOT__u_mux_pipe__DOT__gen_pipe__DOT__pipe_q__v0) {
                vlSelfRef.tb_buffer_extra__DOT__u_mux_pipe__DOT__gen_pipe__DOT__pipe_q[0U] 
                    = __Vinline_0__nba_sequent__TOP__1___VdlyVal__tb_buffer_extra__DOT__u_mux_pipe__DOT__gen_pipe__DOT__pipe_q__v0;
                vlSelfRef.tb_buffer_extra__DOT__u_mux_pipe__DOT__gen_pipe__DOT__pipe_q[1U] 
                    = __Vinline_0__nba_sequent__TOP__1___VdlyVal__tb_buffer_extra__DOT__u_mux_pipe__DOT__gen_pipe__DOT__pipe_q__v1;
            }
            if (__Vinline_0__nba_sequent__TOP__1___VdlySet__tb_buffer_extra__DOT__u_mux_pipe__DOT__gen_pipe__DOT__pipe_q__v2) {
                vlSelfRef.tb_buffer_extra__DOT__u_mux_pipe__DOT__gen_pipe__DOT__pipe_q[0U] = 0U;
                vlSelfRef.tb_buffer_extra__DOT__u_mux_pipe__DOT__gen_pipe__DOT__pipe_q[1U] = 0U;
            }
            if (__Vinline_0__nba_sequent__TOP__1___VdlySet__tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_valid_q__v0) {
                vlSelfRef.tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_valid_q[0U] 
                    = __Vinline_0__nba_sequent__TOP__1___VdlyVal__tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_valid_q__v0;
                vlSelfRef.tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_valid_q[1U] 
                    = __Vinline_0__nba_sequent__TOP__1___VdlyVal__tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_valid_q__v1;
            }
            if (__Vinline_0__nba_sequent__TOP__1___VdlySet__tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_valid_q__v2) {
                vlSelfRef.tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_valid_q[0U] = 0U;
                vlSelfRef.tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_valid_q[1U] = 0U;
            }
            if (__Vinline_0__nba_sequent__TOP__1___VdlySet__tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_data_q__v0) {
                vlSelfRef.tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_data_q[0U] 
                    = __Vinline_0__nba_sequent__TOP__1___VdlyVal__tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_data_q__v0;
                vlSelfRef.tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_data_q[1U] 
                    = __Vinline_0__nba_sequent__TOP__1___VdlyVal__tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_data_q__v1;
            }
            if (__Vinline_0__nba_sequent__TOP__1___VdlySet__tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_data_q__v2) {
                vlSelfRef.tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_data_q[0U] = 0U;
                vlSelfRef.tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_data_q[1U] = 0U;
            }
        }
        vlSelfRef.__Vm_traceActivity[5U] = 1U;
    }
    if ((6ULL & vlSelfRef.__VnbaTriggered[0U])) {
        {
            // Inlined CFunc: _nba_comb__TOP__0
            vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__ready_o 
                = (((((IData)(vlSelfRef.tb_buffer_extra__DOT__output_ready) 
                      & (3U == Vtb_buffer_extra__ConstPool__TABLE_1
                         [vlSelfRef.tb_buffer_extra__DOT__input_valid])) 
                     << 3U) | (((IData)(vlSelfRef.tb_buffer_extra__DOT__output_ready) 
                                & (2U == Vtb_buffer_extra__ConstPool__TABLE_1
                                   [vlSelfRef.tb_buffer_extra__DOT__input_valid])) 
                               << 2U)) | ((((IData)(vlSelfRef.tb_buffer_extra__DOT__output_ready) 
                                            & (1U == Vtb_buffer_extra__ConstPool__TABLE_1
                                               [vlSelfRef.tb_buffer_extra__DOT__input_valid])) 
                                           << 1U) | 
                                          ((IData)(vlSelfRef.tb_buffer_extra__DOT__output_ready) 
                                           & (0U == Vtb_buffer_extra__ConstPool__TABLE_1
                                              [vlSelfRef.tb_buffer_extra__DOT__input_valid]))));
            vlSelfRef.tb_buffer_extra__DOT__u_mux_controller__DOT__data_o 
                = (0x000000ffU & (vlSelfRef.tb_buffer_extra__DOT__input_data 
                                  >> ((IData)(Vtb_buffer_extra__ConstPool__TABLE_1
                                              [vlSelfRef.tb_buffer_extra__DOT__input_valid]) 
                                      << 3U)));
            vlSelfRef.tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__demux_valid = 0U;
            vlSelfRef.tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__demux_valid 
                = ((IData)(vlSelfRef.tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__demux_valid) 
                   | (0x0fU & ((IData)(1U) << (IData)(vlSelfRef.tb_buffer_extra__DOT__demux_select))));
            vlSelfRef.tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__demux_out = 0U;
            vlSelfRef.tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__demux_out 
                = (((~ ((IData)(0x000000ffU) << (0x0000001fU 
                                                 & ((IData)(vlSelfRef.tb_buffer_extra__DOT__demux_select) 
                                                    << 3U)))) 
                    & vlSelfRef.tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__demux_out) 
                   | (0x00000000ffffffffULL & ((IData)(vlSelfRef.tb_buffer_extra__DOT__demux_input) 
                                               << (0x0000001fU 
                                                   & ((IData)(vlSelfRef.tb_buffer_extra__DOT__demux_select) 
                                                      << 3U)))));
        }
    }
    if ((7ULL & vlSelfRef.__VnbaTriggered[0U])) {
        Vtb_buffer_extra___024root___nba_comb__TOP__1(vlSelf);
        vlSelfRef.__Vm_traceActivity[6U] = 1U;
    }
}

void Vtb_buffer_extra___024root___timing_ready(Vtb_buffer_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root___timing_ready\n"); );
    Vtb_buffer_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((2ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VtrigSched_hd2e5038f__0.ready("@(posedge tb_buffer_extra.clk)");
    }
}

void Vtb_buffer_extra___024root___timing_resume(Vtb_buffer_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root___timing_resume\n"); );
    Vtb_buffer_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VtrigSched_hd2e5038f__0.moveToResumeQueue(
                                                          "@(posedge tb_buffer_extra.clk)");
    vlSelfRef.__VtrigSched_hd2e5038f__0.resume("@(posedge tb_buffer_extra.clk)");
    if ((4ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VdlySched.resume();
    }
}

void Vtb_buffer_extra___024root___trigger_orInto__act_vec_vec(VlUnpacked<QData/*63:0*/, 1> &out, const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root___trigger_orInto__act_vec_vec\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = (out[n] | in[n]);
        n = ((IData)(1U) + n);
    } while ((0U >= n));
}

void Vtb_buffer_extra___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 1> &out) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root___trigger_clear__act\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = 0ULL;
        n = ((IData)(1U) + n);
    } while ((1U > n));
}

void Vtb_buffer_extra___024root____VbeforeTrig_hd2e5038f__0(Vtb_buffer_extra___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root____VbeforeTrig_hd2e5038f__0\n"); );
    Vtb_buffer_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 1> __VTmp;
    // Body
    __VTmp[0U] = (QData)((IData)((((IData)(vlSelfRef.tb_buffer_extra__DOT__clk) 
                                   & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_buffer_extra__DOT__clk__0))) 
                                  << 1U)));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_buffer_extra__DOT__clk__0 
        = vlSelfRef.tb_buffer_extra__DOT__clk;
    if ((2ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_hd2e5038f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_hd2e5038f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_hd2e5038f__0.ready(__VeventDescription);
        vlSelfRef.__VtrigSched_hd2e5038f__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
}

#ifdef VL_DEBUG
void Vtb_buffer_extra___024root___eval_debug_assertions(Vtb_buffer_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_buffer_extra___024root___eval_debug_assertions\n"); );
    Vtb_buffer_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
