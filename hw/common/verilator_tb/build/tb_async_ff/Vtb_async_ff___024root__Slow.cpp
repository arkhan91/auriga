// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_async_ff.h for the primary calling header

#include "Vtb_async_ff__pch.h"

void Vtb_async_ff___024root___ctor_var_reset(Vtb_async_ff___024root* vlSelf);

Vtb_async_ff___024root::Vtb_async_ff___024root(Vtb_async_ff__Syms* symsp, const char* namep)
    : __VdlySched{*symsp->_vm_contextp__}
 {
    vlSymsp = symsp;
    vlNamep = strdup(namep);
    // Reset structure values
    Vtb_async_ff___024root___ctor_var_reset(this);
}

Vtb_async_ff___024root::~Vtb_async_ff___024root() {
    VL_DO_DANGLING(std::free(const_cast<char*>(vlNamep)), vlNamep);
}
