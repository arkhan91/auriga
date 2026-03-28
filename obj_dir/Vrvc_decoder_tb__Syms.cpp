// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table implementation internals

#include "Vrvc_decoder_tb__pch.h"
#include "Vrvc_decoder_tb.h"
#include "Vrvc_decoder_tb___024root.h"
#include "Vrvc_decoder_tb___024unit.h"

// FUNCTIONS
Vrvc_decoder_tb__Syms::~Vrvc_decoder_tb__Syms()
{
}

Vrvc_decoder_tb__Syms::Vrvc_decoder_tb__Syms(VerilatedContext* contextp, const char* namep, Vrvc_decoder_tb* modelp)
    : VerilatedSyms{contextp}
    // Setup internal state of the Syms class
    , __Vm_modelp{modelp}
    // Setup module instances
    , TOP{this, namep}
{
    // Configure time unit / time precision
    _vm_contextp__->timeunit(-12);
    _vm_contextp__->timeprecision(-12);
    // Setup each module's pointers to their submodules
    // Setup each module's pointer back to symbol table (for public functions)
    TOP.__Vconfigure(true);
}
