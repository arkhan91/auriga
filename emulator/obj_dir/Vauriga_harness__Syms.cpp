// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table implementation internals

#include "Vauriga_harness__pch.h"
#include "Vauriga_harness.h"
#include "Vauriga_harness___024root.h"
#include "Vauriga_harness___024unit.h"

// FUNCTIONS
Vauriga_harness__Syms::~Vauriga_harness__Syms()
{
}

Vauriga_harness__Syms::Vauriga_harness__Syms(VerilatedContext* contextp, const char* namep, Vauriga_harness* modelp)
    : VerilatedSyms{contextp}
    // Setup internal state of the Syms class
    , __Vm_modelp{modelp}
    // Setup module instances
    , TOP{this, namep}
    , TOP____024unit{this, Verilated::catName(namep, "$unit")}
{
    // Configure time unit / time precision
    _vm_contextp__->timeunit(-12);
    _vm_contextp__->timeprecision(-12);
    // Setup each module's pointers to their submodules
    TOP.__PVT____024unit = &TOP____024unit;
    // Setup each module's pointer back to symbol table (for public functions)
    TOP.__Vconfigure(true);
    TOP____024unit.__Vconfigure(true);
    // Setup scopes
    __Vscope_auriga_harness.configure(this, name(), "auriga_harness", "auriga_harness", -12, VerilatedScope::SCOPE_OTHER);
}
