// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vauriga_harness.h for the primary calling header

#ifndef VERILATED_VAURIGA_HARNESS___024UNIT_H_
#define VERILATED_VAURIGA_HARNESS___024UNIT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vauriga_harness__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vauriga_harness___024unit final : public VerilatedModule {
  public:

    // DESIGN SPECIFIC STATE
    CData/*0:0*/ __VmonitorOff;
    QData/*63:0*/ __VmonitorNum;

    // INTERNAL VARIABLES
    Vauriga_harness__Syms* const vlSymsp;

    // CONSTRUCTORS
    Vauriga_harness___024unit(Vauriga_harness__Syms* symsp, const char* v__name);
    ~Vauriga_harness___024unit();
    VL_UNCOPYABLE(Vauriga_harness___024unit);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
