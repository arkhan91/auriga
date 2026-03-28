// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vauriga_harness.h for the primary calling header

#include "Vauriga_harness__pch.h"
#include "Vauriga_harness___024root.h"

VL_ATTR_COLD void Vauriga_harness___024root___eval_static(Vauriga_harness___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root___eval_static\n"); );
}

VL_ATTR_COLD void Vauriga_harness___024root___eval_final(Vauriga_harness___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root___eval_final\n"); );
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vauriga_harness___024root___dump_triggers__stl(Vauriga_harness___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vauriga_harness___024root___eval_phase__stl(Vauriga_harness___024root* vlSelf);

VL_ATTR_COLD void Vauriga_harness___024root___eval_settle(Vauriga_harness___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root___eval_settle\n"); );
    // Init
    IData/*31:0*/ __VstlIterCount;
    CData/*0:0*/ __VstlContinue;
    // Body
    __VstlIterCount = 0U;
    vlSelf->__VstlFirstIteration = 1U;
    __VstlContinue = 1U;
    while (__VstlContinue) {
        if (VL_UNLIKELY((0x64U < __VstlIterCount))) {
#ifdef VL_DEBUG
            Vauriga_harness___024root___dump_triggers__stl(vlSelf);
#endif
            VL_FATAL_MT("harness.sv", 3, "", "Settle region did not converge.");
        }
        __VstlIterCount = ((IData)(1U) + __VstlIterCount);
        __VstlContinue = 0U;
        if (Vauriga_harness___024root___eval_phase__stl(vlSelf)) {
            __VstlContinue = 1U;
        }
        vlSelf->__VstlFirstIteration = 0U;
    }
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vauriga_harness___024root___dump_triggers__stl(Vauriga_harness___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VstlTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VstlTriggered.word(0U))) {
        VL_DBG_MSGF("         'stl' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vauriga_harness___024root___stl_sequent__TOP__0(Vauriga_harness___024root* vlSelf);

VL_ATTR_COLD void Vauriga_harness___024root___eval_stl(Vauriga_harness___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root___eval_stl\n"); );
    // Body
    if ((1ULL & vlSelf->__VstlTriggered.word(0U))) {
        Vauriga_harness___024root___stl_sequent__TOP__0(vlSelf);
        vlSelf->__Vm_traceActivity[5U] = 1U;
        vlSelf->__Vm_traceActivity[4U] = 1U;
        vlSelf->__Vm_traceActivity[3U] = 1U;
        vlSelf->__Vm_traceActivity[2U] = 1U;
        vlSelf->__Vm_traceActivity[1U] = 1U;
        vlSelf->__Vm_traceActivity[0U] = 1U;
    }
}

VL_ATTR_COLD void Vauriga_harness___024root___eval_triggers__stl(Vauriga_harness___024root* vlSelf);

VL_ATTR_COLD bool Vauriga_harness___024root___eval_phase__stl(Vauriga_harness___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root___eval_phase__stl\n"); );
    // Init
    CData/*0:0*/ __VstlExecute;
    // Body
    Vauriga_harness___024root___eval_triggers__stl(vlSelf);
    __VstlExecute = vlSelf->__VstlTriggered.any();
    if (__VstlExecute) {
        Vauriga_harness___024root___eval_stl(vlSelf);
    }
    return (__VstlExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vauriga_harness___024root___dump_triggers__ico(Vauriga_harness___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root___dump_triggers__ico\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VicoTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VicoTriggered.word(0U))) {
        VL_DBG_MSGF("         'ico' region trigger index 0 is active: Internal 'ico' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Vauriga_harness___024root___dump_triggers__act(Vauriga_harness___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VactTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 0 is active: @(negedge arst_ni or posedge clk_i)\n");
    }
    if ((2ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 1 is active: @(posedge clk_i)\n");
    }
    if ((4ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 2 is active: @(posedge arst_ni or posedge clk_i)\n");
    }
    if ((8ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 3 is active: @(posedge arst_ni)\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Vauriga_harness___024root___dump_triggers__nba(Vauriga_harness___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root___dump_triggers__nba\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VnbaTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 0 is active: @(negedge arst_ni or posedge clk_i)\n");
    }
    if ((2ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 1 is active: @(posedge clk_i)\n");
    }
    if ((4ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 2 is active: @(posedge arst_ni or posedge clk_i)\n");
    }
    if ((8ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 3 is active: @(posedge arst_ni)\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vauriga_harness___024root___ctor_var_reset(Vauriga_harness___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root___ctor_var_reset\n"); );
    // Body
    vlSelf->clk_i = VL_RAND_RESET_I(1);
    vlSelf->arst_ni = VL_RAND_RESET_I(1);
    vlSelf->inst_req_o = VL_RAND_RESET_I(1);
    vlSelf->inst_grnt_i = VL_RAND_RESET_I(1);
    vlSelf->inst_addr_o = VL_RAND_RESET_I(32);
    vlSelf->inst_data_i = VL_RAND_RESET_I(32);
    vlSelf->inst_valid_i = VL_RAND_RESET_I(1);
    vlSelf->data_mem_req_o = VL_RAND_RESET_I(1);
    vlSelf->data_mem_grnt_i = VL_RAND_RESET_I(1);
    vlSelf->data_mem_addr_o = VL_RAND_RESET_I(32);
    vlSelf->data_mem_rdata_i = VL_RAND_RESET_I(32);
    vlSelf->data_mem_wdata_o = VL_RAND_RESET_I(32);
    vlSelf->data_mem_valid_o = VL_RAND_RESET_I(1);
    vlSelf->data_mem_ren_o = VL_RAND_RESET_I(1);
    vlSelf->data_mem_wen_o = VL_RAND_RESET_I(1);
    for (int __Vi0 = 0; __Vi0 < 4096; ++__Vi0) {
        vlSelf->auriga_harness__DOT__instruction_memory[__Vi0] = VL_RAND_RESET_I(32);
    }
    for (int __Vi0 = 0; __Vi0 < 4096; ++__Vi0) {
        vlSelf->auriga_harness__DOT__data_memory[__Vi0] = VL_RAND_RESET_I(32);
    }
    vlSelf->auriga_harness__DOT__mock_inst_grnt = VL_RAND_RESET_I(1);
    vlSelf->auriga_harness__DOT__mock_inst_data = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__mock_inst_valid = VL_RAND_RESET_I(1);
    vlSelf->auriga_harness__DOT__mock_data_mem_grnt = VL_RAND_RESET_I(1);
    vlSelf->auriga_harness__DOT__mock_data_mem_rdata = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__pc_exe = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__pc_mem = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__pc_wb = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__stall_comb = VL_RAND_RESET_I(1);
    vlSelf->auriga_harness__DOT__u_core__DOT__stall_r = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(96, vlSelf->auriga_harness__DOT__u_core__DOT__operands_dec);
    VL_RAND_RESET_W(96, vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd);
    VL_RAND_RESET_W(96, vlSelf->auriga_harness__DOT__u_core__DOT__operands_mem);
    VL_RAND_RESET_W(96, vlSelf->auriga_harness__DOT__u_core__DOT__operands_wb);
    vlSelf->auriga_harness__DOT__u_core__DOT__forward_a = VL_RAND_RESET_I(2);
    vlSelf->auriga_harness__DOT__u_core__DOT__forward_b = VL_RAND_RESET_I(2);
    vlSelf->auriga_harness__DOT__u_core__DOT__rd_exe = VL_RAND_RESET_I(5);
    vlSelf->auriga_harness__DOT__u_core__DOT__rd_mem = VL_RAND_RESET_I(5);
    vlSelf->auriga_harness__DOT__u_core__DOT__rd_wb = VL_RAND_RESET_I(5);
    vlSelf->auriga_harness__DOT__u_core__DOT__alu_result_mem = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__alu_result_wb = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__forward_data_a = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__forward_data_b = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__csr_en = VL_RAND_RESET_I(1);
    vlSelf->auriga_harness__DOT__u_core__DOT__csr_rdata = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__csr_valid = VL_RAND_RESET_I(1);
    vlSelf->auriga_harness__DOT__u_core__DOT__exception = VL_RAND_RESET_I(1);
    vlSelf->auriga_harness__DOT__u_core__DOT__exc_cause = VL_RAND_RESET_I(5);
    vlSelf->auriga_harness__DOT__u_core__DOT__mret = VL_RAND_RESET_I(1);
    vlSelf->auriga_harness__DOT__u_core__DOT__sret = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(96, vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe);
    VL_RAND_RESET_W(96, vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem);
    vlSelf->auriga_harness__DOT__u_core__DOT__rs1_data = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__rs2_data = VL_RAND_RESET_I(32);
    VL_RAND_RESET_W(100, vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o);
    vlSelf->auriga_harness__DOT__u_core__DOT__stall = VL_RAND_RESET_I(1);
    for (int __Vi0 = 0; __Vi0 < 32; ++__Vi0) {
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[__Vi0] = VL_RAND_RESET_I(32);
    }
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__unnamedblk1__DOT__i = 0;
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__program_counter_q = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__program_counter_d = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_d = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instr_req_d = VL_RAND_RESET_I(1);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instr_req_q = VL_RAND_RESET_I(1);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instr_valid_d = VL_RAND_RESET_I(1);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instr_valid_q = VL_RAND_RESET_I(1);
    for (int __Vi0 = 0; __Vi0 < 256; ++__Vi0) {
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__u_BranchPredictionUnit__DOT__BHT[__Vi0] = VL_RAND_RESET_I(2);
    }
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__u_BranchPredictionUnit__DOT__state = VL_RAND_RESET_I(2);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__u_BranchPredictionUnit__DOT__unnamedblk1__DOT__i = 0;
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mul_div_req_o = VL_RAND_RESET_I(1);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mul_div_op_o = VL_RAND_RESET_I(3);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mul_div_valid_o = VL_RAND_RESET_I(1);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__rs1_data = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__rs2_data = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mul_op = VL_RAND_RESET_I(3);
    VL_RAND_RESET_W(96, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d);
    VL_RAND_RESET_W(96, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__alu_ctrl = VL_RAND_RESET_I(5);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mem_ctrl = VL_RAND_RESET_I(6);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__branch_ctrl = VL_RAND_RESET_I(4);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl = VL_RAND_RESET_I(10);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__regfile_addr = VL_RAND_RESET_I(18);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__imm_full = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__program_cnt_q = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__is_mul_div = VL_RAND_RESET_I(1);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__is_mul = VL_RAND_RESET_I(1);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__is_div = VL_RAND_RESET_I(1);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__Vstatic__imm = VL_RAND_RESET_I(32);
    for (int __Vi0 = 0; __Vi0 < 32; ++__Vi0) {
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[__Vi0] = VL_RAND_RESET_I(32);
    }
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__unnamedblk1__DOT__i = 0;
    vlSelf->auriga_harness__DOT__u_core__DOT__u_hazard_detection__DOT__hazard_exe = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(100, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__alu_result_d);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__is_ecall = VL_RAND_RESET_I(1);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__is_ebreak = VL_RAND_RESET_I(1);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__is_mret = VL_RAND_RESET_I(1);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT____Vcellinp__u_mul_div_unit__valid_i = VL_RAND_RESET_I(1);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_alu__DOT__alu_out = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_alu__DOT__adder_result = VL_RAND_RESET_Q(33);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_alu__DOT__div_result = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_alu__DOT__rem_result = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_alu__DOT__branch_taken = VL_RAND_RESET_I(1);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_op_q = VL_RAND_RESET_I(3);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__valid_q = VL_RAND_RESET_I(1);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_result_unsigned = VL_RAND_RESET_Q(64);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__extended_a = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__extended_b = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_writeback__DOT__alu_result_q = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_writeback__DOT__mem_read_data_q = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_q = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__misa_q = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__misa_d = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mie_q = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mie_d = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mtvec_q = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mtvec_d = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mscratch_q = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mscratch_d = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mepc_q = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mepc_d = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mcause_q = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mcause_d = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mtval_q = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mtval_d = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mip_q = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mip_d = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mcycle_q = VL_RAND_RESET_Q(64);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mcycle_d = VL_RAND_RESET_Q(64);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__minstret_q = VL_RAND_RESET_Q(64);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__minstret_d = VL_RAND_RESET_Q(64);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mhartid_q = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sstatus_q = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sstatus_d = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sie_q = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sie_d = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__stvec_q = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__stvec_d = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sscratch_q = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sscratch_d = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sepc_q = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sepc_d = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__scause_q = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__scause_d = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__stval_q = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__stval_d = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sip_q = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sip_d = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__satp_q = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__satp_d = VL_RAND_RESET_I(32);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__priv_level_q = VL_RAND_RESET_I(2);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__priv_level_d = VL_RAND_RESET_I(2);
    vlSelf->__Vfunc_auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__update_pc__2__Vfuncout = VL_RAND_RESET_I(32);
    vlSelf->__Vdlyvdim0__auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile__v0 = 0;
    vlSelf->__Vdlyvval__auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile__v0 = VL_RAND_RESET_I(32);
    vlSelf->__Vdlyvset__auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile__v0 = 0;
    vlSelf->__Vdlyvset__auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile__v1 = 0;
    vlSelf->__Vdlyvdim0__auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile__v0 = 0;
    vlSelf->__Vdlyvval__auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile__v0 = VL_RAND_RESET_I(32);
    vlSelf->__Vdlyvset__auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile__v0 = 0;
    vlSelf->__Vdlyvset__auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile__v1 = 0;
    vlSelf->__Vtrigprevexpr___TOP__arst_ni__0 = VL_RAND_RESET_I(1);
    vlSelf->__Vtrigprevexpr___TOP__clk_i__0 = VL_RAND_RESET_I(1);
    for (int __Vi0 = 0; __Vi0 < 6; ++__Vi0) {
        vlSelf->__Vm_traceActivity[__Vi0] = 0;
    }
}
