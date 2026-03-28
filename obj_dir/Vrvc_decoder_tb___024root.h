// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vrvc_decoder_tb.h for the primary calling header

#ifndef VERILATED_VRVC_DECODER_TB___024ROOT_H_
#define VERILATED_VRVC_DECODER_TB___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vrvc_decoder_tb__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vrvc_decoder_tb___024root final : public VerilatedModule {
  public:

    // DESIGN SPECIFIC STATE
    CData/*5:0*/ rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm6;
    CData/*0:0*/ rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid;
    CData/*0:0*/ __VstlFirstIteration;
    CData/*0:0*/ __VactContinue;
    SData/*15:0*/ rvc_decoder_tb__DOT__compressed_instr;
    SData/*8:0*/ rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm9;
    SData/*11:0*/ rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12;
    SData/*11:0*/ rvc_decoder_tb__DOT__u_rvc_decoder__DOT__sign_ext_imm_addi16sp__Vstatic__imm12_val;
    SData/*12:0*/ rvc_decoder_tb__DOT__u_rvc_decoder__DOT__sign_ext_imm_b__Vstatic__imm13;
    IData/*31:0*/ rvc_decoder_tb__DOT__program_cnt;
    IData/*31:0*/ rvc_decoder_tb__DOT__test_count;
    IData/*31:0*/ rvc_decoder_tb__DOT__pass_count;
    IData/*31:0*/ rvc_decoder_tb__DOT__fail_count;
    IData/*17:0*/ rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm18;
    IData/*31:0*/ rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr;
    IData/*20:0*/ rvc_decoder_tb__DOT__u_rvc_decoder__DOT__sign_ext_imm_j__Vstatic__imm21;
    IData/*31:0*/ __VactIterCount;
    VlUnpacked<CData/*0:0*/, 3> __Vm_traceActivity;
    VlDelayScheduler __VdlySched;
    VlTriggerVec<1> __VstlTriggered;
    VlTriggerVec<1> __VactTriggered;
    VlTriggerVec<1> __VnbaTriggered;

    // INTERNAL VARIABLES
    Vrvc_decoder_tb__Syms* const vlSymsp;

    // CONSTRUCTORS
    Vrvc_decoder_tb___024root(Vrvc_decoder_tb__Syms* symsp, const char* v__name);
    ~Vrvc_decoder_tb___024root();
    VL_UNCOPYABLE(Vrvc_decoder_tb___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
