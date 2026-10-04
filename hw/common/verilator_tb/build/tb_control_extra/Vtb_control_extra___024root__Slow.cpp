// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_control_extra.h for the primary calling header

#include "Vtb_control_extra__pch.h"

void Vtb_control_extra___024root___ctor_var_reset(Vtb_control_extra___024root* vlSelf);

Vtb_control_extra___024root::Vtb_control_extra___024root(Vtb_control_extra__Syms* symsp, const char* namep)
    : __VdlySched{*symsp->_vm_contextp__}
 {
    vlSymsp = symsp;
    vlNamep = strdup(namep);
    // Reset structure values
    Vtb_control_extra___024root___ctor_var_reset(this);
}

Vtb_control_extra___024root::~Vtb_control_extra___024root() {
    VL_DO_DANGLING(std::free(const_cast<char*>(vlNamep)), vlNamep);
}
