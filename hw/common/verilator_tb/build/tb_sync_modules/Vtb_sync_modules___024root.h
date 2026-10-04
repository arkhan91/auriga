// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_sync_modules.h for the primary calling header

#ifndef VERILATED_VTB_SYNC_MODULES___024ROOT_H_
#define VERILATED_VTB_SYNC_MODULES___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vtb_sync_modules__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_sync_modules___024root final {
  public:

    // DESIGN-SPECIFIC STATE
    CData/*0:0*/ tb_sync_modules__DOT__wclk;
    CData/*0:0*/ tb_sync_modules__DOT__rclk;
    CData/*0:0*/ tb_sync_modules__DOT__sync_clk;
    CData/*0:0*/ tb_sync_modules__DOT__edge_clk;
    CData/*0:0*/ tb_sync_modules__DOT__warst_n;
    CData/*0:0*/ tb_sync_modules__DOT__rarst_n;
    CData/*0:0*/ tb_sync_modules__DOT__sync_arst_n;
    CData/*0:0*/ tb_sync_modules__DOT__edge_arst_n;
    CData/*7:0*/ tb_sync_modules__DOT__async_data_in;
    CData/*0:0*/ tb_sync_modules__DOT__sync_data_in;
    CData/*0:0*/ tb_sync_modules__DOT__edge_data_in;
    CData/*0:0*/ tb_sync_modules__DOT__u_edge_detector__DOT__data_stream_q;
    CData/*1:0*/ tb_sync_modules__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q;
    CData/*1:0*/ tb_sync_modules__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_d;
    CData/*1:0*/ tb_sync_modules__DOT__u_sync_ff__DOT__sync_q;
    CData/*1:0*/ tb_sync_modules__DOT__u_sync_ff__DOT__sync_d;
    CData/*7:0*/ tb_sync_modules__DOT__u_async_ff__DOT__sync_w;
    SData/*15:0*/ tb_sync_modules__DOT__u_async_ff__DOT__sync_q;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_sync_modules__DOT__edge_arst_n__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_sync_modules__DOT__edge_clk__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_sync_modules__DOT__sync_arst_n__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_sync_modules__DOT__sync_clk__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_sync_modules__DOT__warst_n__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_sync_modules__DOT__wclk__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_sync_modules__DOT__rarst_n__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_sync_modules__DOT__rclk__0;
    IData/*31:0*/ __Vi;
    VlUnpacked<QData/*63:0*/, 1> __VstlTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VicoTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VactTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VactTriggeredAcc;
    VlUnpacked<QData/*63:0*/, 1> __VnbaTriggered;
    VlUnpacked<CData/*0:0*/, 5> __Vm_traceActivity;
    VlDelayScheduler __VdlySched;
    VlTriggerScheduler __VtrigSched_h542a20e4__0;
    VlTriggerScheduler __VtrigSched_hce8bef44__0;
    VlTriggerScheduler __VtrigSched_hdb7f3314__0;
    VlTriggerScheduler __VtrigSched_h26c1e9c6__0;
    VlTriggerScheduler __VtrigSched_hdb7f31bd__0;
    VlTriggerScheduler __VtrigSched_h26c1ea7b__0;

    // INTERNAL VARIABLES
    Vtb_sync_modules__Syms* vlSymsp;
    const char* vlNamep;

    // CONSTRUCTORS
    Vtb_sync_modules___024root(Vtb_sync_modules__Syms* symsp, const char* namep);
    ~Vtb_sync_modules___024root();
    VL_UNCOPYABLE(Vtb_sync_modules___024root);

    // INTERNAL METHODS
};


#endif  // guard
