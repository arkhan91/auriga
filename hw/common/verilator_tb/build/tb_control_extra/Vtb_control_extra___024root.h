// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_control_extra.h for the primary calling header

#ifndef VERILATED_VTB_CONTROL_EXTRA___024ROOT_H_
#define VERILATED_VTB_CONTROL_EXTRA___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vtb_control_extra__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_control_extra___024root final {
  public:

    // DESIGN-SPECIFIC STATE
    CData/*0:0*/ tb_control_extra__DOT__clk_a;
    CData/*0:0*/ tb_control_extra__DOT__clk_b;
    CData/*0:0*/ tb_control_extra__DOT__clk;
    CData/*1:0*/ tb_control_extra__DOT__selected_clock;
    CData/*0:0*/ tb_control_extra__DOT__sel_i;
    CData/*0:0*/ tb_control_extra__DOT__rst_n;
    CData/*0:0*/ tb_control_extra__DOT__counter_rst_n;
    CData/*0:0*/ tb_control_extra__DOT__enable;
    CData/*0:0*/ tb_control_extra__DOT__load;
    CData/*2:0*/ tb_control_extra__DOT__load_value;
    CData/*0:0*/ tb_control_extra__DOT__src_pulse;
    CData/*0:0*/ tb_control_extra__DOT__saw_switched_clock;
    CData/*0:0*/ tb_control_extra__DOT__u_pulse_sync__DOT__wpulse_q;
    CData/*0:0*/ tb_control_extra__DOT__u_pulse_sync__DOT__rpulse_sync;
    CData/*0:0*/ tb_control_extra__DOT__u_pulse_sync__DOT__u_edge_detector__DOT__data_stream_q;
    CData/*1:0*/ tb_control_extra__DOT__u_pulse_sync__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q;
    CData/*1:0*/ tb_control_extra__DOT__u_pulse_sync__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_d;
    CData/*1:0*/ tb_control_extra__DOT__u_reset_sync__DOT__clk_i;
    CData/*1:0*/ tb_control_extra__DOT__u_reset_sync__DOT__gen_reset_sync__BRA__0__KET____DOT__sync_chain_q;
    CData/*1:0*/ tb_control_extra__DOT__u_reset_sync__DOT__gen_reset_sync__BRA__1__KET____DOT__sync_chain_q;
    CData/*3:0*/ tb_control_extra__DOT__u_counter_val__DOT__cnt_q;
    CData/*0:0*/ tb_control_extra__DOT__u_clk_switch__DOT__en_a_q;
    CData/*0:0*/ tb_control_extra__DOT__u_clk_switch__DOT__en_b_q;
    CData/*1:0*/ tb_control_extra__DOT__u_clock_mux__DOT__active_sel;
    CData/*1:0*/ tb_control_extra__DOT__u_clock_mux__DOT__gated_clocks;
    CData/*0:0*/ __Vdly__tb_control_extra__DOT__u_clk_switch__DOT__en_b_q;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_control_extra__DOT__clk_b__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_control_extra__DOT__clk_a__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_control_extra__DOT__rst_n__0;
    CData/*0:0*/ __Vtrigprevexpr_h37e2e0c6__0;
    CData/*0:0*/ __Vtrigprevexpr_h37e2ddaa__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_control_extra__DOT__clk__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_control_extra__DOT__counter_rst_n__0;
    IData/*31:0*/ __Vi;
    VlUnpacked<QData/*63:0*/, 1> __VstlTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VicoTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VactTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VactTriggeredAcc;
    VlUnpacked<QData/*63:0*/, 1> __VnbaTriggered;
    VlUnpacked<CData/*0:0*/, 6> __Vm_traceActivity;
    VlDelayScheduler __VdlySched;
    VlTriggerScheduler __VtrigSched_h0e8b5336__0;
    VlTriggerScheduler __VtrigSched_h2d82cba1__0;
    VlTriggerScheduler __VtrigSched_ha8ccfaa9__0;
    VlTriggerScheduler __VtrigSched_h0e8b51eb__0;

    // INTERNAL VARIABLES
    Vtb_control_extra__Syms* vlSymsp;
    const char* vlNamep;

    // CONSTRUCTORS
    Vtb_control_extra___024root(Vtb_control_extra__Syms* symsp, const char* namep);
    ~Vtb_control_extra___024root();
    VL_UNCOPYABLE(Vtb_control_extra___024root);

    // INTERNAL METHODS
};


#endif  // guard
