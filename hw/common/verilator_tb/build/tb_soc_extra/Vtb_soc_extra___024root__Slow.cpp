// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_soc_extra.h for the primary calling header

#include "Vtb_soc_extra__pch.h"

// Parameter definitions for Vtb_soc_extra___024root
constexpr VlUnpacked<IData/*31:0*/, 4> Vtb_soc_extra___024root::tb_soc_extra__DOT__u_static_decoder__DOT__BASE_ADDR;
constexpr VlUnpacked<IData/*31:0*/, 4> Vtb_soc_extra___024root::tb_soc_extra__DOT__u_static_decoder__DOT__ADDR_MASK;


void Vtb_soc_extra___024root___ctor_var_reset(Vtb_soc_extra___024root* vlSelf);

Vtb_soc_extra___024root::Vtb_soc_extra___024root(Vtb_soc_extra__Syms* symsp, const char* namep)
    : __VdlySched{*symsp->_vm_contextp__}
 {
    vlSymsp = symsp;
    vlNamep = strdup(namep);
    // Reset structure values
    Vtb_soc_extra___024root___ctor_var_reset(this);
}

Vtb_soc_extra___024root::~Vtb_soc_extra___024root() {
    VL_DO_DANGLING(std::free(const_cast<char*>(vlNamep)), vlNamep);
}
