// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vrvc_decoder_tb.h for the primary calling header

#include "Vrvc_decoder_tb__pch.h"
#include "Vrvc_decoder_tb___024root.h"

VlCoroutine Vrvc_decoder_tb___024root___eval_initial__TOP__Vtiming__0(Vrvc_decoder_tb___024root* vlSelf);

void Vrvc_decoder_tb___024root___eval_initial(Vrvc_decoder_tb___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vrvc_decoder_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vrvc_decoder_tb___024root___eval_initial\n"); );
    // Body
    vlSelf->__Vm_traceActivity[1U] = 1U;
    Vrvc_decoder_tb___024root___eval_initial__TOP__Vtiming__0(vlSelf);
}

VL_INLINE_OPT VlCoroutine Vrvc_decoder_tb___024root___eval_initial__TOP__Vtiming__0(Vrvc_decoder_tb___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vrvc_decoder_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vrvc_decoder_tb___024root___eval_initial__TOP__Vtiming__0\n"); );
    // Init
    SData/*15:0*/ __Vtask_rvc_decoder_tb__DOT__test_instruction__0__instr;
    __Vtask_rvc_decoder_tb__DOT__test_instruction__0__instr = 0;
    IData/*31:0*/ __Vtask_rvc_decoder_tb__DOT__test_instruction__0__expected_expanded;
    __Vtask_rvc_decoder_tb__DOT__test_instruction__0__expected_expanded = 0;
    CData/*0:0*/ __Vtask_rvc_decoder_tb__DOT__test_instruction__0__expected_valid;
    __Vtask_rvc_decoder_tb__DOT__test_instruction__0__expected_valid = 0;
    std::string __Vtask_rvc_decoder_tb__DOT__test_instruction__0__description;
    SData/*15:0*/ __Vtask_rvc_decoder_tb__DOT__test_instruction__1__instr;
    __Vtask_rvc_decoder_tb__DOT__test_instruction__1__instr = 0;
    IData/*31:0*/ __Vtask_rvc_decoder_tb__DOT__test_instruction__1__expected_expanded;
    __Vtask_rvc_decoder_tb__DOT__test_instruction__1__expected_expanded = 0;
    CData/*0:0*/ __Vtask_rvc_decoder_tb__DOT__test_instruction__1__expected_valid;
    __Vtask_rvc_decoder_tb__DOT__test_instruction__1__expected_valid = 0;
    std::string __Vtask_rvc_decoder_tb__DOT__test_instruction__1__description;
    SData/*15:0*/ __Vtask_rvc_decoder_tb__DOT__test_instruction__2__instr;
    __Vtask_rvc_decoder_tb__DOT__test_instruction__2__instr = 0;
    IData/*31:0*/ __Vtask_rvc_decoder_tb__DOT__test_instruction__2__expected_expanded;
    __Vtask_rvc_decoder_tb__DOT__test_instruction__2__expected_expanded = 0;
    CData/*0:0*/ __Vtask_rvc_decoder_tb__DOT__test_instruction__2__expected_valid;
    __Vtask_rvc_decoder_tb__DOT__test_instruction__2__expected_valid = 0;
    std::string __Vtask_rvc_decoder_tb__DOT__test_instruction__2__description;
    SData/*15:0*/ __Vtask_rvc_decoder_tb__DOT__test_instruction__3__instr;
    __Vtask_rvc_decoder_tb__DOT__test_instruction__3__instr = 0;
    IData/*31:0*/ __Vtask_rvc_decoder_tb__DOT__test_instruction__3__expected_expanded;
    __Vtask_rvc_decoder_tb__DOT__test_instruction__3__expected_expanded = 0;
    CData/*0:0*/ __Vtask_rvc_decoder_tb__DOT__test_instruction__3__expected_valid;
    __Vtask_rvc_decoder_tb__DOT__test_instruction__3__expected_valid = 0;
    std::string __Vtask_rvc_decoder_tb__DOT__test_instruction__3__description;
    SData/*15:0*/ __Vtask_rvc_decoder_tb__DOT__test_instruction__4__instr;
    __Vtask_rvc_decoder_tb__DOT__test_instruction__4__instr = 0;
    IData/*31:0*/ __Vtask_rvc_decoder_tb__DOT__test_instruction__4__expected_expanded;
    __Vtask_rvc_decoder_tb__DOT__test_instruction__4__expected_expanded = 0;
    CData/*0:0*/ __Vtask_rvc_decoder_tb__DOT__test_instruction__4__expected_valid;
    __Vtask_rvc_decoder_tb__DOT__test_instruction__4__expected_valid = 0;
    std::string __Vtask_rvc_decoder_tb__DOT__test_instruction__4__description;
    SData/*15:0*/ __Vtask_rvc_decoder_tb__DOT__test_instruction__5__instr;
    __Vtask_rvc_decoder_tb__DOT__test_instruction__5__instr = 0;
    IData/*31:0*/ __Vtask_rvc_decoder_tb__DOT__test_instruction__5__expected_expanded;
    __Vtask_rvc_decoder_tb__DOT__test_instruction__5__expected_expanded = 0;
    CData/*0:0*/ __Vtask_rvc_decoder_tb__DOT__test_instruction__5__expected_valid;
    __Vtask_rvc_decoder_tb__DOT__test_instruction__5__expected_valid = 0;
    std::string __Vtask_rvc_decoder_tb__DOT__test_instruction__5__description;
    SData/*15:0*/ __Vtask_rvc_decoder_tb__DOT__test_instruction__6__instr;
    __Vtask_rvc_decoder_tb__DOT__test_instruction__6__instr = 0;
    IData/*31:0*/ __Vtask_rvc_decoder_tb__DOT__test_instruction__6__expected_expanded;
    __Vtask_rvc_decoder_tb__DOT__test_instruction__6__expected_expanded = 0;
    CData/*0:0*/ __Vtask_rvc_decoder_tb__DOT__test_instruction__6__expected_valid;
    __Vtask_rvc_decoder_tb__DOT__test_instruction__6__expected_valid = 0;
    std::string __Vtask_rvc_decoder_tb__DOT__test_instruction__6__description;
    // Body
    VL_WRITEF("\342\225\224\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\227\n\342\225\221          RVC INSTRUCTION DECODER TESTBENCH                   \342\225\221\n\342\225\232\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\235\n\n");
    VL_WRITEF("[INFO] Testing Quadrant 1 Instructions (opcode[1:0] = 01)\n");
    __Vtask_rvc_decoder_tb__DOT__test_instruction__0__description = 
        std::string{"C.ADDI x1, 5"};
    __Vtask_rvc_decoder_tb__DOT__test_instruction__0__expected_valid = 1U;
    __Vtask_rvc_decoder_tb__DOT__test_instruction__0__expected_expanded = 0x508093U;
    __Vtask_rvc_decoder_tb__DOT__test_instruction__0__instr = 0x85U;
    vlSelf->rvc_decoder_tb__DOT__test_count = ((IData)(1U) 
                                               + vlSelf->rvc_decoder_tb__DOT__test_count);
    vlSelf->rvc_decoder_tb__DOT__compressed_instr = 0x85U;
    vlSelf->rvc_decoder_tb__DOT__program_cnt = 0x80000000U;
    co_await vlSelf->__VdlySched.delay(1ULL, nullptr, 
                                       "src/core/tb/rv32imc_tb.sv", 
                                       76);
    vlSelf->__Vm_traceActivity[2U] = 1U;
    if ((((IData)(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid) 
          == (IData)(__Vtask_rvc_decoder_tb__DOT__test_instruction__0__expected_valid)) 
         & (vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr 
            == __Vtask_rvc_decoder_tb__DOT__test_instruction__0__expected_expanded))) {
        VL_WRITEF("[PASS] Test %3d: %@\n",32,vlSelf->rvc_decoder_tb__DOT__test_count,
                  -1,&(__Vtask_rvc_decoder_tb__DOT__test_instruction__0__description));
        vlSelf->rvc_decoder_tb__DOT__pass_count = ((IData)(1U) 
                                                   + vlSelf->rvc_decoder_tb__DOT__pass_count);
    } else {
        VL_WRITEF("[FAIL] Test %3d: %@\n       Input: 0x%04x, Expected: 0x%08x, Got: 0x%08x (valid: %b)\n",
                  32,vlSelf->rvc_decoder_tb__DOT__test_count,
                  -1,&(__Vtask_rvc_decoder_tb__DOT__test_instruction__0__description),
                  16,(IData)(__Vtask_rvc_decoder_tb__DOT__test_instruction__0__instr),
                  32,__Vtask_rvc_decoder_tb__DOT__test_instruction__0__expected_expanded,
                  32,vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr,
                  1,(IData)(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid));
        vlSelf->rvc_decoder_tb__DOT__fail_count = ((IData)(1U) 
                                                   + vlSelf->rvc_decoder_tb__DOT__fail_count);
    }
    __Vtask_rvc_decoder_tb__DOT__test_instruction__1__description = 
        std::string{"C.LI x2, 10"};
    __Vtask_rvc_decoder_tb__DOT__test_instruction__1__expected_valid = 1U;
    __Vtask_rvc_decoder_tb__DOT__test_instruction__1__expected_expanded = 0xa00113U;
    __Vtask_rvc_decoder_tb__DOT__test_instruction__1__instr = 0x2a85U;
    vlSelf->rvc_decoder_tb__DOT__test_count = ((IData)(1U) 
                                               + vlSelf->rvc_decoder_tb__DOT__test_count);
    vlSelf->rvc_decoder_tb__DOT__compressed_instr = __Vtask_rvc_decoder_tb__DOT__test_instruction__1__instr;
    vlSelf->rvc_decoder_tb__DOT__program_cnt = 0x80000000U;
    co_await vlSelf->__VdlySched.delay(1ULL, nullptr, 
                                       "src/core/tb/rv32imc_tb.sv", 
                                       76);
    vlSelf->__Vm_traceActivity[2U] = 1U;
    if ((((IData)(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid) 
          == (IData)(__Vtask_rvc_decoder_tb__DOT__test_instruction__1__expected_valid)) 
         & (vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr 
            == __Vtask_rvc_decoder_tb__DOT__test_instruction__1__expected_expanded))) {
        VL_WRITEF("[PASS] Test %3d: %@\n",32,vlSelf->rvc_decoder_tb__DOT__test_count,
                  -1,&(__Vtask_rvc_decoder_tb__DOT__test_instruction__1__description));
        vlSelf->rvc_decoder_tb__DOT__pass_count = ((IData)(1U) 
                                                   + vlSelf->rvc_decoder_tb__DOT__pass_count);
    } else {
        VL_WRITEF("[FAIL] Test %3d: %@\n       Input: 0x%04x, Expected: 0x%08x, Got: 0x%08x (valid: %b)\n",
                  32,vlSelf->rvc_decoder_tb__DOT__test_count,
                  -1,&(__Vtask_rvc_decoder_tb__DOT__test_instruction__1__description),
                  16,(IData)(__Vtask_rvc_decoder_tb__DOT__test_instruction__1__instr),
                  32,__Vtask_rvc_decoder_tb__DOT__test_instruction__1__expected_expanded,
                  32,vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr,
                  1,(IData)(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid));
        vlSelf->rvc_decoder_tb__DOT__fail_count = ((IData)(1U) 
                                                   + vlSelf->rvc_decoder_tb__DOT__fail_count);
    }
    __Vtask_rvc_decoder_tb__DOT__test_instruction__2__description = 
        std::string{"C.MV x3, x4"};
    __Vtask_rvc_decoder_tb__DOT__test_instruction__2__expected_valid = 1U;
    __Vtask_rvc_decoder_tb__DOT__test_instruction__2__expected_expanded = 0x418233U;
    __Vtask_rvc_decoder_tb__DOT__test_instruction__2__instr = 0x316U;
    vlSelf->rvc_decoder_tb__DOT__test_count = ((IData)(1U) 
                                               + vlSelf->rvc_decoder_tb__DOT__test_count);
    vlSelf->rvc_decoder_tb__DOT__compressed_instr = __Vtask_rvc_decoder_tb__DOT__test_instruction__2__instr;
    vlSelf->rvc_decoder_tb__DOT__program_cnt = 0x80000000U;
    co_await vlSelf->__VdlySched.delay(1ULL, nullptr, 
                                       "src/core/tb/rv32imc_tb.sv", 
                                       76);
    vlSelf->__Vm_traceActivity[2U] = 1U;
    if ((((IData)(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid) 
          == (IData)(__Vtask_rvc_decoder_tb__DOT__test_instruction__2__expected_valid)) 
         & (vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr 
            == __Vtask_rvc_decoder_tb__DOT__test_instruction__2__expected_expanded))) {
        VL_WRITEF("[PASS] Test %3d: %@\n",32,vlSelf->rvc_decoder_tb__DOT__test_count,
                  -1,&(__Vtask_rvc_decoder_tb__DOT__test_instruction__2__description));
        vlSelf->rvc_decoder_tb__DOT__pass_count = ((IData)(1U) 
                                                   + vlSelf->rvc_decoder_tb__DOT__pass_count);
    } else {
        VL_WRITEF("[FAIL] Test %3d: %@\n       Input: 0x%04x, Expected: 0x%08x, Got: 0x%08x (valid: %b)\n",
                  32,vlSelf->rvc_decoder_tb__DOT__test_count,
                  -1,&(__Vtask_rvc_decoder_tb__DOT__test_instruction__2__description),
                  16,(IData)(__Vtask_rvc_decoder_tb__DOT__test_instruction__2__instr),
                  32,__Vtask_rvc_decoder_tb__DOT__test_instruction__2__expected_expanded,
                  32,vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr,
                  1,(IData)(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid));
        vlSelf->rvc_decoder_tb__DOT__fail_count = ((IData)(1U) 
                                                   + vlSelf->rvc_decoder_tb__DOT__fail_count);
    }
    VL_WRITEF("[INFO] Testing Quadrant 2 Instructions (opcode[1:0] = 10)\n");
    __Vtask_rvc_decoder_tb__DOT__test_instruction__3__description = 
        std::string{"C.LWSP x5, 4(sp)"};
    __Vtask_rvc_decoder_tb__DOT__test_instruction__3__expected_valid = 1U;
    __Vtask_rvc_decoder_tb__DOT__test_instruction__3__expected_expanded = 0x412283U;
    __Vtask_rvc_decoder_tb__DOT__test_instruction__3__instr = 0x400eU;
    vlSelf->rvc_decoder_tb__DOT__test_count = ((IData)(1U) 
                                               + vlSelf->rvc_decoder_tb__DOT__test_count);
    vlSelf->rvc_decoder_tb__DOT__compressed_instr = __Vtask_rvc_decoder_tb__DOT__test_instruction__3__instr;
    vlSelf->rvc_decoder_tb__DOT__program_cnt = 0x80000000U;
    co_await vlSelf->__VdlySched.delay(1ULL, nullptr, 
                                       "src/core/tb/rv32imc_tb.sv", 
                                       76);
    vlSelf->__Vm_traceActivity[2U] = 1U;
    if ((((IData)(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid) 
          == (IData)(__Vtask_rvc_decoder_tb__DOT__test_instruction__3__expected_valid)) 
         & (vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr 
            == __Vtask_rvc_decoder_tb__DOT__test_instruction__3__expected_expanded))) {
        VL_WRITEF("[PASS] Test %3d: %@\n",32,vlSelf->rvc_decoder_tb__DOT__test_count,
                  -1,&(__Vtask_rvc_decoder_tb__DOT__test_instruction__3__description));
        vlSelf->rvc_decoder_tb__DOT__pass_count = ((IData)(1U) 
                                                   + vlSelf->rvc_decoder_tb__DOT__pass_count);
    } else {
        VL_WRITEF("[FAIL] Test %3d: %@\n       Input: 0x%04x, Expected: 0x%08x, Got: 0x%08x (valid: %b)\n",
                  32,vlSelf->rvc_decoder_tb__DOT__test_count,
                  -1,&(__Vtask_rvc_decoder_tb__DOT__test_instruction__3__description),
                  16,(IData)(__Vtask_rvc_decoder_tb__DOT__test_instruction__3__instr),
                  32,__Vtask_rvc_decoder_tb__DOT__test_instruction__3__expected_expanded,
                  32,vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr,
                  1,(IData)(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid));
        vlSelf->rvc_decoder_tb__DOT__fail_count = ((IData)(1U) 
                                                   + vlSelf->rvc_decoder_tb__DOT__fail_count);
    }
    __Vtask_rvc_decoder_tb__DOT__test_instruction__4__description = 
        std::string{"C.ADD x6, x7"};
    __Vtask_rvc_decoder_tb__DOT__test_instruction__4__expected_valid = 1U;
    __Vtask_rvc_decoder_tb__DOT__test_instruction__4__expected_expanded = 0x738333U;
    __Vtask_rvc_decoder_tb__DOT__test_instruction__4__instr = 0x81b2U;
    vlSelf->rvc_decoder_tb__DOT__test_count = ((IData)(1U) 
                                               + vlSelf->rvc_decoder_tb__DOT__test_count);
    vlSelf->rvc_decoder_tb__DOT__compressed_instr = __Vtask_rvc_decoder_tb__DOT__test_instruction__4__instr;
    vlSelf->rvc_decoder_tb__DOT__program_cnt = 0x80000000U;
    co_await vlSelf->__VdlySched.delay(1ULL, nullptr, 
                                       "src/core/tb/rv32imc_tb.sv", 
                                       76);
    vlSelf->__Vm_traceActivity[2U] = 1U;
    if ((((IData)(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid) 
          == (IData)(__Vtask_rvc_decoder_tb__DOT__test_instruction__4__expected_valid)) 
         & (vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr 
            == __Vtask_rvc_decoder_tb__DOT__test_instruction__4__expected_expanded))) {
        VL_WRITEF("[PASS] Test %3d: %@\n",32,vlSelf->rvc_decoder_tb__DOT__test_count,
                  -1,&(__Vtask_rvc_decoder_tb__DOT__test_instruction__4__description));
        vlSelf->rvc_decoder_tb__DOT__pass_count = ((IData)(1U) 
                                                   + vlSelf->rvc_decoder_tb__DOT__pass_count);
    } else {
        VL_WRITEF("[FAIL] Test %3d: %@\n       Input: 0x%04x, Expected: 0x%08x, Got: 0x%08x (valid: %b)\n",
                  32,vlSelf->rvc_decoder_tb__DOT__test_count,
                  -1,&(__Vtask_rvc_decoder_tb__DOT__test_instruction__4__description),
                  16,(IData)(__Vtask_rvc_decoder_tb__DOT__test_instruction__4__instr),
                  32,__Vtask_rvc_decoder_tb__DOT__test_instruction__4__expected_expanded,
                  32,vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr,
                  1,(IData)(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid));
        vlSelf->rvc_decoder_tb__DOT__fail_count = ((IData)(1U) 
                                                   + vlSelf->rvc_decoder_tb__DOT__fail_count);
    }
    VL_WRITEF("[INFO] Testing Branch Instructions\n");
    __Vtask_rvc_decoder_tb__DOT__test_instruction__5__description = 
        std::string{"C.BEQZ x8, 0"};
    __Vtask_rvc_decoder_tb__DOT__test_instruction__5__expected_valid = 1U;
    __Vtask_rvc_decoder_tb__DOT__test_instruction__5__expected_expanded = 0x40063U;
    __Vtask_rvc_decoder_tb__DOT__test_instruction__5__instr = 0xc041U;
    vlSelf->rvc_decoder_tb__DOT__test_count = ((IData)(1U) 
                                               + vlSelf->rvc_decoder_tb__DOT__test_count);
    vlSelf->rvc_decoder_tb__DOT__compressed_instr = __Vtask_rvc_decoder_tb__DOT__test_instruction__5__instr;
    vlSelf->rvc_decoder_tb__DOT__program_cnt = 0x80000000U;
    co_await vlSelf->__VdlySched.delay(1ULL, nullptr, 
                                       "src/core/tb/rv32imc_tb.sv", 
                                       76);
    vlSelf->__Vm_traceActivity[2U] = 1U;
    if ((((IData)(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid) 
          == (IData)(__Vtask_rvc_decoder_tb__DOT__test_instruction__5__expected_valid)) 
         & (vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr 
            == __Vtask_rvc_decoder_tb__DOT__test_instruction__5__expected_expanded))) {
        VL_WRITEF("[PASS] Test %3d: %@\n",32,vlSelf->rvc_decoder_tb__DOT__test_count,
                  -1,&(__Vtask_rvc_decoder_tb__DOT__test_instruction__5__description));
        vlSelf->rvc_decoder_tb__DOT__pass_count = ((IData)(1U) 
                                                   + vlSelf->rvc_decoder_tb__DOT__pass_count);
    } else {
        VL_WRITEF("[FAIL] Test %3d: %@\n       Input: 0x%04x, Expected: 0x%08x, Got: 0x%08x (valid: %b)\n",
                  32,vlSelf->rvc_decoder_tb__DOT__test_count,
                  -1,&(__Vtask_rvc_decoder_tb__DOT__test_instruction__5__description),
                  16,(IData)(__Vtask_rvc_decoder_tb__DOT__test_instruction__5__instr),
                  32,__Vtask_rvc_decoder_tb__DOT__test_instruction__5__expected_expanded,
                  32,vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr,
                  1,(IData)(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid));
        vlSelf->rvc_decoder_tb__DOT__fail_count = ((IData)(1U) 
                                                   + vlSelf->rvc_decoder_tb__DOT__fail_count);
    }
    VL_WRITEF("[INFO] Testing Load/Store Instructions\n[INFO] Testing Invalid Instructions\n");
    __Vtask_rvc_decoder_tb__DOT__test_instruction__6__description = 
        std::string{"Invalid ADDI (imm=0)"};
    __Vtask_rvc_decoder_tb__DOT__test_instruction__6__expected_valid = 0U;
    __Vtask_rvc_decoder_tb__DOT__test_instruction__6__expected_expanded = 0x13U;
    __Vtask_rvc_decoder_tb__DOT__test_instruction__6__instr = 1U;
    vlSelf->rvc_decoder_tb__DOT__test_count = ((IData)(1U) 
                                               + vlSelf->rvc_decoder_tb__DOT__test_count);
    vlSelf->rvc_decoder_tb__DOT__compressed_instr = __Vtask_rvc_decoder_tb__DOT__test_instruction__6__instr;
    vlSelf->rvc_decoder_tb__DOT__program_cnt = 0x80000000U;
    co_await vlSelf->__VdlySched.delay(1ULL, nullptr, 
                                       "src/core/tb/rv32imc_tb.sv", 
                                       76);
    vlSelf->__Vm_traceActivity[2U] = 1U;
    if ((((IData)(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid) 
          == (IData)(__Vtask_rvc_decoder_tb__DOT__test_instruction__6__expected_valid)) 
         & (vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr 
            == __Vtask_rvc_decoder_tb__DOT__test_instruction__6__expected_expanded))) {
        VL_WRITEF("[PASS] Test %3d: %@\n",32,vlSelf->rvc_decoder_tb__DOT__test_count,
                  -1,&(__Vtask_rvc_decoder_tb__DOT__test_instruction__6__description));
        vlSelf->rvc_decoder_tb__DOT__pass_count = ((IData)(1U) 
                                                   + vlSelf->rvc_decoder_tb__DOT__pass_count);
    } else {
        VL_WRITEF("[FAIL] Test %3d: %@\n       Input: 0x%04x, Expected: 0x%08x, Got: 0x%08x (valid: %b)\n",
                  32,vlSelf->rvc_decoder_tb__DOT__test_count,
                  -1,&(__Vtask_rvc_decoder_tb__DOT__test_instruction__6__description),
                  16,(IData)(__Vtask_rvc_decoder_tb__DOT__test_instruction__6__instr),
                  32,__Vtask_rvc_decoder_tb__DOT__test_instruction__6__expected_expanded,
                  32,vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr,
                  1,(IData)(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid));
        vlSelf->rvc_decoder_tb__DOT__fail_count = ((IData)(1U) 
                                                   + vlSelf->rvc_decoder_tb__DOT__fail_count);
    }
    VL_WRITEF("\n\342\225\224\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\227\n\342\225\221 TEST SUMMARY                                                 \342\225\221\n\342\225\221 \342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200\342\224\200 \342\225\221\n");
    VL_WRITEF("\342\225\221 Total Tests: %3d        Passed: %3d        Failed: %3d      \342\225\221\n",
              32,vlSelf->rvc_decoder_tb__DOT__test_count,
              32,vlSelf->rvc_decoder_tb__DOT__pass_count,
              32,vlSelf->rvc_decoder_tb__DOT__fail_count);
    if ((0U == vlSelf->rvc_decoder_tb__DOT__fail_count)) {
        VL_WRITEF("\342\225\221 Status: \342\234\223 ALL TESTS PASSED                                   \342\225\221\n");
    } else {
        VL_WRITEF("\342\225\221 Status: \342\234\227 SOME TESTS FAILED                                  \342\225\221\n");
    }
    VL_WRITEF("\342\225\232\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\220\342\225\235\n");
    VL_FINISH_MT("src/core/tb/rv32imc_tb.sv", 168, "");
    vlSelf->__Vm_traceActivity[2U] = 1U;
}

VL_INLINE_OPT void Vrvc_decoder_tb___024root___act_sequent__TOP__0(Vrvc_decoder_tb___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vrvc_decoder_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vrvc_decoder_tb___024root___act_sequent__TOP__0\n"); );
    // Body
    vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid = 1U;
    vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr = 0x13U;
    if ((0x8000U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))) {
        if ((0x4000U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))) {
            if ((0x2000U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))) {
                vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid = 0U;
            } else if ((2U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))) {
                vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid = 0U;
            } else if ((1U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))) {
                vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid = 0U;
            } else {
                vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12 
                    = ((0x40U & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                 << 1U)) | ((0x38U 
                                             & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                >> 7U)) 
                                            | (4U & 
                                               ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                >> 4U))));
                vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr 
                    = (0x42023U | ((0xfc000000U & ((IData)(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12) 
                                                   << 0x15U)) 
                                   | ((0x3e00000U & 
                                       ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                        << 0x13U)) 
                                      | ((0x38000U 
                                          & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                             << 0xdU)) 
                                         | (0xf80U 
                                            & ((IData)(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12) 
                                               << 7U))))));
            }
        } else {
            vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid = 0U;
        }
    } else if ((0x4000U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))) {
        if ((0x2000U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))) {
            vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid = 0U;
        } else if ((2U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))) {
            vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid = 0U;
        } else if ((1U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))) {
            vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid = 0U;
        } else {
            vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12 
                = ((0x40U & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                             << 1U)) | ((0x38U & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                  >> 7U)) 
                                        | (4U & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                 >> 4U))));
            vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr 
                = (0x42403U | (((IData)(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12) 
                                << 0x15U) | ((0x38000U 
                                              & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                 << 0xdU)) 
                                             | (0x380U 
                                                & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                   << 5U)))));
        }
    } else if ((0x2000U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))) {
        vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid = 0U;
    } else if ((2U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))) {
        vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid = 0U;
    } else if ((1U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))) {
        vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid = 0U;
    } else if ((0U != (0x7ffU & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                 >> 2U)))) {
        vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12 
            = ((0x3c0U & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                          >> 1U)) | ((0x30U & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                               >> 7U)) 
                                     | ((8U & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                               >> 2U)) 
                                        | (4U & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                 >> 4U)))));
        vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr 
            = (0x10413U | (((IData)(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12) 
                            << 0x14U) | (0x380U & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                   << 5U))));
    } else {
        vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid = 0U;
    }
    if ((1U == (3U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr)))) {
        if ((0x8000U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))) {
            if ((0x4000U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))) {
                if ((0x2000U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))) {
                    vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12 
                        = ((0xf00U & ((- (IData)((1U 
                                                  & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                     >> 0xcU)))) 
                                      << 8U)) | ((0x80U 
                                                  & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                     >> 5U)) 
                                                 | ((0x60U 
                                                     & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr)) 
                                                    | ((0x10U 
                                                        & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                           << 2U)) 
                                                       | ((0xcU 
                                                           & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                              >> 8U)) 
                                                          | (3U 
                                                             & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                                >> 3U)))))));
                    vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr 
                        = (0x41063U | ((0xfc000000U 
                                        & ((IData)(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12) 
                                           << 0x15U)) 
                                       | ((0x38000U 
                                           & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                              << 0xdU)) 
                                          | ((0xf00U 
                                              & ((IData)(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12) 
                                                 << 7U)) 
                                             | (0x80U 
                                                & ((IData)(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12) 
                                                   >> 4U))))));
                } else {
                    vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12 
                        = ((0xf00U & ((- (IData)((1U 
                                                  & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                     >> 0xcU)))) 
                                      << 8U)) | ((0x80U 
                                                  & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                     >> 5U)) 
                                                 | ((0x60U 
                                                     & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr)) 
                                                    | ((0x10U 
                                                        & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                           << 2U)) 
                                                       | ((0xcU 
                                                           & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                              >> 8U)) 
                                                          | (3U 
                                                             & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                                >> 3U)))))));
                    if ((6U == (7U & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                      >> 0xaU)))) {
                        vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr 
                            = (0x40063U | ((0xfc000000U 
                                            & ((IData)(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12) 
                                               << 0x15U)) 
                                           | ((0x38000U 
                                               & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                  << 0xdU)) 
                                              | ((0xf00U 
                                                  & ((IData)(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12) 
                                                     << 7U)) 
                                                 | (0x80U 
                                                    & ((IData)(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12) 
                                                       >> 4U))))));
                    } else {
                        vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid = 0U;
                    }
                }
            } else if ((0x2000U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))) {
                vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm18 
                    = ((0x3f800U & ((- (IData)((1U 
                                                & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                   >> 0xcU)))) 
                                    << 0xbU)) | ((0x400U 
                                                  & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                     >> 2U)) 
                                                 | ((0x200U 
                                                     & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                        << 1U)) 
                                                    | ((0x180U 
                                                        & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                           >> 2U)) 
                                                       | ((0x40U 
                                                           & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr)) 
                                                          | ((0x20U 
                                                              & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                                 >> 2U)) 
                                                             | ((0x10U 
                                                                 & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                                    << 2U)) 
                                                                | ((8U 
                                                                    & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                                       >> 8U)) 
                                                                   | (7U 
                                                                      & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                                         >> 3U))))))))));
                vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr 
                    = (0x6fU | ((0x7fe00000U & (vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm18 
                                                << 0x14U)) 
                                | ((0x100000U & (vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm18 
                                                 << 9U)) 
                                   | (0xff000U & vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm18))));
            } else {
                vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12 
                    = ((0xfc0U & ((- (IData)((1U & 
                                              ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                               >> 0xcU)))) 
                                  << 6U)) | ((0x20U 
                                              & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                 >> 7U)) 
                                             | (0x1fU 
                                                & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                   >> 2U))));
                if ((0x1000U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))) {
                    if ((0x40U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))) {
                        vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr 
                            = ((0x20U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))
                                ? (0x47433U | ((0xe00000U 
                                                & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                   << 0x13U)) 
                                               | ((0x38000U 
                                                   & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                      << 0xdU)) 
                                                  | (0x380U 
                                                     & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                        << 5U)))))
                                : (0x46433U | ((0xe00000U 
                                                & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                   << 0x13U)) 
                                               | ((0x38000U 
                                                   & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                      << 0xdU)) 
                                                  | (0x380U 
                                                     & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                        << 5U))))));
                    } else if ((0x20U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))) {
                        vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr 
                            = (0x44433U | ((0xe00000U 
                                            & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                               << 0x13U)) 
                                           | ((0x38000U 
                                               & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                  << 0xdU)) 
                                              | (0x380U 
                                                 & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                    << 5U)))));
                    } else if ((0U == (3U & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                             >> 4U)))) {
                        vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr 
                            = (0x20040433U | ((0xe00000U 
                                               & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                  << 0x13U)) 
                                              | ((0x38000U 
                                                  & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                     << 0xdU)) 
                                                 | (0x380U 
                                                    & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                       << 5U)))));
                    } else {
                        vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid = 0U;
                    }
                } else if ((0x40U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))) {
                    if ((0x20U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))) {
                        vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid = 0U;
                    } else {
                        vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr 
                            = (0x47413U | (((IData)(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12) 
                                            << 0x15U) 
                                           | ((0x38000U 
                                               & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                  << 0xdU)) 
                                              | (0x380U 
                                                 & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                    << 5U)))));
                    }
                } else {
                    vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr 
                        = ((0x20U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))
                            ? (0x80045413U | ((0x3e00000U 
                                               & ((IData)(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12) 
                                                  << 0x15U)) 
                                              | ((0x38000U 
                                                  & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                     << 0xdU)) 
                                                 | (0x380U 
                                                    & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                       << 5U)))))
                            : (0x45413U | ((0x3e00000U 
                                            & ((IData)(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12) 
                                               << 0x15U)) 
                                           | ((0x38000U 
                                               & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                  << 0xdU)) 
                                              | (0x380U 
                                                 & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                    << 5U))))));
                }
            }
        } else if ((0x4000U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))) {
            if ((0x2000U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))) {
                if ((2U == (0x1fU & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                     >> 7U)))) {
                    vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12 
                        = ((0xc00U & ((- (IData)((1U 
                                                  & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                     >> 0xcU)))) 
                                      << 0xaU)) | (
                                                   (0x200U 
                                                    & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                       >> 3U)) 
                                                   | ((0x180U 
                                                       & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                          << 4U)) 
                                                      | ((0x40U 
                                                          & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                             << 1U)) 
                                                         | ((0x20U 
                                                             & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                                << 3U)) 
                                                            | (0x10U 
                                                               & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                                  >> 2U)))))));
                    if ((0U != (IData)(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12))) {
                        vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr 
                            = (0x10113U | ((IData)(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12) 
                                           << 0x14U));
                    } else {
                        vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid = 0U;
                    }
                } else if ((0U != (0x1fU & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                            >> 7U)))) {
                    vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12 
                        = ((0xfc0U & ((- (IData)((1U 
                                                  & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                     >> 0xcU)))) 
                                      << 6U)) | ((0x20U 
                                                  & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                     >> 7U)) 
                                                 | (0x1fU 
                                                    & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                       >> 2U))));
                    if ((0U != (IData)(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12))) {
                        vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr 
                            = (0x37U | (((IData)(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12) 
                                         << 0xcU) | 
                                        (0xf80U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))));
                    } else {
                        vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid = 0U;
                    }
                } else {
                    vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid = 0U;
                }
            } else if ((0U != (0x1fU & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                        >> 7U)))) {
                vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12 
                    = ((0xfc0U & ((- (IData)((1U & 
                                              ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                               >> 0xcU)))) 
                                  << 6U)) | ((0x20U 
                                              & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                 >> 7U)) 
                                             | (0x1fU 
                                                & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                   >> 2U))));
                vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr 
                    = (0x13U | (((IData)(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12) 
                                 << 0x14U) | (0xf80U 
                                              & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))));
            } else {
                vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid = 0U;
            }
        } else if ((0x2000U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))) {
            vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm18 
                = ((0x3f800U & ((- (IData)((1U & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                  >> 0xcU)))) 
                                << 0xbU)) | ((0x400U 
                                              & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                 >> 2U)) 
                                             | ((0x200U 
                                                 & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                    << 1U)) 
                                                | ((0x180U 
                                                    & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                       >> 2U)) 
                                                   | ((0x40U 
                                                       & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr)) 
                                                      | ((0x20U 
                                                          & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                             >> 2U)) 
                                                         | ((0x10U 
                                                             & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                                << 2U)) 
                                                            | ((8U 
                                                                & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                                   >> 8U)) 
                                                               | (7U 
                                                                  & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                                     >> 3U))))))))));
            vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr 
                = (0xefU | ((0x7fe00000U & (vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm18 
                                            << 0x14U)) 
                            | ((0x100000U & (vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm18 
                                             << 9U)) 
                               | (0xff000U & vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm18))));
        } else {
            vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12 
                = ((0xfc0U & ((- (IData)((1U & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                >> 0xcU)))) 
                              << 6U)) | ((0x20U & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                   >> 7U)) 
                                         | (0x1fU & 
                                            ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                             >> 2U))));
            if ((0U != (0x1fU & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                 >> 7U)))) {
                vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr 
                    = (0x13U | (((IData)(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12) 
                                 << 0x14U) | ((0xf8000U 
                                               & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                  << 8U)) 
                                              | (0xf80U 
                                                 & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr)))));
            } else {
                vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid 
                    = (0U == (0x7ffU & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                        >> 2U)));
            }
        }
    }
    if ((2U == (3U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr)))) {
        if ((0x8000U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))) {
            if ((0x4000U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))) {
                if ((0x2000U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))) {
                    vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid = 0U;
                } else {
                    vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr 
                        = (0x12023U | ((0xc000000U 
                                        & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                           << 0x13U)) 
                                       | ((0x2000000U 
                                           & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                              << 0xdU)) 
                                          | ((0x1f00000U 
                                              & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                 << 0x12U)) 
                                             | (0xe00U 
                                                & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))))));
                }
            } else if ((0x2000U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))) {
                vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid = 0U;
            } else if ((0x1000U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))) {
                vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr 
                    = ((0U == (0x1fU & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                        >> 2U))) ? 
                       ((0U == (0x1fU & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                         >> 7U))) ? 0x100073U
                         : (0xe7U | (0xf8000U & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                 << 8U))))
                        : (0x33U | ((0x1f00000U & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                   << 0x12U)) 
                                    | ((0xf8000U & 
                                        ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                         << 8U)) | 
                                       (0xf80U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))))));
            } else if ((0U == (0x1fU & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                        >> 2U)))) {
                if ((0U == (0x1fU & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                     >> 7U)))) {
                    vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid = 0U;
                } else {
                    vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr 
                        = (0x67U | (0xf8000U & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                << 8U)));
                }
            } else {
                vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr 
                    = (0x33U | ((0xf8000U & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                             << 0xdU)) 
                                | (0xf80U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))));
            }
        } else if ((0x4000U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))) {
            if ((0x2000U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))) {
                vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid = 0U;
            } else if ((0U != (0x1fU & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                        >> 7U)))) {
                vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12 
                    = ((0xc0U & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                 << 4U)) | ((0x20U 
                                             & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                >> 7U)) 
                                            | (0x1cU 
                                               & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                  >> 2U))));
                vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr 
                    = (0x12003U | (((IData)(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12) 
                                    << 0x14U) | (0xf80U 
                                                 & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))));
            } else {
                vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid = 0U;
            }
        } else if ((0x2000U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr))) {
            vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid = 0U;
        } else {
            vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12 
                = ((0x20U & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                             >> 7U)) | (0x1fU & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                 >> 2U)));
            if (((0U != (0x1fU & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                  >> 7U))) & (0U != (IData)(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12)))) {
                vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__expanded_instr 
                    = (0x1013U | ((0x1f00000U & ((IData)(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12) 
                                                 << 0x14U)) 
                                  | ((0xf8000U & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                                  << 8U)) 
                                     | (0xf80U & (IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr)))));
            } else {
                vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__is_valid 
                    = ((0U != (0x1fU & ((IData)(vlSelf->rvc_decoder_tb__DOT__compressed_instr) 
                                        >> 7U))) & 
                       (0U != (IData)(vlSelf->rvc_decoder_tb__DOT__u_rvc_decoder__DOT__imm12)));
            }
        }
    }
}

void Vrvc_decoder_tb___024root___eval_act(Vrvc_decoder_tb___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vrvc_decoder_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vrvc_decoder_tb___024root___eval_act\n"); );
    // Body
    if ((1ULL & vlSelf->__VactTriggered.word(0U))) {
        Vrvc_decoder_tb___024root___act_sequent__TOP__0(vlSelf);
    }
}

void Vrvc_decoder_tb___024root___eval_nba(Vrvc_decoder_tb___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vrvc_decoder_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vrvc_decoder_tb___024root___eval_nba\n"); );
    // Body
    if ((1ULL & vlSelf->__VnbaTriggered.word(0U))) {
        Vrvc_decoder_tb___024root___act_sequent__TOP__0(vlSelf);
    }
}

void Vrvc_decoder_tb___024root___timing_resume(Vrvc_decoder_tb___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vrvc_decoder_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vrvc_decoder_tb___024root___timing_resume\n"); );
    // Body
    if ((1ULL & vlSelf->__VactTriggered.word(0U))) {
        vlSelf->__VdlySched.resume();
    }
}

void Vrvc_decoder_tb___024root___eval_triggers__act(Vrvc_decoder_tb___024root* vlSelf);

bool Vrvc_decoder_tb___024root___eval_phase__act(Vrvc_decoder_tb___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vrvc_decoder_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vrvc_decoder_tb___024root___eval_phase__act\n"); );
    // Init
    VlTriggerVec<1> __VpreTriggered;
    CData/*0:0*/ __VactExecute;
    // Body
    Vrvc_decoder_tb___024root___eval_triggers__act(vlSelf);
    __VactExecute = vlSelf->__VactTriggered.any();
    if (__VactExecute) {
        __VpreTriggered.andNot(vlSelf->__VactTriggered, vlSelf->__VnbaTriggered);
        vlSelf->__VnbaTriggered.thisOr(vlSelf->__VactTriggered);
        Vrvc_decoder_tb___024root___timing_resume(vlSelf);
        Vrvc_decoder_tb___024root___eval_act(vlSelf);
    }
    return (__VactExecute);
}

bool Vrvc_decoder_tb___024root___eval_phase__nba(Vrvc_decoder_tb___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vrvc_decoder_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vrvc_decoder_tb___024root___eval_phase__nba\n"); );
    // Init
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = vlSelf->__VnbaTriggered.any();
    if (__VnbaExecute) {
        Vrvc_decoder_tb___024root___eval_nba(vlSelf);
        vlSelf->__VnbaTriggered.clear();
    }
    return (__VnbaExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vrvc_decoder_tb___024root___dump_triggers__nba(Vrvc_decoder_tb___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void Vrvc_decoder_tb___024root___dump_triggers__act(Vrvc_decoder_tb___024root* vlSelf);
#endif  // VL_DEBUG

void Vrvc_decoder_tb___024root___eval(Vrvc_decoder_tb___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vrvc_decoder_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vrvc_decoder_tb___024root___eval\n"); );
    // Init
    IData/*31:0*/ __VnbaIterCount;
    CData/*0:0*/ __VnbaContinue;
    // Body
    __VnbaIterCount = 0U;
    __VnbaContinue = 1U;
    while (__VnbaContinue) {
        if (VL_UNLIKELY((0x64U < __VnbaIterCount))) {
#ifdef VL_DEBUG
            Vrvc_decoder_tb___024root___dump_triggers__nba(vlSelf);
#endif
            VL_FATAL_MT("src/core/tb/rv32imc_tb.sv", 38, "", "NBA region did not converge.");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        __VnbaContinue = 0U;
        vlSelf->__VactIterCount = 0U;
        vlSelf->__VactContinue = 1U;
        while (vlSelf->__VactContinue) {
            if (VL_UNLIKELY((0x64U < vlSelf->__VactIterCount))) {
#ifdef VL_DEBUG
                Vrvc_decoder_tb___024root___dump_triggers__act(vlSelf);
#endif
                VL_FATAL_MT("src/core/tb/rv32imc_tb.sv", 38, "", "Active region did not converge.");
            }
            vlSelf->__VactIterCount = ((IData)(1U) 
                                       + vlSelf->__VactIterCount);
            vlSelf->__VactContinue = 0U;
            if (Vrvc_decoder_tb___024root___eval_phase__act(vlSelf)) {
                vlSelf->__VactContinue = 1U;
            }
        }
        if (Vrvc_decoder_tb___024root___eval_phase__nba(vlSelf)) {
            __VnbaContinue = 1U;
        }
    }
}

#ifdef VL_DEBUG
void Vrvc_decoder_tb___024root___eval_debug_assertions(Vrvc_decoder_tb___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vrvc_decoder_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vrvc_decoder_tb___024root___eval_debug_assertions\n"); );
}
#endif  // VL_DEBUG
