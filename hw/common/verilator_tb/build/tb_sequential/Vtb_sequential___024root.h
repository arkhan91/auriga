// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_sequential.h for the primary calling header

#ifndef VERILATED_VTB_SEQUENTIAL___024ROOT_H_
#define VERILATED_VTB_SEQUENTIAL___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vtb_sequential__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_sequential___024root final {
  public:

    // DESIGN-SPECIFIC STATE
    CData/*0:0*/ tb_sequential__DOT__clk;
    CData/*0:0*/ tb_sequential__DOT__arst_n;
    CData/*0:0*/ tb_sequential__DOT__counter_enable;
    CData/*0:0*/ tb_sequential__DOT__sync_input;
    CData/*2:0*/ tb_sequential__DOT__u_sync_ff__DOT__sync_q;
    CData/*2:0*/ tb_sequential__DOT__u_sync_ff__DOT__sync_d;
    CData/*3:0*/ tb_sequential__DOT__u_counter__DOT__cnt_d;
    CData/*3:0*/ tb_sequential__DOT__u_counter__DOT__cnt_q;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_sequential__DOT__arst_n__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_sequential__DOT__clk__0;
    IData/*31:0*/ __Vi;
    VlUnpacked<QData/*63:0*/, 1> __VstlTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VicoTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VactTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VactTriggeredAcc;
    VlUnpacked<QData/*63:0*/, 1> __VnbaTriggered;
    VlUnpacked<CData/*0:0*/, 2> __Vm_traceActivity;
    VlDelayScheduler __VdlySched;
    VlTriggerScheduler __VtrigSched_haa3ee7d5__0;

    // INTERNAL VARIABLES
    Vtb_sequential__Syms* vlSymsp;
    const char* vlNamep;

    // CONSTRUCTORS
    Vtb_sequential___024root(Vtb_sequential__Syms* symsp, const char* namep);
    ~Vtb_sequential___024root();
    VL_UNCOPYABLE(Vtb_sequential___024root);

    // INTERNAL METHODS
};


#endif  // guard
