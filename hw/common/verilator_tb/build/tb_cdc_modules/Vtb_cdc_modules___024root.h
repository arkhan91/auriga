// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_cdc_modules.h for the primary calling header

#ifndef VERILATED_VTB_CDC_MODULES___024ROOT_H_
#define VERILATED_VTB_CDC_MODULES___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vtb_cdc_modules__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_cdc_modules___024root final {
  public:

    // DESIGN-SPECIFIC STATE
    CData/*0:0*/ tb_cdc_modules__DOT__wclk;
    CData/*0:0*/ tb_cdc_modules__DOT__rclk;
    CData/*0:0*/ tb_cdc_modules__DOT__warst_n;
    CData/*0:0*/ tb_cdc_modules__DOT__rarst_n;
    CData/*3:0*/ tb_cdc_modules__DOT__write_pointer;
    CData/*0:0*/ tb_cdc_modules__DOT__pulse_src;
    CData/*0:0*/ tb_cdc_modules__DOT__req_src;
    CData/*7:0*/ tb_cdc_modules__DOT__data_src;
    CData/*0:0*/ tb_cdc_modules__DOT__resp_dst;
    CData/*0:0*/ tb_cdc_modules__DOT__data_valid_src;
    CData/*7:0*/ tb_cdc_modules__DOT__stable_data_src;
    CData/*0:0*/ tb_cdc_modules__DOT__stable_data_seen;
    CData/*7:0*/ tb_cdc_modules__DOT__stable_data_observed;
    CData/*7:0*/ tb_cdc_modules__DOT__u_data_stable__DOT__data_captured_q;
    CData/*0:0*/ tb_cdc_modules__DOT__u_data_stable__DOT__data_valid_level_q;
    CData/*1:0*/ tb_cdc_modules__DOT__u_data_stable__DOT__valid_sync_q;
    CData/*7:0*/ tb_cdc_modules__DOT__u_data_stable__DOT__data_stable_q;
    CData/*2:0*/ tb_cdc_modules__DOT__u_data_stable__DOT__stab_count_q;
    CData/*1:0*/ tb_cdc_modules__DOT__u_handshake__DOT__req_sync_q;
    CData/*1:0*/ tb_cdc_modules__DOT__u_handshake__DOT__resp_sync_q;
    CData/*7:0*/ tb_cdc_modules__DOT__u_handshake__DOT__data_stable_q;
    CData/*0:0*/ tb_cdc_modules__DOT__u_pulse_sync__DOT__pulse_level_q;
    CData/*2:0*/ tb_cdc_modules__DOT__u_pulse_sync__DOT__pulse_hold_count_q;
    CData/*1:0*/ tb_cdc_modules__DOT__u_pulse_sync__DOT__sync_chain_q;
    CData/*0:0*/ tb_cdc_modules__DOT__u_pulse_sync__DOT__pulse_prev_q;
    CData/*3:0*/ tb_cdc_modules__DOT__u_gray_ptr__DOT__rptr_binary;
    CData/*3:0*/ tb_cdc_modules__DOT__u_gray_ptr__DOT__rptr_gray;
    CData/*1:0*/ __Vdly__tb_cdc_modules__DOT__u_data_stable__DOT__valid_sync_q;
    CData/*2:0*/ __Vdly__tb_cdc_modules__DOT__u_data_stable__DOT__stab_count_q;
    CData/*1:0*/ __Vdly__tb_cdc_modules__DOT__u_pulse_sync__DOT__sync_chain_q;
    CData/*1:0*/ __Vdly__tb_cdc_modules__DOT__u_handshake__DOT__resp_sync_q;
    CData/*0:0*/ __Vdly__tb_cdc_modules__DOT__u_pulse_sync__DOT__pulse_level_q;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_cdc_modules__DOT__rclk__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_cdc_modules__DOT__wclk__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_cdc_modules__DOT__rarst_n__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_cdc_modules__DOT__warst_n__0;
    IData/*31:0*/ tb_cdc_modules__DOT__pulse_count;
    IData/*31:0*/ __Vi;
    VlUnpacked<CData/*3:0*/, 2> tb_cdc_modules__DOT__u_gray_ptr__DOT__wptr_gray_sync;
    VlUnpacked<CData/*3:0*/, 2> tb_cdc_modules__DOT__u_gray_ptr__DOT__rptr_gray_sync;
    VlUnpacked<QData/*63:0*/, 1> __VstlTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VicoTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VactTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VactTriggeredAcc;
    VlUnpacked<QData/*63:0*/, 1> __VnbaTriggered;
    VlUnpacked<CData/*0:0*/, 8> __Vm_traceActivity;
    VlDelayScheduler __VdlySched;
    VlTriggerScheduler __VtrigSched_h33f51bbb__0;
    VlTriggerScheduler __VtrigSched_hae74f80e__0;
    VlTriggerScheduler __VtrigSched_h33f51c86__0;
    VlTriggerScheduler __VtrigSched_hae74f623__0;

    // INTERNAL VARIABLES
    Vtb_cdc_modules__Syms* vlSymsp;
    const char* vlNamep;

    // CONSTRUCTORS
    Vtb_cdc_modules___024root(Vtb_cdc_modules__Syms* symsp, const char* namep);
    ~Vtb_cdc_modules___024root();
    VL_UNCOPYABLE(Vtb_cdc_modules___024root);

    // INTERNAL METHODS
};


#endif  // guard
