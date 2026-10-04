// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_cdc_extra.h for the primary calling header

#ifndef VERILATED_VTB_CDC_EXTRA___024ROOT_H_
#define VERILATED_VTB_CDC_EXTRA___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vtb_cdc_extra__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_cdc_extra___024root final {
  public:

    // DESIGN-SPECIFIC STATE
    CData/*0:0*/ tb_cdc_extra__DOT__wclk;
    CData/*0:0*/ tb_cdc_extra__DOT__rclk;
    CData/*0:0*/ tb_cdc_extra__DOT__warst_n;
    CData/*0:0*/ tb_cdc_extra__DOT__rarst_n;
    CData/*7:0*/ tb_cdc_extra__DOT__stream_in;
    CData/*0:0*/ tb_cdc_extra__DOT__enable_in;
    CData/*7:0*/ tb_cdc_extra__DOT__bus_in;
    CData/*0:0*/ tb_cdc_extra__DOT__write_pulse;
    CData/*0:0*/ tb_cdc_extra__DOT__saw_read_pulse;
    CData/*0:0*/ tb_cdc_extra__DOT__u_bus_sync__DOT__wack_o;
    CData/*0:0*/ tb_cdc_extra__DOT__u_bus_sync__DOT__request_toggle_q;
    CData/*0:0*/ tb_cdc_extra__DOT__u_bus_sync__DOT__request_seen_q;
    CData/*0:0*/ tb_cdc_extra__DOT__u_bus_sync__DOT__acknowledge_toggle_q;
    CData/*7:0*/ tb_cdc_extra__DOT__u_bus_sync__DOT__write_data_q;
    CData/*7:0*/ tb_cdc_extra__DOT__u_bus_sync__DOT__read_data_q;
    CData/*0:0*/ tb_cdc_extra__DOT__u_bus_sync__DOT__pulse_q;
    CData/*1:0*/ tb_cdc_extra__DOT__u_bus_sync__DOT__u_acknowledge_sync__DOT__sync_q;
    CData/*1:0*/ tb_cdc_extra__DOT__u_bus_sync__DOT__u_acknowledge_sync__DOT__sync_d;
    CData/*1:0*/ tb_cdc_extra__DOT__u_bus_sync__DOT__u_request_sync__DOT__sync_q;
    CData/*1:0*/ tb_cdc_extra__DOT__u_bus_sync__DOT__u_request_sync__DOT__sync_d;
    SData/*15:0*/ tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_data_q;
    SData/*15:0*/ tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_data_d;
    SData/*15:0*/ tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_en_q;
    SData/*15:0*/ tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__sync_en_d;
    CData/*0:0*/ tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__rising_edge;
    CData/*1:0*/ tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__feed_back_q;
    CData/*0:0*/ tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__u_edge_detector__DOT__data_stream_q;
    CData/*1:0*/ tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q;
    CData/*1:0*/ tb_cdc_extra__DOT__u_async_ff_en_ack__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_d;
    SData/*15:0*/ tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_data_q;
    SData/*15:0*/ tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_data_d;
    CData/*1:0*/ tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_en_q;
    CData/*1:0*/ tb_cdc_extra__DOT__u_async_ff_en__DOT__sync_en_d;
    CData/*0:0*/ tb_cdc_extra__DOT__u_async_ff_en__DOT__rising_edge;
    CData/*0:0*/ tb_cdc_extra__DOT__u_async_ff_en__DOT__u_edge_detector__DOT__data_stream_q;
    CData/*1:0*/ tb_cdc_extra__DOT__u_async_ff_en__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_q;
    CData/*1:0*/ tb_cdc_extra__DOT__u_async_ff_en__DOT__u_edge_detector__DOT__u_sync_2ff__DOT__sync_d;
    CData/*0:0*/ __Vdly__tb_cdc_extra__DOT__u_bus_sync__DOT__request_seen_q;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_cdc_extra__DOT__rclk__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_cdc_extra__DOT__warst_n__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_cdc_extra__DOT__wclk__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_cdc_extra__DOT__rarst_n__0;
    IData/*31:0*/ __Vi;
    VlUnpacked<QData/*63:0*/, 1> __VstlTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VicoTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VactTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VactTriggeredAcc;
    VlUnpacked<QData/*63:0*/, 1> __VnbaTriggered;
    VlUnpacked<CData/*0:0*/, 4> __Vm_traceActivity;
    VlDelayScheduler __VdlySched;
    VlTriggerScheduler __VtrigSched_h4eb50268__0;
    VlTriggerScheduler __VtrigSched_h01af9d7f__0;

    // INTERNAL VARIABLES
    Vtb_cdc_extra__Syms* vlSymsp;
    const char* vlNamep;

    // CONSTRUCTORS
    Vtb_cdc_extra___024root(Vtb_cdc_extra__Syms* symsp, const char* namep);
    ~Vtb_cdc_extra___024root();
    VL_UNCOPYABLE(Vtb_cdc_extra___024root);

    // INTERNAL METHODS
};


#endif  // guard
