// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table internal header
//
// Internal details; most calling programs do not need this header,
// unless using verilator public meta comments.

#ifndef VERILATED_VAURIGA_HARNESS__SYMS_H_
#define VERILATED_VAURIGA_HARNESS__SYMS_H_  // guard

#include "verilated.h"

// INCLUDE MODEL CLASS

#include "Vauriga_harness.h"

// INCLUDE MODULE CLASSES
#include "Vauriga_harness___024root.h"
#include "Vauriga_harness___024unit.h"

// SYMS CLASS (contains all model state)
class alignas(VL_CACHE_LINE_BYTES)Vauriga_harness__Syms final : public VerilatedSyms {
  public:
    // INTERNAL STATE
    Vauriga_harness* const __Vm_modelp;
    bool __Vm_activity = false;  ///< Used by trace routines to determine change occurred
    uint32_t __Vm_baseCode = 0;  ///< Used by trace routines when tracing multiple models
    VlDeleter __Vm_deleter;
    bool __Vm_didInit = false;

    // MODULE INSTANCE STATE
    Vauriga_harness___024root      TOP;
    Vauriga_harness___024unit      TOP____024unit;

    // SCOPE NAMES
    VerilatedScope __Vscope_auriga_harness;

    // CONSTRUCTORS
    Vauriga_harness__Syms(VerilatedContext* contextp, const char* namep, Vauriga_harness* modelp);
    ~Vauriga_harness__Syms();

    // METHODS
    const char* name() { return TOP.name(); }
};

#endif  // guard
