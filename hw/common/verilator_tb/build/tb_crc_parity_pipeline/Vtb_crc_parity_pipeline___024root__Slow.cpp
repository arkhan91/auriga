// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_crc_parity_pipeline.h for the primary calling header

#include "Vtb_crc_parity_pipeline__pch.h"

void Vtb_crc_parity_pipeline___024root___ctor_var_reset(Vtb_crc_parity_pipeline___024root* vlSelf);

Vtb_crc_parity_pipeline___024root::Vtb_crc_parity_pipeline___024root(Vtb_crc_parity_pipeline__Syms* symsp, const char* namep)
    : __VdlySched{*symsp->_vm_contextp__}
 {
    vlSymsp = symsp;
    vlNamep = strdup(namep);
    // Reset structure values
    Vtb_crc_parity_pipeline___024root___ctor_var_reset(this);
}

Vtb_crc_parity_pipeline___024root::~Vtb_crc_parity_pipeline___024root() {
    VL_DO_DANGLING(std::free(const_cast<char*>(vlNamep)), vlNamep);
}
