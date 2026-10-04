// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_datapath.h for the primary calling header

#include "Vtb_datapath__pch.h"

void Vtb_datapath___024root___ctor_var_reset(Vtb_datapath___024root* vlSelf);

Vtb_datapath___024root::Vtb_datapath___024root(Vtb_datapath__Syms* symsp, const char* namep)
    : __VdlySched{*symsp->_vm_contextp__}
 {
    vlSymsp = symsp;
    vlNamep = strdup(namep);
    // Reset structure values
    Vtb_datapath___024root___ctor_var_reset(this);
}

Vtb_datapath___024root::~Vtb_datapath___024root() {
    VL_DO_DANGLING(std::free(const_cast<char*>(vlNamep)), vlNamep);
}
