// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_arbiter_extra.h for the primary calling header

#ifndef VERILATED_VTB_ARBITER_EXTRA___024ROOT_H_
#define VERILATED_VTB_ARBITER_EXTRA___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vtb_arbiter_extra__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_arbiter_extra___024root final {
  public:

    // DESIGN-SPECIFIC STATE
    CData/*0:0*/ tb_arbiter_extra__DOT__clk;
    CData/*0:0*/ tb_arbiter_extra__DOT__arst_n;
    CData/*0:0*/ tb_arbiter_extra__DOT__load;
    CData/*0:0*/ tb_arbiter_extra__DOT__count_up;
    CData/*3:0*/ tb_arbiter_extra__DOT__load_data;
    CData/*3:0*/ tb_arbiter_extra__DOT__requests;
    CData/*0:0*/ tb_arbiter_extra__DOT__grant_valid;
    CData/*1:0*/ tb_arbiter_extra__DOT__u_arbiter__DOT__rr_ptr_d;
    CData/*1:0*/ tb_arbiter_extra__DOT__u_arbiter__DOT__rr_ptr_q;
    CData/*3:0*/ tb_arbiter_extra__DOT__u_arbiter__DOT__arbiter_grant;
    CData/*4:0*/ tb_arbiter_extra__DOT__u_counter__DOT__cnt_d;
    CData/*4:0*/ tb_arbiter_extra__DOT__u_counter__DOT__cnt_q;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_arbiter_extra__DOT__arst_n__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_arbiter_extra__DOT__clk__0;
    IData/*31:0*/ __Vi;
    VlUnpacked<CData/*2:0*/, 4> tb_arbiter_extra__DOT__weights;
    VlUnpacked<CData/*2:0*/, 4> tb_arbiter_extra__DOT____Vcellinp__u_arbiter__priority_p_i;
    VlUnpacked<QData/*63:0*/, 1> __VstlTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VicoTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VactTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VactTriggeredAcc;
    VlUnpacked<QData/*63:0*/, 1> __VnbaTriggered;
    VlUnpacked<CData/*0:0*/, 4> __Vm_traceActivity;
    VlDelayScheduler __VdlySched;
    VlTriggerScheduler __VtrigSched_hc1b4503f__0;

    // INTERNAL VARIABLES
    Vtb_arbiter_extra__Syms* vlSymsp;
    const char* vlNamep;

    // CONSTRUCTORS
    Vtb_arbiter_extra___024root(Vtb_arbiter_extra__Syms* symsp, const char* namep);
    ~Vtb_arbiter_extra___024root();
    VL_UNCOPYABLE(Vtb_arbiter_extra___024root);

    // INTERNAL METHODS
};


#endif  // guard
