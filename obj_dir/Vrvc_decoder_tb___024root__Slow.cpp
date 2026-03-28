// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vrvc_decoder_tb.h for the primary calling header

#include "Vrvc_decoder_tb__pch.h"
#include "Vrvc_decoder_tb__Syms.h"
#include "Vrvc_decoder_tb___024root.h"

void Vrvc_decoder_tb___024root___ctor_var_reset(Vrvc_decoder_tb___024root* vlSelf);

Vrvc_decoder_tb___024root::Vrvc_decoder_tb___024root(Vrvc_decoder_tb__Syms* symsp, const char* v__name)
    : VerilatedModule{v__name}
    , __VdlySched{*symsp->_vm_contextp__}
    , vlSymsp{symsp}
 {
    // Reset structure values
    Vrvc_decoder_tb___024root___ctor_var_reset(this);
}

void Vrvc_decoder_tb___024root::__Vconfigure(bool first) {
    if (false && first) {}  // Prevent unused
}

Vrvc_decoder_tb___024root::~Vrvc_decoder_tb___024root() {
}
