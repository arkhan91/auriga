// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vauriga_harness.h for the primary calling header

#include "Vauriga_harness__pch.h"
#include "Vauriga_harness__Syms.h"
#include "Vauriga_harness___024unit.h"

void Vauriga_harness___024unit___ctor_var_reset(Vauriga_harness___024unit* vlSelf);

Vauriga_harness___024unit::Vauriga_harness___024unit(Vauriga_harness__Syms* symsp, const char* v__name)
    : VerilatedModule{v__name}
    , vlSymsp{symsp}
 {
    // Reset structure values
    Vauriga_harness___024unit___ctor_var_reset(this);
}

void Vauriga_harness___024unit::__Vconfigure(bool first) {
    if (false && first) {}  // Prevent unused
}

Vauriga_harness___024unit::~Vauriga_harness___024unit() {
}
