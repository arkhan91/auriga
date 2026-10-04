// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_async_ff.h for the primary calling header

#ifndef VERILATED_VTB_ASYNC_FF___024ROOT_H_
#define VERILATED_VTB_ASYNC_FF___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vtb_async_ff__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_async_ff___024root final {
  public:

    // DESIGN-SPECIFIC STATE
    CData/*0:0*/ tb_async_ff__DOT__wclk;
    CData/*0:0*/ tb_async_ff__DOT__rclk;
    CData/*0:0*/ tb_async_ff__DOT__warst_n;
    CData/*0:0*/ tb_async_ff__DOT__rarst_n;
    CData/*7:0*/ tb_async_ff__DOT__stream_in;
    CData/*7:0*/ tb_async_ff__DOT__u_async_ff__DOT__sync_w;
    SData/*15:0*/ tb_async_ff__DOT__u_async_ff__DOT__sync_q;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_async_ff__DOT__warst_n__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_async_ff__DOT__wclk__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_async_ff__DOT__rarst_n__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_async_ff__DOT__rclk__0;
    IData/*31:0*/ __Vi;
    VlUnpacked<QData/*63:0*/, 1> __VstlTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VicoTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VactTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VactTriggeredAcc;
    VlUnpacked<QData/*63:0*/, 1> __VnbaTriggered;
    VlDelayScheduler __VdlySched;
    VlTriggerScheduler __VtrigSched_h9dd53966__0;

    // INTERNAL VARIABLES
    Vtb_async_ff__Syms* vlSymsp;
    const char* vlNamep;

    // CONSTRUCTORS
    Vtb_async_ff___024root(Vtb_async_ff__Syms* symsp, const char* namep);
    ~Vtb_async_ff___024root();
    VL_UNCOPYABLE(Vtb_async_ff___024root);

    // INTERNAL METHODS
};


#endif  // guard
