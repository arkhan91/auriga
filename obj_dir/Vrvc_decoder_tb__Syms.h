// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table internal header
//
// Internal details; most calling programs do not need this header,
// unless using verilator public meta comments.

#ifndef VERILATED_VRVC_DECODER_TB__SYMS_H_
#define VERILATED_VRVC_DECODER_TB__SYMS_H_  // guard

#include "verilated.h"

// INCLUDE MODEL CLASS

#include "Vrvc_decoder_tb.h"

// INCLUDE MODULE CLASSES
#include "Vrvc_decoder_tb___024root.h"
#include "Vrvc_decoder_tb___024unit.h"

// SYMS CLASS (contains all model state)
class alignas(VL_CACHE_LINE_BYTES)Vrvc_decoder_tb__Syms final : public VerilatedSyms {
  public:
    // INTERNAL STATE
    Vrvc_decoder_tb* const __Vm_modelp;
    bool __Vm_activity = false;  ///< Used by trace routines to determine change occurred
    uint32_t __Vm_baseCode = 0;  ///< Used by trace routines when tracing multiple models
    VlDeleter __Vm_deleter;
    bool __Vm_didInit = false;

    // MODULE INSTANCE STATE
    Vrvc_decoder_tb___024root      TOP;

    // CONSTRUCTORS
    Vrvc_decoder_tb__Syms(VerilatedContext* contextp, const char* namep, Vrvc_decoder_tb* modelp);
    ~Vrvc_decoder_tb__Syms();

    // METHODS
    const char* name() { return TOP.name(); }
};

#endif  // guard
