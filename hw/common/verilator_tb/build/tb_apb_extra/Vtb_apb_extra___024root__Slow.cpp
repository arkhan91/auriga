// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_apb_extra.h for the primary calling header

#include "Vtb_apb_extra__pch.h"

// Parameter definitions for Vtb_apb_extra___024root
constexpr VlUnpacked<SData/*11:0*/, 4> Vtb_apb_extra___024root::tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_addr_decoder__DOT__BASE_ADDR;
constexpr VlUnpacked<SData/*11:0*/, 4> Vtb_apb_extra___024root::tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_addr_decoder__DOT__ADDR_MASK;


void Vtb_apb_extra___024root___ctor_var_reset(Vtb_apb_extra___024root* vlSelf);

Vtb_apb_extra___024root::Vtb_apb_extra___024root(Vtb_apb_extra__Syms* symsp, const char* namep)
    : __VdlySched{*symsp->_vm_contextp__}
 {
    vlSymsp = symsp;
    vlNamep = strdup(namep);
    // Reset structure values
    Vtb_apb_extra___024root___ctor_var_reset(this);
}

Vtb_apb_extra___024root::~Vtb_apb_extra___024root() {
    VL_DO_DANGLING(std::free(const_cast<char*>(vlNamep)), vlNamep);
}
