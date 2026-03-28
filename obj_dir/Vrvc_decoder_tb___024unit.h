// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vrvc_decoder_tb.h for the primary calling header

#ifndef VERILATED_VRVC_DECODER_TB___024UNIT_H_
#define VERILATED_VRVC_DECODER_TB___024UNIT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vrvc_decoder_tb__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vrvc_decoder_tb___024unit final : public VerilatedModule {
  public:

    // INTERNAL VARIABLES
    Vrvc_decoder_tb__Syms* const vlSymsp;

    // CONSTRUCTORS
    Vrvc_decoder_tb___024unit(Vrvc_decoder_tb__Syms* symsp, const char* v__name);
    ~Vrvc_decoder_tb___024unit();
    VL_UNCOPYABLE(Vrvc_decoder_tb___024unit);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
