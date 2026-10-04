// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_datapath.h for the primary calling header

#ifndef VERILATED_VTB_DATAPATH___024ROOT_H_
#define VERILATED_VTB_DATAPATH___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vtb_datapath__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_datapath___024root final {
  public:

    // DESIGN-SPECIFIC STATE
    CData/*7:0*/ tb_datapath__DOT__bin_data;
    IData/*31:0*/ tb_datapath__DOT__mux_data;
    CData/*1:0*/ tb_datapath__DOT__select;
    CData/*3:0*/ tb_datapath__DOT__demux_valid;
    IData/*31:0*/ tb_datapath__DOT____Vcellout__u_demux__data_o;
    CData/*7:0*/ tb_datapath__DOT__u_mux__DOT__data_o;
    CData/*7:0*/ tb_datapath__DOT__u_bin_to_gray__DOT__gray_data_o;
    IData/*31:0*/ __Vi;
    VlUnpacked<QData/*63:0*/, 1> __VstlTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VicoTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VactTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VactTriggeredAcc;
    VlUnpacked<QData/*63:0*/, 1> __VnbaTriggered;
    VlDelayScheduler __VdlySched;

    // INTERNAL VARIABLES
    Vtb_datapath__Syms* vlSymsp;
    const char* vlNamep;

    // CONSTRUCTORS
    Vtb_datapath___024root(Vtb_datapath__Syms* symsp, const char* namep);
    ~Vtb_datapath___024root();
    VL_UNCOPYABLE(Vtb_datapath___024root);

    // INTERNAL METHODS
};


#endif  // guard
