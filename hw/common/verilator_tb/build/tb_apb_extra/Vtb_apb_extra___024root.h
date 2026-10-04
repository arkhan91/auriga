// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_apb_extra.h for the primary calling header

#ifndef VERILATED_VTB_APB_EXTRA___024ROOT_H_
#define VERILATED_VTB_APB_EXTRA___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vtb_apb_extra__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_apb_extra___024root final {
  public:

    // DESIGN-SPECIFIC STATE
    CData/*0:0*/ tb_apb_extra__DOT__clk;
    CData/*0:0*/ tb_apb_extra__DOT__reset_n;
    CData/*1:0*/ tb_apb_extra__DOT__master_write;
    CData/*1:0*/ tb_apb_extra__DOT__master_valid;
    CData/*0:0*/ tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__master_grant_valid;
    CData/*0:0*/ tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master;
    CData/*0:0*/ tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__rr_ptr_d;
    CData/*0:0*/ tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__rr_ptr_q;
    CData/*1:0*/ tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__arbiter_grant;
    CData/*1:0*/ tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__gen_round_robin__DOT__rotated_req;
    CData/*1:0*/ tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__gen_round_robin__DOT__rotated_grant;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_apb_extra__DOT__clk__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_apb_extra__DOT__reset_n__0;
    IData/*23:0*/ tb_apb_extra__DOT__master_addr;
    SData/*11:0*/ tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__slave_addr_offset;
    QData/*63:0*/ tb_apb_extra__DOT__master_wdata;
    VlWide<4>/*127:0*/ tb_apb_extra__DOT__u_apb__DOT__pwdata_s;
    IData/*31:0*/ __Vi;
    VlUnpacked<CData/*1:0*/, 2> tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__priority_p_i;
    VlUnpacked<QData/*63:0*/, 1> __VstlTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VicoTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VactTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VactTriggeredAcc;
    VlUnpacked<QData/*63:0*/, 1> __VnbaTriggered;
    VlUnpacked<CData/*0:0*/, 3> __Vm_traceActivity;
    VlDelayScheduler __VdlySched;
    VlTriggerScheduler __VtrigSched_h8e4e1fcb__0;

    // INTERNAL VARIABLES
    Vtb_apb_extra__Syms* vlSymsp;
    const char* vlNamep;

    // PARAMETERS
    static constexpr VlUnpacked<SData/*11:0*/, 4> tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_addr_decoder__DOT__BASE_ADDR{{
        0U, 0U, 0U, 0U
    }};
    static constexpr VlUnpacked<SData/*11:0*/, 4> tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_addr_decoder__DOT__ADDR_MASK{{
        0U, 0U, 0U, 0U
    }};

    // CONSTRUCTORS
    Vtb_apb_extra___024root(Vtb_apb_extra__Syms* symsp, const char* namep);
    ~Vtb_apb_extra___024root();
    VL_UNCOPYABLE(Vtb_apb_extra___024root);

    // INTERNAL METHODS
};


#endif  // guard
