// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_utility_extra.h for the primary calling header

#ifndef VERILATED_VTB_UTILITY_EXTRA___024ROOT_H_
#define VERILATED_VTB_UTILITY_EXTRA___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vtb_utility_extra__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_utility_extra___024root final {
  public:

    // DESIGN-SPECIFIC STATE
    CData/*0:0*/ tb_utility_extra__DOT__clk;
    CData/*0:0*/ tb_utility_extra__DOT__arst_n;
    CData/*0:0*/ tb_utility_extra__DOT__enable;
    CData/*7:0*/ tb_utility_extra__DOT__u_lfsr_poly_07__DOT__state_q;
    CData/*0:0*/ tb_utility_extra__DOT__u_lfsr_poly_07__DOT__feedback;
    CData/*7:0*/ tb_utility_extra__DOT__u_lfsr_poly_1d__DOT__state_q;
    CData/*0:0*/ tb_utility_extra__DOT__u_lfsr_poly_1d__DOT__feedback;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_utility_extra__DOT__arst_n__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_utility_extra__DOT__clk__0;
    IData/*31:0*/ __Vi;
    VlUnpacked<QData/*63:0*/, 1> __VstlTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VicoTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VactTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VactTriggeredAcc;
    VlUnpacked<QData/*63:0*/, 1> __VnbaTriggered;
    VlUnpacked<CData/*0:0*/, 2> __Vm_traceActivity;
    VlDelayScheduler __VdlySched;
    VlTriggerScheduler __VtrigSched_h669775aa__0;

    // INTERNAL VARIABLES
    Vtb_utility_extra__Syms* vlSymsp;
    const char* vlNamep;

    // CONSTRUCTORS
    Vtb_utility_extra___024root(Vtb_utility_extra__Syms* symsp, const char* namep);
    ~Vtb_utility_extra___024root();
    VL_UNCOPYABLE(Vtb_utility_extra___024root);

    // INTERNAL METHODS
};


#endif  // guard
