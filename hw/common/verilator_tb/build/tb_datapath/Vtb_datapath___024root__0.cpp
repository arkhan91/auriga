// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_datapath.h for the primary calling header

#include "Vtb_datapath__pch.h"

VlCoroutine Vtb_datapath___024root___eval_initial__TOP__Vtiming__0(Vtb_datapath___024root* vlSelf);

void Vtb_datapath___024root___eval_initial(Vtb_datapath___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root___eval_initial\n"); );
    Vtb_datapath__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_datapath___024root___eval_initial__TOP__Vtiming__0(vlSelf);
}

void Vtb_datapath___024root___eval_sample(Vtb_datapath___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root___eval_sample\n"); );
    Vtb_datapath__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_datapath___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

bool Vtb_datapath___024root___eval_ico(Vtb_datapath___024root* vlSelf, CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root___eval_ico\n"); );
    Vtb_datapath__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VicoTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VicoTriggered[0U]) 
                                     | (IData)((IData)(firstIteration)));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_datapath___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
    }
#endif
    return (0U);
}

void Vtb_datapath___024root___trigger_orInto__act_vec_vec(VlUnpacked<QData/*63:0*/, 1> &out, const VlUnpacked<QData/*63:0*/, 1> &in);
#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_datapath___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG
bool Vtb_datapath___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in);

bool Vtb_datapath___024root___eval_act(Vtb_datapath___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root___eval_act\n"); );
    Vtb_datapath__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VactExecute;
    // Body
    {
        // Inlined CFunc: _eval_triggers_vec__act
        vlSelfRef.__VactTriggered[0U] = (QData)((IData)(vlSelfRef.__VdlySched.awaitingCurrentTime()));
    }
    Vtb_datapath___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VactTriggered, vlSelfRef.__VactTriggeredAcc);
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_datapath___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
    }
#endif
    Vtb_datapath___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VnbaTriggered, vlSelfRef.__VactTriggered);
    __VactExecute = Vtb_datapath___024root___trigger_anySet__act(vlSelfRef.__VactTriggered);
    if (__VactExecute) {
        vlSelfRef.__VactTriggeredAcc.fill(0ULL);
        {
            // Inlined CFunc: _timing_resume
            if ((1ULL & vlSelfRef.__VactTriggered[0U])) {
                vlSelfRef.__VdlySched.resume();
            }
        }
        {
            // Inlined CFunc: _eval_body__act
            if ((1ULL & vlSelfRef.__VactTriggered[0U])) {
                {
                    // Inlined CFunc: _act_sequent__TOP__0
                    vlSelfRef.tb_datapath__DOT__demux_valid = 0U;
                    vlSelfRef.tb_datapath__DOT__demux_valid 
                        = ((IData)(vlSelfRef.tb_datapath__DOT__demux_valid) 
                           | (0x0fU & ((IData)(1U) 
                                       << (IData)(vlSelfRef.tb_datapath__DOT__select))));
                    vlSelfRef.tb_datapath__DOT__u_bin_to_gray__DOT__gray_data_o 
                        = ((IData)(vlSelfRef.tb_datapath__DOT__bin_data) 
                           ^ ((IData)(vlSelfRef.tb_datapath__DOT__bin_data) 
                              >> 1U));
                    vlSelfRef.tb_datapath__DOT____Vcellout__u_demux__data_o = 0U;
                    vlSelfRef.tb_datapath__DOT____Vcellout__u_demux__data_o 
                        = (((~ ((IData)(0x000000ffU) 
                                << (0x0000001fU & ((IData)(vlSelfRef.tb_datapath__DOT__select) 
                                                   << 3U)))) 
                            & vlSelfRef.tb_datapath__DOT____Vcellout__u_demux__data_o) 
                           | (0x00000000ffffffffULL 
                              & ((0x000000ffU & (vlSelfRef.tb_datapath__DOT__mux_data 
                                                 >> 
                                                 ((IData)(vlSelfRef.tb_datapath__DOT__select) 
                                                  << 3U))) 
                                 << (0x0000001fU & 
                                     ((IData)(vlSelfRef.tb_datapath__DOT__select) 
                                      << 3U)))));
                    vlSelfRef.tb_datapath__DOT__u_mux__DOT__data_o 
                        = (0x000000ffU & (vlSelfRef.tb_datapath__DOT__mux_data 
                                          >> ((IData)(vlSelfRef.tb_datapath__DOT__select) 
                                              << 3U)));
                }
            }
        }
    }
    return (__VactExecute);
}

bool Vtb_datapath___024root___eval_inact(Vtb_datapath___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root___eval_inact\n"); );
    Vtb_datapath__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VinactExecute;
    // Body
    __VinactExecute = vlSelfRef.__VdlySched.awaitingZeroDelay();
    if (__VinactExecute) {
        VL_FATAL_MT("tb_datapath.sv", 3, "", "ZERODLY: Design Verilated with '--no-sched-zero-delay', but #0 delay executed at runtime");
    }
    return (__VinactExecute);
}

void Vtb_datapath___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 1> &out);

bool Vtb_datapath___024root___eval_nba(Vtb_datapath___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root___eval_nba\n"); );
    Vtb_datapath__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = Vtb_datapath___024root___trigger_anySet__act(vlSelfRef.__VnbaTriggered);
    if (__VnbaExecute) {
        {
            // Inlined CFunc: _eval_body__nba
            if ((1ULL & vlSelfRef.__VnbaTriggered[0U])) {
                {
                    // Inlined CFunc: _act_sequent__TOP__0
                    vlSelfRef.tb_datapath__DOT__demux_valid = 0U;
                    vlSelfRef.tb_datapath__DOT__demux_valid 
                        = ((IData)(vlSelfRef.tb_datapath__DOT__demux_valid) 
                           | (0x0fU & ((IData)(1U) 
                                       << (IData)(vlSelfRef.tb_datapath__DOT__select))));
                    vlSelfRef.tb_datapath__DOT__u_bin_to_gray__DOT__gray_data_o 
                        = ((IData)(vlSelfRef.tb_datapath__DOT__bin_data) 
                           ^ ((IData)(vlSelfRef.tb_datapath__DOT__bin_data) 
                              >> 1U));
                    vlSelfRef.tb_datapath__DOT____Vcellout__u_demux__data_o = 0U;
                    vlSelfRef.tb_datapath__DOT____Vcellout__u_demux__data_o 
                        = (((~ ((IData)(0x000000ffU) 
                                << (0x0000001fU & ((IData)(vlSelfRef.tb_datapath__DOT__select) 
                                                   << 3U)))) 
                            & vlSelfRef.tb_datapath__DOT____Vcellout__u_demux__data_o) 
                           | (0x00000000ffffffffULL 
                              & ((0x000000ffU & (vlSelfRef.tb_datapath__DOT__mux_data 
                                                 >> 
                                                 ((IData)(vlSelfRef.tb_datapath__DOT__select) 
                                                  << 3U))) 
                                 << (0x0000001fU & 
                                     ((IData)(vlSelfRef.tb_datapath__DOT__select) 
                                      << 3U)))));
                    vlSelfRef.tb_datapath__DOT__u_mux__DOT__data_o 
                        = (0x000000ffU & (vlSelfRef.tb_datapath__DOT__mux_data 
                                          >> ((IData)(vlSelfRef.tb_datapath__DOT__select) 
                                              << 3U)));
                }
            }
        }
        Vtb_datapath___024root___trigger_clear__act(vlSelfRef.__VnbaTriggered);
    }
    return (__VnbaExecute);
}

bool Vtb_datapath___024root___eval_obs(Vtb_datapath___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root___eval_obs\n"); );
    Vtb_datapath__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vtb_datapath___024root___eval_react(Vtb_datapath___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root___eval_react\n"); );
    Vtb_datapath__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

void Vtb_datapath___024root___eval_postponed(Vtb_datapath___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root___eval_postponed\n"); );
    Vtb_datapath__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VlCoroutine Vtb_datapath___024root___eval_initial__TOP__Vtiming__0(Vtb_datapath___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root___eval_initial__TOP__Vtiming__0\n"); );
    Vtb_datapath__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ tb_datapath__DOT__unnamedblk1__DOT__value;
    tb_datapath__DOT__unnamedblk1__DOT__value = 0;
    IData/*31:0*/ tb_datapath__DOT__unnamedblk2__DOT__port;
    tb_datapath__DOT__unnamedblk2__DOT__port = 0;
    // Body
    vlSymsp->_vm_contextp__->dumpfile("wave.vcd"s);
    vlSymsp->_traceDumpOpen();
    vlSelfRef.tb_datapath__DOT__mux_data = 0x78563412U;
    tb_datapath__DOT__unnamedblk1__DOT__value = 0U;
    while (VL_GTS_III(32, 0x00000100U, tb_datapath__DOT__unnamedblk1__DOT__value)) {
        vlSelfRef.tb_datapath__DOT__bin_data = (0x000000ffU 
                                                & tb_datapath__DOT__unnamedblk1__DOT__value);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "tb_datapath.sv", 
                                             50);
        if (VL_UNLIKELY((((IData)(vlSelfRef.tb_datapath__DOT__u_bin_to_gray__DOT__gray_data_o) 
                          != ((IData)(vlSelfRef.tb_datapath__DOT__bin_data) 
                              ^ ((IData)(vlSelfRef.tb_datapath__DOT__bin_data) 
                                 >> 1U)))))) {
            VL_WRITEF_NX("[%0t] %%Fatal: tb_datapath.sv:52: Assertion failed in %m: Binary-to-Gray mismatch for %h: got %h\n",5, 'M',vlSymsp->name(),"tb_datapath.unnamedblk1", 'T',-9
                         , '#',64,VL_TIME_UNITED_Q(1000)
                         , '#',8,(IData)(vlSelfRef.tb_datapath__DOT__bin_data)
                         , '#',8,vlSelfRef.tb_datapath__DOT__u_bin_to_gray__DOT__gray_data_o);
            VL_STOP_MT("tb_datapath.sv", 52, "", false);
        }
        if (VL_UNLIKELY((((((((2U & ((IData)(vlSelfRef.tb_datapath__DOT__u_bin_to_gray__DOT__gray_data_o) 
                                     >> 6U)) | (1U 
                                                & VL_REDXOR_32(
                                                               (3U 
                                                                & ((IData)(vlSelfRef.tb_datapath__DOT__u_bin_to_gray__DOT__gray_data_o) 
                                                                   >> 6U))))) 
                             << 6U) | (((2U & (VL_REDXOR_32(
                                                            (7U 
                                                             & ((IData)(vlSelfRef.tb_datapath__DOT__u_bin_to_gray__DOT__gray_data_o) 
                                                                >> 5U))) 
                                               << 1U)) 
                                        | (1U & VL_REDXOR_32(
                                                             (0x0000000fU 
                                                              & ((IData)(vlSelfRef.tb_datapath__DOT__u_bin_to_gray__DOT__gray_data_o) 
                                                                 >> 4U))))) 
                                       << 4U)) | ((
                                                   ((2U 
                                                     & (VL_REDXOR_32(
                                                                     (0x0000001fU 
                                                                      & ((IData)(vlSelfRef.tb_datapath__DOT__u_bin_to_gray__DOT__gray_data_o) 
                                                                         >> 3U))) 
                                                        << 1U)) 
                                                    | (1U 
                                                       & VL_REDXOR_32(
                                                                      (0x0000003fU 
                                                                       & ((IData)(vlSelfRef.tb_datapath__DOT__u_bin_to_gray__DOT__gray_data_o) 
                                                                          >> 2U))))) 
                                                   << 2U) 
                                                  | ((2U 
                                                      & (VL_REDXOR_32(
                                                                      (0x0000007fU 
                                                                       & ((IData)(vlSelfRef.tb_datapath__DOT__u_bin_to_gray__DOT__gray_data_o) 
                                                                          >> 1U))) 
                                                         << 1U)) 
                                                     | (1U 
                                                        & VL_REDXOR_8(vlSelfRef.tb_datapath__DOT__u_bin_to_gray__DOT__gray_data_o))))) 
                          != (IData)(vlSelfRef.tb_datapath__DOT__bin_data))))) {
            VL_WRITEF_NX("[%0t] %%Fatal: tb_datapath.sv:54: Assertion failed in %m: Gray-to-binary round trip mismatch: input %h, got %h\n",5, 'M',vlSymsp->name(),"tb_datapath.unnamedblk1", 'T',-9
                         , '#',64,VL_TIME_UNITED_Q(1000)
                         , '#',8,(IData)(vlSelfRef.tb_datapath__DOT__bin_data)
                         , '#',8,(((((2U & ((IData)(vlSelfRef.tb_datapath__DOT__u_bin_to_gray__DOT__gray_data_o) 
                                            >> 6U)) 
                                     | (1U & VL_REDXOR_32(
                                                          (3U 
                                                           & ((IData)(vlSelfRef.tb_datapath__DOT__u_bin_to_gray__DOT__gray_data_o) 
                                                              >> 6U))))) 
                                    << 6U) | (((2U 
                                                & (VL_REDXOR_32(
                                                                (7U 
                                                                 & ((IData)(vlSelfRef.tb_datapath__DOT__u_bin_to_gray__DOT__gray_data_o) 
                                                                    >> 5U))) 
                                                   << 1U)) 
                                               | (1U 
                                                  & VL_REDXOR_32(
                                                                 (0x0000000fU 
                                                                  & ((IData)(vlSelfRef.tb_datapath__DOT__u_bin_to_gray__DOT__gray_data_o) 
                                                                     >> 4U))))) 
                                              << 4U)) 
                                  | ((((2U & (VL_REDXOR_32(
                                                           (0x0000001fU 
                                                            & ((IData)(vlSelfRef.tb_datapath__DOT__u_bin_to_gray__DOT__gray_data_o) 
                                                               >> 3U))) 
                                              << 1U)) 
                                       | (1U & VL_REDXOR_32(
                                                            (0x0000003fU 
                                                             & ((IData)(vlSelfRef.tb_datapath__DOT__u_bin_to_gray__DOT__gray_data_o) 
                                                                >> 2U))))) 
                                      << 2U) | ((2U 
                                                 & (VL_REDXOR_32(
                                                                 (0x0000007fU 
                                                                  & ((IData)(vlSelfRef.tb_datapath__DOT__u_bin_to_gray__DOT__gray_data_o) 
                                                                     >> 1U))) 
                                                    << 1U)) 
                                                | (1U 
                                                   & VL_REDXOR_8(vlSelfRef.tb_datapath__DOT__u_bin_to_gray__DOT__gray_data_o))))));
            VL_STOP_MT("tb_datapath.sv", 54, "", false);
        }
        tb_datapath__DOT__unnamedblk1__DOT__value = 
            ((IData)(1U) + tb_datapath__DOT__unnamedblk1__DOT__value);
    }
    tb_datapath__DOT__unnamedblk2__DOT__port = 0U;
    while (VL_GTS_III(32, 4U, tb_datapath__DOT__unnamedblk2__DOT__port)) {
        vlSelfRef.tb_datapath__DOT__select = (3U & tb_datapath__DOT__unnamedblk2__DOT__port);
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "tb_datapath.sv", 
                                             59);
        if (VL_UNLIKELY((((IData)(vlSelfRef.tb_datapath__DOT__u_mux__DOT__data_o) 
                          != (0x000000ffU & (vlSelfRef.tb_datapath__DOT__mux_data 
                                             >> (0x0000001fU 
                                                 & (tb_datapath__DOT__unnamedblk2__DOT__port 
                                                    << 3U)))))))) {
            VL_WRITEF_NX("[%0t] %%Fatal: tb_datapath.sv:61: Assertion failed in %m: Mux selected wrong data for port %0d\n",4, 'M',vlSymsp->name(),"tb_datapath.unnamedblk2", 'T',-9
                         , '#',64,VL_TIME_UNITED_Q(1000)
                         , '~',32,tb_datapath__DOT__unnamedblk2__DOT__port);
            VL_STOP_MT("tb_datapath.sv", 61, "", false);
        }
        if (VL_UNLIKELY((((IData)(vlSelfRef.tb_datapath__DOT__demux_valid) 
                          != (0x0000000fU & VL_SHIFTL_III(4,4,32, (IData)(1U), tb_datapath__DOT__unnamedblk2__DOT__port)))))) {
            VL_WRITEF_NX("[%0t] %%Fatal: tb_datapath.sv:63: Assertion failed in %m: Demux valid is not one-hot for port %0d: %b\n",5, 'M',vlSymsp->name(),"tb_datapath.unnamedblk2", 'T',-9
                         , '#',64,VL_TIME_UNITED_Q(1000)
                         , '~',32,tb_datapath__DOT__unnamedblk2__DOT__port
                         , '#',4,(IData)(vlSelfRef.tb_datapath__DOT__demux_valid));
            VL_STOP_MT("tb_datapath.sv", 63, "", false);
        }
        if (VL_UNLIKELY((((0x000000ffU & vlSelfRef.tb_datapath__DOT____Vcellout__u_demux__data_o) 
                          != ((0U == tb_datapath__DOT__unnamedblk2__DOT__port)
                               ? (0x000000ffU & (vlSelfRef.tb_datapath__DOT__mux_data 
                                                 >> 
                                                 (0x0000001fU 
                                                  & (tb_datapath__DOT__unnamedblk2__DOT__port 
                                                     << 3U))))
                               : 0U))))) {
            VL_WRITEF_NX("[%0t] %%Fatal: tb_datapath.sv:66: Assertion failed in %m: Demux data mismatch for selected port %0d, output 0\n",4, 'M',vlSymsp->name(),"tb_datapath.unnamedblk2.unnamedblk3", 'T',-9
                         , '#',64,VL_TIME_UNITED_Q(1000)
                         , '~',32,tb_datapath__DOT__unnamedblk2__DOT__port);
            VL_STOP_MT("tb_datapath.sv", 66, "", false);
        }
        if (VL_UNLIKELY((((0x000000ffU & (vlSelfRef.tb_datapath__DOT____Vcellout__u_demux__data_o 
                                          >> 8U)) != 
                          ((1U == tb_datapath__DOT__unnamedblk2__DOT__port)
                            ? (0x000000ffU & (vlSelfRef.tb_datapath__DOT__mux_data 
                                              >> (0x0000001fU 
                                                  & (tb_datapath__DOT__unnamedblk2__DOT__port 
                                                     << 3U))))
                            : 0U))))) {
            VL_WRITEF_NX("[%0t] %%Fatal: tb_datapath.sv:66: Assertion failed in %m: Demux data mismatch for selected port %0d, output 1\n",4, 'M',vlSymsp->name(),"tb_datapath.unnamedblk2.unnamedblk3", 'T',-9
                         , '#',64,VL_TIME_UNITED_Q(1000)
                         , '~',32,tb_datapath__DOT__unnamedblk2__DOT__port);
            VL_STOP_MT("tb_datapath.sv", 66, "", false);
        }
        if (VL_UNLIKELY((((0x000000ffU & (vlSelfRef.tb_datapath__DOT____Vcellout__u_demux__data_o 
                                          >> 0x10U)) 
                          != ((2U == tb_datapath__DOT__unnamedblk2__DOT__port)
                               ? (0x000000ffU & (vlSelfRef.tb_datapath__DOT__mux_data 
                                                 >> 
                                                 (0x0000001fU 
                                                  & (tb_datapath__DOT__unnamedblk2__DOT__port 
                                                     << 3U))))
                               : 0U))))) {
            VL_WRITEF_NX("[%0t] %%Fatal: tb_datapath.sv:66: Assertion failed in %m: Demux data mismatch for selected port %0d, output 2\n",4, 'M',vlSymsp->name(),"tb_datapath.unnamedblk2.unnamedblk3", 'T',-9
                         , '#',64,VL_TIME_UNITED_Q(1000)
                         , '~',32,tb_datapath__DOT__unnamedblk2__DOT__port);
            VL_STOP_MT("tb_datapath.sv", 66, "", false);
        }
        if (VL_UNLIKELY((((vlSelfRef.tb_datapath__DOT____Vcellout__u_demux__data_o 
                           >> 0x18U) != ((3U == tb_datapath__DOT__unnamedblk2__DOT__port)
                                          ? (0x000000ffU 
                                             & (vlSelfRef.tb_datapath__DOT__mux_data 
                                                >> 
                                                (0x0000001fU 
                                                 & (tb_datapath__DOT__unnamedblk2__DOT__port 
                                                    << 3U))))
                                          : 0U))))) {
            VL_WRITEF_NX("[%0t] %%Fatal: tb_datapath.sv:66: Assertion failed in %m: Demux data mismatch for selected port %0d, output 3\n",4, 'M',vlSymsp->name(),"tb_datapath.unnamedblk2.unnamedblk3", 'T',-9
                         , '#',64,VL_TIME_UNITED_Q(1000)
                         , '~',32,tb_datapath__DOT__unnamedblk2__DOT__port);
            VL_STOP_MT("tb_datapath.sv", 66, "", false);
        }
        tb_datapath__DOT__unnamedblk2__DOT__port = 
            ((IData)(1U) + tb_datapath__DOT__unnamedblk2__DOT__port);
    }
    VL_WRITEF_NX("PASS: tb_datapath (256 Gray-code round trips, mux/demux ports)\n",0);
    VL_FINISH_MT("tb_datapath.sv", 72, "");
    co_return;
}

bool Vtb_datapath___024root___trigger_anySet__ico(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root___trigger_anySet__ico\n"); );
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

bool Vtb_datapath___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root___trigger_anySet__act\n"); );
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

void Vtb_datapath___024root___trigger_orInto__act_vec_vec(VlUnpacked<QData/*63:0*/, 1> &out, const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root___trigger_orInto__act_vec_vec\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = (out[n] | in[n]);
        n = ((IData)(1U) + n);
    } while ((0U >= n));
}

void Vtb_datapath___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 1> &out) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root___trigger_clear__act\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = 0ULL;
        n = ((IData)(1U) + n);
    } while ((1U > n));
}

#ifdef VL_DEBUG
void Vtb_datapath___024root___eval_debug_assertions(Vtb_datapath___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_datapath___024root___eval_debug_assertions\n"); );
    Vtb_datapath__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
