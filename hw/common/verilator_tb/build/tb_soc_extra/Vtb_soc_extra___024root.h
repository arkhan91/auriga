// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_soc_extra.h for the primary calling header

#ifndef VERILATED_VTB_SOC_EXTRA___024ROOT_H_
#define VERILATED_VTB_SOC_EXTRA___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vtb_soc_extra__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_soc_extra___024root final {
  public:

    // DESIGN-SPECIFIC STATE
    CData/*3:0*/ tb_soc_extra__DOT__u_static_decoder__DOT__cs_o;
    CData/*3:0*/ tb_soc_extra__DOT__u_static_decoder__DOT__cs_match;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_212;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_213;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_214;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_215;
    IData/*31:0*/ tb_soc_extra__DOT__address;
    VlWide<4>/*127:0*/ tb_soc_extra__DOT__base_addresses;
    VlWide<4>/*127:0*/ tb_soc_extra__DOT__address_masks;
    IData/*31:0*/ tb_soc_extra__DOT__u_dynamic_decoder__DOT__addr_offset_o;
    IData/*31:0*/ tb_soc_extra__DOT__u_static_decoder__DOT__addr_offset_o;
    IData/*31:0*/ __Vi;
    VlUnpacked<QData/*63:0*/, 1> __VstlTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VicoTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VactTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VactTriggeredAcc;
    VlUnpacked<QData/*63:0*/, 1> __VnbaTriggered;
    VlUnpacked<CData/*0:0*/, 5> __Vm_traceActivity;
    VlDelayScheduler __VdlySched;

    // INTERNAL VARIABLES
    Vtb_soc_extra__Syms* vlSymsp;
    const char* vlNamep;

    // PARAMETERS
    static constexpr VlUnpacked<IData/*31:0*/, 4> tb_soc_extra__DOT__u_static_decoder__DOT__BASE_ADDR{{
        0U, 0x00010000U, 0x00020000U, 0x00030000U
    }};
    static constexpr VlUnpacked<IData/*31:0*/, 4> tb_soc_extra__DOT__u_static_decoder__DOT__ADDR_MASK{{
        0xffff0000U, 0xffff0000U, 0xffff0000U, 0xffff0000U
    }};

    // CONSTRUCTORS
    Vtb_soc_extra___024root(Vtb_soc_extra__Syms* symsp, const char* namep);
    ~Vtb_soc_extra___024root();
    VL_UNCOPYABLE(Vtb_soc_extra___024root);

    // INTERNAL METHODS
};


#endif  // guard
