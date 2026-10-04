// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_soc_extra.h for the primary calling header

#include "Vtb_soc_extra__pch.h"

VlCoroutine Vtb_soc_extra___024root___eval_initial__TOP__Vtiming__0(Vtb_soc_extra___024root* vlSelf);

void Vtb_soc_extra___024root___eval_initial(Vtb_soc_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_soc_extra___024root___eval_initial\n"); );
    Vtb_soc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_soc_extra___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    vlSelfRef.__Vm_traceActivity[1U] = 1U;
}

void Vtb_soc_extra___024root___eval_sample(Vtb_soc_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_soc_extra___024root___eval_sample\n"); );
    Vtb_soc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_soc_extra___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

bool Vtb_soc_extra___024root___eval_ico(Vtb_soc_extra___024root* vlSelf, CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_soc_extra___024root___eval_ico\n"); );
    Vtb_soc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VicoTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VicoTriggered[0U]) 
                                     | (IData)((IData)(firstIteration)));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_soc_extra___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
    }
#endif
    return (0U);
}

void Vtb_soc_extra___024root___trigger_orInto__act_vec_vec(VlUnpacked<QData/*63:0*/, 1> &out, const VlUnpacked<QData/*63:0*/, 1> &in);
#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_soc_extra___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG
bool Vtb_soc_extra___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in);
void Vtb_soc_extra___024root___act_sequent__TOP__0(Vtb_soc_extra___024root* vlSelf);

bool Vtb_soc_extra___024root___eval_act(Vtb_soc_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_soc_extra___024root___eval_act\n"); );
    Vtb_soc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VactExecute;
    // Body
    {
        // Inlined CFunc: _eval_triggers_vec__act
        vlSelfRef.__VactTriggered[0U] = (QData)((IData)(vlSelfRef.__VdlySched.awaitingCurrentTime()));
    }
    Vtb_soc_extra___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VactTriggered, vlSelfRef.__VactTriggeredAcc);
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_soc_extra___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
    }
#endif
    Vtb_soc_extra___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VnbaTriggered, vlSelfRef.__VactTriggered);
    __VactExecute = Vtb_soc_extra___024root___trigger_anySet__act(vlSelfRef.__VactTriggered);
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
                Vtb_soc_extra___024root___act_sequent__TOP__0(vlSelf);
                vlSelfRef.__Vm_traceActivity[3U] = 1U;
            }
        }
    }
    return (__VactExecute);
}

bool Vtb_soc_extra___024root___eval_inact(Vtb_soc_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_soc_extra___024root___eval_inact\n"); );
    Vtb_soc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VinactExecute;
    // Body
    __VinactExecute = vlSelfRef.__VdlySched.awaitingZeroDelay();
    if (__VinactExecute) {
        VL_FATAL_MT("tb_soc_extra.sv", 3, "", "ZERODLY: Design Verilated with '--no-sched-zero-delay', but #0 delay executed at runtime");
    }
    return (__VinactExecute);
}

void Vtb_soc_extra___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 1> &out);

bool Vtb_soc_extra___024root___eval_nba(Vtb_soc_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_soc_extra___024root___eval_nba\n"); );
    Vtb_soc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = Vtb_soc_extra___024root___trigger_anySet__act(vlSelfRef.__VnbaTriggered);
    if (__VnbaExecute) {
        {
            // Inlined CFunc: _eval_body__nba
            if ((1ULL & vlSelfRef.__VnbaTriggered[0U])) {
                Vtb_soc_extra___024root___act_sequent__TOP__0(vlSelf);
                vlSelfRef.__Vm_traceActivity[4U] = 1U;
            }
        }
        Vtb_soc_extra___024root___trigger_clear__act(vlSelfRef.__VnbaTriggered);
    }
    return (__VnbaExecute);
}

bool Vtb_soc_extra___024root___eval_obs(Vtb_soc_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_soc_extra___024root___eval_obs\n"); );
    Vtb_soc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vtb_soc_extra___024root___eval_react(Vtb_soc_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_soc_extra___024root___eval_react\n"); );
    Vtb_soc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

void Vtb_soc_extra___024root___eval_postponed(Vtb_soc_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_soc_extra___024root___eval_postponed\n"); );
    Vtb_soc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

extern const VlUnpacked<CData/*1:0*/, 16> Vtb_soc_extra__ConstPool__TABLE_1;

VlCoroutine Vtb_soc_extra___024root___eval_initial__TOP__Vtiming__0(Vtb_soc_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_soc_extra___024root___eval_initial__TOP__Vtiming__0\n"); );
    Vtb_soc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSymsp->_vm_contextp__->dumpfile("wave.vcd"s);
    vlSymsp->_traceDumpOpen();
    vlSelfRef.tb_soc_extra__DOT__address = 0x00011234U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_soc_extra.sv", 
                                         43);
    vlSelfRef.__Vm_traceActivity[2U] = 1U;
    if (VL_UNLIKELY(((((((2U != (IData)(vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__cs_o)) 
                         | (0U >= (7U & VL_COUNTONES_I((IData)(vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__cs_match))))) 
                        | (1U < (7U & VL_COUNTONES_I((IData)(vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__cs_match))))) 
                       | (1U != Vtb_soc_extra__ConstPool__TABLE_1
                          [vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__cs_o])) 
                      | (0x00001234U != vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__addr_offset_o))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_soc_extra.sv:46: Assertion failed in %m: Static address decode mismatch: cs=%b slave=%0d offset=%h\n",6, 'M',vlSymsp->name(),"tb_soc_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000)
                     , '#',4,(IData)(vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__cs_o)
                     , '#',2,Vtb_soc_extra__ConstPool__TABLE_1
                     [vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__cs_o]
                     , '#',32,vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__addr_offset_o);
        VL_STOP_MT("tb_soc_extra.sv", 46, "", false);
    }
    vlSelfRef.tb_soc_extra__DOT__base_addresses[0U] = 0x10000000U;
    vlSelfRef.tb_soc_extra__DOT__base_addresses[1U] = 0x20000000U;
    vlSelfRef.tb_soc_extra__DOT__base_addresses[2U] = 0x30000000U;
    vlSelfRef.tb_soc_extra__DOT__base_addresses[3U] = 0x40000000U;
    vlSelfRef.tb_soc_extra__DOT__address_masks[0U] = 0xf0000000U;
    vlSelfRef.tb_soc_extra__DOT__address_masks[1U] = 0xf0000000U;
    vlSelfRef.tb_soc_extra__DOT__address_masks[2U] = 0xf0000000U;
    vlSelfRef.tb_soc_extra__DOT__address_masks[3U] = 0xf0000000U;
    vlSelfRef.tb_soc_extra__DOT__address = 0x20000456U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_soc_extra.sv", 
                                         57);
    vlSelfRef.__Vm_traceActivity[2U] = 1U;
    if (VL_UNLIKELY(((((((2U != ((((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_215) 
                                   << 3U) | ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_214) 
                                             << 2U)) 
                                 | (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_213) 
                                     << 1U) | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_212)))) 
                         | (0U >= (7U & ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_212) 
                                         + ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_213) 
                                            + ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_215) 
                                               + (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_214))))))) 
                        | (1U < (7U & ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_212) 
                                       + ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_213) 
                                          + ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_215) 
                                             + (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_214))))))) 
                       | (1U != Vtb_soc_extra__ConstPool__TABLE_1
                          [((((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_215) 
                              << 3U) | ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_214) 
                                        << 2U)) | (
                                                   ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_213) 
                                                    << 1U) 
                                                   | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_212)))])) 
                      | (0x00000456U != vlSelfRef.tb_soc_extra__DOT__u_dynamic_decoder__DOT__addr_offset_o))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_soc_extra.sv:60: Assertion failed in %m: Dynamic address decode mismatch: cs=%b slave=%0d offset=%h\n",6, 'M',vlSymsp->name(),"tb_soc_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000)
                     , '#',4,((((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_215) 
                                << 3U) | ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_214) 
                                          << 2U)) | 
                              (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_213) 
                                << 1U) | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_212)))
                     , '#',2,Vtb_soc_extra__ConstPool__TABLE_1
                     [((((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_215) 
                         << 3U) | ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_214) 
                                   << 2U)) | (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_213) 
                                               << 1U) 
                                              | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_212)))]
                     , '#',32,vlSelfRef.tb_soc_extra__DOT__u_dynamic_decoder__DOT__addr_offset_o);
        VL_STOP_MT("tb_soc_extra.sv", 60, "", false);
    }
    vlSelfRef.tb_soc_extra__DOT__address = 0x50000000U;
    co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                         nullptr, "tb_soc_extra.sv", 
                                         64);
    vlSelfRef.__Vm_traceActivity[2U] = 1U;
    if (VL_UNLIKELY((((0U < (7U & ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_212) 
                                   + ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_213) 
                                      + ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_215) 
                                         + (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_214)))))) 
                      | (0U != ((((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_215) 
                                  << 3U) | ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_214) 
                                            << 2U)) 
                                | (((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_213) 
                                    << 1U) | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_212)))))))) {
        VL_WRITEF_NX("[%0t] %%Fatal: tb_soc_extra.sv:66: Assertion failed in %m: Dynamic address decoder matched an unmapped address\n",3, 'M',vlSymsp->name(),"tb_soc_extra", 'T',-9
                     , '#',64,VL_TIME_UNITED_Q(1000));
        VL_STOP_MT("tb_soc_extra.sv", 66, "", false);
    }
    VL_WRITEF_NX("PASS: tb_soc_extra (static and runtime-configurable address decoders)\n",0);
    VL_FINISH_MT("tb_soc_extra.sv", 69, "");
    vlSelfRef.__Vm_traceActivity[2U] = 1U;
    co_return;
}

bool Vtb_soc_extra___024root___trigger_anySet__ico(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_soc_extra___024root___trigger_anySet__ico\n"); );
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

bool Vtb_soc_extra___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_soc_extra___024root___trigger_anySet__act\n"); );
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

void Vtb_soc_extra___024root___act_sequent__TOP__0(Vtb_soc_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_soc_extra___024root___act_sequent__TOP__0\n"); );
    Vtb_soc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*2:0*/ __VdfgRegularize_h6e95ff9d_0_216;
    __VdfgRegularize_h6e95ff9d_0_216 = 0;
    CData/*1:0*/ __VdfgRegularize_h6e95ff9d_0_217;
    __VdfgRegularize_h6e95ff9d_0_217 = 0;
    // Body
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_212 = ((vlSelfRef.tb_soc_extra__DOT__address 
                                                   & vlSelfRef.tb_soc_extra__DOT__address_masks[0U]) 
                                                  == 
                                                  (vlSelfRef.tb_soc_extra__DOT__address_masks[0U] 
                                                   & vlSelfRef.tb_soc_extra__DOT__base_addresses[0U]));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_213 = ((vlSelfRef.tb_soc_extra__DOT__address 
                                                   & vlSelfRef.tb_soc_extra__DOT__address_masks[1U]) 
                                                  == 
                                                  (vlSelfRef.tb_soc_extra__DOT__address_masks[1U] 
                                                   & vlSelfRef.tb_soc_extra__DOT__base_addresses[1U]));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_214 = ((vlSelfRef.tb_soc_extra__DOT__address 
                                                   & vlSelfRef.tb_soc_extra__DOT__address_masks[2U]) 
                                                  == 
                                                  (vlSelfRef.tb_soc_extra__DOT__address_masks[2U] 
                                                   & vlSelfRef.tb_soc_extra__DOT__base_addresses[2U]));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_215 = ((vlSelfRef.tb_soc_extra__DOT__address 
                                                   & vlSelfRef.tb_soc_extra__DOT__address_masks[3U]) 
                                                  == 
                                                  (vlSelfRef.tb_soc_extra__DOT__address_masks[3U] 
                                                   & vlSelfRef.tb_soc_extra__DOT__base_addresses[3U]));
    vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__cs_match 
        = ((((0x00030000U == (0xffff0000U & vlSelfRef.tb_soc_extra__DOT__address)) 
             << 3U) | ((0x00020000U == (0xffff0000U 
                                        & vlSelfRef.tb_soc_extra__DOT__address)) 
                       << 2U)) | (((0x00010000U == 
                                    (0xffff0000U & vlSelfRef.tb_soc_extra__DOT__address)) 
                                   << 1U) | (0U == 
                                             (0xffff0000U 
                                              & vlSelfRef.tb_soc_extra__DOT__address))));
    vlSelfRef.tb_soc_extra__DOT__u_dynamic_decoder__DOT__addr_offset_o 
        = ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_215)
            ? (vlSelfRef.tb_soc_extra__DOT__address 
               - vlSelfRef.tb_soc_extra__DOT__base_addresses[3U])
            : ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_214)
                ? (vlSelfRef.tb_soc_extra__DOT__address 
                   - vlSelfRef.tb_soc_extra__DOT__base_addresses[2U])
                : ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_213)
                    ? (vlSelfRef.tb_soc_extra__DOT__address 
                       - vlSelfRef.tb_soc_extra__DOT__base_addresses[1U])
                    : ((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_212)
                        ? (vlSelfRef.tb_soc_extra__DOT__address 
                           - vlSelfRef.tb_soc_extra__DOT__base_addresses[0U])
                        : vlSelfRef.tb_soc_extra__DOT__address))));
    __VdfgRegularize_h6e95ff9d_0_217 = (((0x00030000U 
                                          == (0xffff0000U 
                                              & vlSelfRef.tb_soc_extra__DOT__address)) 
                                         << 1U) | (1U 
                                                   & ((IData)(vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__cs_match) 
                                                      >> 2U)));
    __VdfgRegularize_h6e95ff9d_0_216 = (((IData)(__VdfgRegularize_h6e95ff9d_0_217) 
                                         << 1U) | (1U 
                                                   & ((IData)(vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__cs_match) 
                                                      >> 1U)));
    vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__cs_o 
        = ((1U < (7U & VL_COUNTONES_I((IData)(vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__cs_match))))
            ? (((IData)(__VdfgRegularize_h6e95ff9d_0_216) 
                << 1U) | (1U & (IData)(vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__cs_match)))
            : (IData)(vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__cs_match));
    vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__addr_offset_o 
        = ((8U & (IData)(vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__cs_o))
            ? (vlSelfRef.tb_soc_extra__DOT__address 
               - (IData)(0x00030000U)) : ((4U & (IData)(vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__cs_o))
                                           ? (vlSelfRef.tb_soc_extra__DOT__address 
                                              - (IData)(0x00020000U))
                                           : ((2U & (IData)(vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__cs_o))
                                               ? (vlSelfRef.tb_soc_extra__DOT__address 
                                                  - (IData)(0x00010000U))
                                               : (vlSelfRef.tb_soc_extra__DOT__address 
                                                  & (- (IData)(
                                                               (1U 
                                                                & (IData)(vlSelfRef.tb_soc_extra__DOT__u_static_decoder__DOT__cs_o))))))));
}

void Vtb_soc_extra___024root___trigger_orInto__act_vec_vec(VlUnpacked<QData/*63:0*/, 1> &out, const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_soc_extra___024root___trigger_orInto__act_vec_vec\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = (out[n] | in[n]);
        n = ((IData)(1U) + n);
    } while ((0U >= n));
}

void Vtb_soc_extra___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 1> &out) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_soc_extra___024root___trigger_clear__act\n"); );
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
void Vtb_soc_extra___024root___eval_debug_assertions(Vtb_soc_extra___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_soc_extra___024root___eval_debug_assertions\n"); );
    Vtb_soc_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
