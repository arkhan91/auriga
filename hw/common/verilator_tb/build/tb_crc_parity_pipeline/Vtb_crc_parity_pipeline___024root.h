// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_crc_parity_pipeline.h for the primary calling header

#ifndef VERILATED_VTB_CRC_PARITY_PIPELINE___024ROOT_H_
#define VERILATED_VTB_CRC_PARITY_PIPELINE___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vtb_crc_parity_pipeline__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_crc_parity_pipeline___024root final {
  public:

    // DESIGN-SPECIFIC STATE
    CData/*7:0*/ tb_crc_parity_pipeline__DOT__crc_data;
    CData/*7:0*/ tb_crc_parity_pipeline__DOT__crc_state;
    CData/*0:0*/ tb_crc_parity_pipeline__DOT__even_parity_in;
    CData/*0:0*/ tb_crc_parity_pipeline__DOT__odd_parity_in;
    CData/*0:0*/ tb_crc_parity_pipeline__DOT__clk;
    CData/*0:0*/ tb_crc_parity_pipeline__DOT__arst_n;
    CData/*0:0*/ tb_crc_parity_pipeline__DOT__valid_in;
    CData/*7:0*/ tb_crc_parity_pipeline__DOT__pipeline_data_in;
    CData/*0:0*/ tb_crc_parity_pipeline__DOT__ready_out;
    CData/*1:0*/ tb_crc_parity_pipeline__DOT__u_pipeline__DOT__valid_q;
    CData/*2:0*/ tb_crc_parity_pipeline__DOT__u_pipeline__DOT__stage_ready;
    CData/*0:0*/ tb_crc_parity_pipeline__DOT__u_odd_parity__DOT__error_o;
    CData/*0:0*/ tb_crc_parity_pipeline__DOT__u_even_parity__DOT__error_o;
    CData/*7:0*/ tb_crc_parity_pipeline__DOT__u_crc__DOT__crc_next;
    CData/*0:0*/ tb_crc_parity_pipeline__DOT__u_crc__DOT__feedback;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_30;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_crc_parity_pipeline__DOT__arst_n__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_crc_parity_pipeline__DOT__clk__0;
    IData/*31:0*/ __Vi;
    VlUnpacked<CData/*7:0*/, 9> tb_crc_parity_pipeline__DOT__message;
    VlUnpacked<CData/*7:0*/, 2> tb_crc_parity_pipeline__DOT__u_pipeline__DOT__data_q;
    VlUnpacked<QData/*63:0*/, 1> __VstlTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VicoTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VactTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VactTriggeredAcc;
    VlUnpacked<QData/*63:0*/, 1> __VnbaTriggered;
    VlUnpacked<CData/*0:0*/, 5> __Vm_traceActivity;
    VlDelayScheduler __VdlySched;
    VlTriggerScheduler __VtrigSched_h2b3b6d9d__0;
    VlTriggerScheduler __VtrigSched_h2b3b6c74__0;

    // INTERNAL VARIABLES
    Vtb_crc_parity_pipeline__Syms* vlSymsp;
    const char* vlNamep;

    // CONSTRUCTORS
    Vtb_crc_parity_pipeline___024root(Vtb_crc_parity_pipeline__Syms* symsp, const char* namep);
    ~Vtb_crc_parity_pipeline___024root();
    VL_UNCOPYABLE(Vtb_crc_parity_pipeline___024root);

    // INTERNAL METHODS
};


#endif  // guard
