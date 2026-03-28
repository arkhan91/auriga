// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vauriga_harness.h for the primary calling header

#include "Vauriga_harness__pch.h"
#include "Vauriga_harness__Syms.h"
#include "Vauriga_harness___024root.h"

#ifdef VL_DEBUG
VL_ATTR_COLD void Vauriga_harness___024root___dump_triggers__ico(Vauriga_harness___024root* vlSelf);
#endif  // VL_DEBUG

void Vauriga_harness___024root___eval_triggers__ico(Vauriga_harness___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root___eval_triggers__ico\n"); );
    // Body
    vlSelf->__VicoTriggered.set(0U, (IData)(vlSelf->__VicoFirstIteration));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vauriga_harness___024root___dump_triggers__ico(vlSelf);
    }
#endif
}

VL_INLINE_OPT void Vauriga_harness___024root___ico_sequent__TOP__0(Vauriga_harness___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root___ico_sequent__TOP__0\n"); );
    // Body
    if (VL_UNLIKELY(((~ (IData)(vlSymsp->TOP____024unit.__VmonitorOff)) 
                     & (1U == vlSymsp->TOP____024unit.__VmonitorNum)))) {
        VL_WRITEF("%0t\t%b\t%b\t%x\t%x\t%x\n",64,VL_TIME_UNITED_Q(1),
                  -12,1,(IData)(vlSelf->clk_i),1,vlSelf->arst_ni,
                  32,vlSelf->inst_addr_o,32,vlSelf->auriga_harness__DOT__mock_inst_data,
                  32,vlSelf->data_mem_wdata_o);
    }
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vauriga_harness___024root___dump_triggers__act(Vauriga_harness___024root* vlSelf);
#endif  // VL_DEBUG

void Vauriga_harness___024root___eval_triggers__act(Vauriga_harness___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root___eval_triggers__act\n"); );
    // Body
    vlSelf->__VactTriggered.set(0U, (((~ (IData)(vlSelf->arst_ni)) 
                                      & (IData)(vlSelf->__Vtrigprevexpr___TOP__arst_ni__0)) 
                                     | ((IData)(vlSelf->clk_i) 
                                        & (~ (IData)(vlSelf->__Vtrigprevexpr___TOP__clk_i__0)))));
    vlSelf->__VactTriggered.set(1U, ((IData)(vlSelf->clk_i) 
                                     & (~ (IData)(vlSelf->__Vtrigprevexpr___TOP__clk_i__0))));
    vlSelf->__VactTriggered.set(2U, (((IData)(vlSelf->arst_ni) 
                                      & (~ (IData)(vlSelf->__Vtrigprevexpr___TOP__arst_ni__0))) 
                                     | ((IData)(vlSelf->clk_i) 
                                        & (~ (IData)(vlSelf->__Vtrigprevexpr___TOP__clk_i__0)))));
    vlSelf->__VactTriggered.set(3U, ((IData)(vlSelf->arst_ni) 
                                     & (~ (IData)(vlSelf->__Vtrigprevexpr___TOP__arst_ni__0))));
    vlSelf->__Vtrigprevexpr___TOP__arst_ni__0 = vlSelf->arst_ni;
    vlSelf->__Vtrigprevexpr___TOP__clk_i__0 = vlSelf->clk_i;
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vauriga_harness___024root___dump_triggers__act(vlSelf);
    }
#endif
}

VL_INLINE_OPT void Vauriga_harness___024root___nba_sequent__TOP__3(Vauriga_harness___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root___nba_sequent__TOP__3\n"); );
    // Body
    if (VL_UNLIKELY(((~ (IData)(vlSymsp->TOP____024unit.__VmonitorOff)) 
                     & (1U == vlSymsp->TOP____024unit.__VmonitorNum)))) {
        VL_WRITEF("%0t\t%b\t%b\t%x\t%x\t%x\n",64,VL_TIME_UNITED_Q(1),
                  -12,1,(IData)(vlSelf->clk_i),1,vlSelf->arst_ni,
                  32,vlSelf->inst_addr_o,32,vlSelf->auriga_harness__DOT__mock_inst_data,
                  32,vlSelf->data_mem_wdata_o);
    }
    if (vlSelf->__Vdlyvset__auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile__v0) {
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[vlSelf->__Vdlyvdim0__auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile__v0] 
            = vlSelf->__Vdlyvval__auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile__v0;
    }
    if (vlSelf->__Vdlyvset__auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile__v1) {
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[0U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[1U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[2U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[3U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[4U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[5U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[6U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[7U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[8U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[9U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[0xaU] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[0xbU] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[0xcU] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[0xdU] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[0xeU] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[0xfU] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[0x10U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[0x11U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[0x12U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[0x13U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[0x14U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[0x15U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[0x16U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[0x17U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[0x18U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[0x19U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[0x1aU] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[0x1bU] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[0x1cU] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[0x1dU] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[0x1eU] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[0x1fU] = 0U;
    }
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__regfile_addr 
        = ((0x1fffU & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__regfile_addr) 
           | (0x3e000U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q 
                          >> 2U)));
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__regfile_addr 
        = ((0x3f07fU & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__regfile_addr) 
           | (0xf80U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q 
                        >> 0xdU)));
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__regfile_addr 
        = ((0x3ffc1U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__regfile_addr) 
           | (0x3eU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q 
                       >> 6U)));
    if (vlSelf->__Vdlyvset__auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile__v0) {
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[vlSelf->__Vdlyvdim0__auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile__v0] 
            = vlSelf->__Vdlyvval__auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile__v0;
    }
    if (vlSelf->__Vdlyvset__auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile__v1) {
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[0U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[1U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[2U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[3U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[4U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[5U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[6U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[7U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[8U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[9U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[0xaU] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[0xbU] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[0xcU] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[0xdU] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[0xeU] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[0xfU] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[0x10U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[0x11U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[0x12U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[0x13U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[0x14U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[0x15U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[0x16U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[0x17U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[0x18U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[0x19U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[0x1aU] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[0x1bU] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[0x1cU] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[0x1dU] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[0x1eU] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[0x1fU] = 0U;
    }
    if (vlSelf->arst_ni) {
        if ((1U & (~ (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__stall_r)))) {
            vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[0U] 
                = vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U];
            vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                = vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[1U];
            vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] 
                = vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[2U];
        }
    } else {
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[0U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] = 0U;
    }
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__alu_ctrl = 0U;
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl = 0U;
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mem_ctrl = 0U;
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__branch_ctrl = 0U;
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
        = (1U | vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
        = (3U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[1U] 
        = (0xffe00000U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[1U]);
    if ((0x40U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
        if ((0x20U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
            if ((0x10U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
                if ((8U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
                    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                        = (1U | vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
                } else if ((4U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
                    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                        = (1U | vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
                } else if ((2U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
                    if ((1U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
                        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__alu_ctrl 
                            = (0x1dU & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__alu_ctrl));
                        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                            = (0xfffffffeU & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
                        if ((0x4000U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
                            if ((0x2000U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
                                vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[1U] 
                                    = ((0xffe0003fU 
                                        & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[1U]) 
                                       | (((0x1000U 
                                            & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)
                                            ? (0x7000U 
                                               | (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q 
                                                  >> 0x14U))
                                            : (0x6000U 
                                               | (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q 
                                                  >> 0x14U))) 
                                          << 6U));
                            } else if ((0x1000U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
                                vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[1U] 
                                    = ((0xffe0003fU 
                                        & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[1U]) 
                                       | (0xffffffc0U 
                                          & (0x140000U 
                                             | (0x3ffc0U 
                                                & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q 
                                                   >> 0xeU)))));
                            } else {
                                vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                                    = (1U | vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
                            }
                        } else if ((0x2000U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
                            vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[1U] 
                                = ((0xffe0003fU & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[1U]) 
                                   | (((0x1000U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)
                                        ? (0x3000U 
                                           | (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q 
                                              >> 0x14U))
                                        : (0x2000U 
                                           | (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q 
                                              >> 0x14U))) 
                                      << 6U));
                        } else if ((0x1000U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
                            vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[1U] 
                                = ((0xffe0003fU & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[1U]) 
                                   | (0xffffffc0U & 
                                      (0x40000U | (0x3ffc0U 
                                                   & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q 
                                                      >> 0xeU)))));
                        } else if ((0U == (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q 
                                           >> 0x14U))) {
                            vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[1U] 
                                = (0x80000U | (0xffe3ffffU 
                                               & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[1U]));
                        } else if ((1U == (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q 
                                           >> 0x14U))) {
                            vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[1U] 
                                = (0xc0000U | (0xffe3ffffU 
                                               & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[1U]));
                        } else if ((0x302U != (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q 
                                               >> 0x14U))) {
                            if ((0x102U != (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q 
                                            >> 0x14U))) {
                                vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                                    = (1U | vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
                            }
                        }
                    } else {
                        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                            = (1U | vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
                    }
                } else {
                    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                        = (1U | vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
                }
            } else if ((8U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
                if ((4U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
                    if ((2U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
                        if ((1U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
                            vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl 
                                = (0x100U | (0x3fU 
                                             & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl)));
                            vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__alu_ctrl 
                                = (2U | (1U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__alu_ctrl)));
                            vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                                = (0xfffffffeU & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
                        } else {
                            vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                                = (1U | vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
                        }
                    } else {
                        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                            = (1U | vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
                    }
                } else {
                    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                        = (1U | vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
                }
            } else if ((4U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
                if ((2U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
                    if ((1U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
                        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl 
                            = (0x100U | (0x3fU & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl)));
                        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__alu_ctrl 
                            = (2U | (1U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__alu_ctrl)));
                        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                            = (0xfffffffeU & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
                    } else {
                        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                            = (1U | vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
                    }
                } else {
                    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                        = (1U | vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
                }
            } else if ((2U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
                if ((1U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
                    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl 
                        = (0x140U | (0x3fU & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl)));
                    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__branch_ctrl 
                        = (1U | (0xeU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q 
                                         >> 0xbU)));
                    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                        = (0xfffffffeU & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
                } else {
                    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                        = (1U | vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
                }
            } else {
                vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                    = (1U | vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
            }
        } else {
            vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                = (1U | vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
        }
    } else if ((0x20U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
        if ((0x10U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
            if ((8U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
                vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                    = (1U | vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
            } else if ((4U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
                if ((2U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
                    if ((1U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
                        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl 
                            = (0xffU & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl));
                        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__alu_ctrl 
                            = (2U | (1U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__alu_ctrl)));
                        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                            = (0xfffffffeU & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
                    } else {
                        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                            = (1U | vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
                    }
                } else {
                    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                        = (1U | vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
                }
            } else if ((2U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
                if ((1U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
                    if (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__is_mul_div) {
                        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__alu_ctrl 
                            = (0x1dU & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__alu_ctrl));
                        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                            = ((0xffffffc3U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]) 
                               | (0xfffffffcU & (4U 
                                                 | ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mul_op) 
                                                    << 3U))));
                        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                            = (0xfffffffeU & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
                    } else {
                        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl 
                            = (0x140U | (0x3fU & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl)));
                        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__alu_ctrl 
                            = (2U | ((0x1cU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q 
                                               >> 0xaU)) 
                                     | (1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q 
                                              >> 0x1eU))));
                        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                            = (0xfffffffeU & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
                    }
                } else {
                    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                        = (1U | vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
                }
            } else {
                vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                    = (1U | vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
            }
        } else if ((8U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
            vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                = (1U | vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
        } else if ((4U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
            vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                = (1U | vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
        } else if ((2U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
            if ((1U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
                vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl 
                    = (0x100U | (0x3fU & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl)));
                vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__alu_ctrl 
                    = (2U | (1U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__alu_ctrl)));
                vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mem_ctrl 
                    = (4U | (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mem_ctrl));
                vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                    = (0xfffffffeU & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
                vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mem_ctrl 
                    = (1U | (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mem_ctrl));
                vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mem_ctrl 
                    = ((7U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mem_ctrl)) 
                       | (0x38U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q 
                                   >> 9U)));
            } else {
                vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                    = (1U | vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
            }
        } else {
            vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                = (1U | vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
        }
    } else if ((0x10U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
        if ((8U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
            if ((4U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
                if ((2U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
                    if ((1U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
                        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__alu_ctrl 
                            = (0x1dU & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__alu_ctrl));
                        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                            = (0xfffffffeU & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
                    } else {
                        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                            = (1U | vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
                    }
                } else {
                    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                        = (1U | vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
                }
            } else {
                vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                    = (1U | vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
            }
        } else if ((4U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
            if ((2U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
                if ((1U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
                    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl 
                        = (0xffU & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl));
                    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__alu_ctrl 
                        = (2U | (1U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__alu_ctrl)));
                    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                        = (0xfffffffeU & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
                } else {
                    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                        = (1U | vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
                }
            } else {
                vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                    = (1U | vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
            }
        } else if ((2U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
            if ((1U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
                vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl 
                    = (0x100U | (0x3fU & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl)));
                vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__alu_ctrl 
                    = (2U | ((0x1cU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q 
                                       >> 0xaU)) | 
                             (1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q 
                                    >> 0x1eU))));
                vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                    = (0xfffffffeU & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
            } else {
                vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                    = (1U | vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
            }
        } else {
            vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                = (1U | vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
        }
    } else if ((8U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
            = (1U | vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
    } else if ((4U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
            = (1U | vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
    } else if ((2U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
        if ((1U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)) {
            vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl 
                = (0x100U | (0x3fU & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl)));
            vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__alu_ctrl 
                = (2U | (1U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__alu_ctrl)));
            vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mem_ctrl 
                = ((1U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mem_ctrl)) 
                   | (6U | (0x38U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q 
                                     >> 9U))));
            vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                = (0xfffffffeU & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
        } else {
            vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                = (1U | vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
        }
    } else {
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
            = (1U | vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U]);
    }
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[1U] 
        = ((0x1fffffU & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[1U]) 
           | (0xffe00000U & (((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__branch_ctrl) 
                              << 0x1fU) | ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl) 
                                           << 0x15U))));
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[2U] 
        = ((0xffffc000U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[2U]) 
           | (0x1fffffU & ((0x1ffe00U & ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__alu_ctrl) 
                                         << 9U)) | 
                           ((0x1ffff8U & ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mem_ctrl) 
                                          << 3U)) | 
                            ((0x1fffffU & ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__branch_ctrl) 
                                           >> 1U)) 
                             | ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl) 
                                >> 0xbU))))));
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[2U] 
        = ((0x1ffU & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[2U]) 
           | (0xfffffe00U & ((vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__regfile_addr 
                              << 0xeU) | ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__alu_ctrl) 
                                          << 9U))));
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[1U] 
        = ((0x1fffffU & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[1U]) 
           | (0xffe00000U & (((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__branch_ctrl) 
                              << 0x1fU) | ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl) 
                                           << 0x15U))));
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[2U] 
        = ((0xfffffff8U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[2U]) 
           | (0x1fffffU & ((0x1fffffU & ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__branch_ctrl) 
                                         >> 1U)) | 
                           ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl) 
                            >> 0xbU))));
    vlSelf->auriga_harness__DOT__u_core__DOT__stall_r 
        = ((IData)(vlSelf->arst_ni) && (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__stall_comb));
    vlSelf->auriga_harness__DOT__u_core__DOT__forward_a = 0U;
    vlSelf->auriga_harness__DOT__u_core__DOT__forward_b = 0U;
    vlSelf->auriga_harness__DOT__u_core__DOT__forward_data_a = 0U;
    if ((((0U != (0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[1U] 
                           >> 0x15U))) & ((vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] 
                                           >> 0x1bU) 
                                          == (0x1fU 
                                              & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                                                 >> 0xfU)))) 
         & (0U != (0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                            >> 0xfU))))) {
        vlSelf->auriga_harness__DOT__u_core__DOT__forward_a = 1U;
        vlSelf->auriga_harness__DOT__u_core__DOT__forward_data_a 
            = vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[0U];
    } else if ((((0U != (0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[1U] 
                                  >> 0x15U))) & ((vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] 
                                                  >> 0x1bU) 
                                                 == 
                                                 (0x1fU 
                                                  & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U] 
                                                     >> 0xfU)))) 
                & (0U != (0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U] 
                                   >> 0xfU))))) {
        vlSelf->auriga_harness__DOT__u_core__DOT__forward_a = 2U;
        vlSelf->auriga_harness__DOT__u_core__DOT__forward_data_a 
            = vlSelf->auriga_harness__DOT__u_core__DOT__alu_result_mem;
    } else if ((((0U != (0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[1U] 
                                  >> 0x15U))) & ((vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] 
                                                  >> 0x1bU) 
                                                 == 
                                                 (0x1fU 
                                                  & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U] 
                                                     >> 0xfU)))) 
                & (0U != (0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U] 
                                   >> 0xfU))))) {
        vlSelf->auriga_harness__DOT__u_core__DOT__forward_a = 3U;
        vlSelf->auriga_harness__DOT__u_core__DOT__forward_data_a 
            = vlSelf->auriga_harness__DOT__u_core__DOT__alu_result_wb;
    }
    vlSelf->auriga_harness__DOT__u_core__DOT__forward_data_b = 0U;
    if ((((0U != (0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[1U] 
                           >> 0x15U))) & ((0x1fU & 
                                           (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] 
                                            >> 0x15U)) 
                                          == (0x1fU 
                                              & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                                                 >> 0xfU)))) 
         & (0U != (0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                            >> 0xfU))))) {
        vlSelf->auriga_harness__DOT__u_core__DOT__forward_b = 1U;
        vlSelf->auriga_harness__DOT__u_core__DOT__forward_data_b 
            = vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[0U];
    } else if ((((0U != (0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[1U] 
                                  >> 0x15U))) & ((0x1fU 
                                                  & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] 
                                                     >> 0x15U)) 
                                                 == 
                                                 (0x1fU 
                                                  & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U] 
                                                     >> 0xfU)))) 
                & (0U != (0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U] 
                                   >> 0xfU))))) {
        vlSelf->auriga_harness__DOT__u_core__DOT__forward_b = 2U;
        vlSelf->auriga_harness__DOT__u_core__DOT__forward_data_b 
            = vlSelf->auriga_harness__DOT__u_core__DOT__alu_result_mem;
    } else if ((((0U != (0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[1U] 
                                  >> 0x15U))) & ((0x1fU 
                                                  & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] 
                                                     >> 0x15U)) 
                                                 == 
                                                 (0x1fU 
                                                  & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U] 
                                                     >> 0xfU)))) 
                & (0U != (0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U] 
                                   >> 0xfU))))) {
        vlSelf->auriga_harness__DOT__u_core__DOT__forward_b = 3U;
        vlSelf->auriga_harness__DOT__u_core__DOT__forward_data_b 
            = vlSelf->auriga_harness__DOT__u_core__DOT__alu_result_wb;
    }
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_alu__DOT__branch_taken = 0U;
    if ((vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
         >> 0x1fU)) {
        vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_alu__DOT__branch_taken 
            = ((4U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U])
                ? ((2U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U])
                    ? ((1U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U])
                        ? (vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U] 
                           >= vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[1U])
                        : (vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U] 
                           < vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[1U]))
                    : ((1U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U])
                        ? VL_GTES_III(32, vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U], 
                                      vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[1U])
                        : VL_LTS_III(32, vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U], 
                                     vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[1U])))
                : ((1U & (~ (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] 
                             >> 1U))) && ((1U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U])
                                           ? (vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U] 
                                              != vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[1U])
                                           : (vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U] 
                                              == vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[1U]))));
    }
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_alu__DOT__adder_result 
        = (0x1ffffffffULL & ((QData)((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U])) 
                             + ((0x200U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U])
                                 ? (- (QData)((IData)(
                                                      vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[1U])))
                                 : (QData)((IData)(
                                                   vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[1U])))));
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__is_mret 
        = (IData)((0xc080U == (0x1fffc0U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])));
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__is_ecall 
        = (IData)((0U == (0x1fffc0U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])));
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__is_ebreak 
        = (IData)((0x40U == (0x1fffc0U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])));
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_alu__DOT__alu_out 
        = ((0x2000U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U])
            ? ((0x1000U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U])
                ? ((0x800U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U])
                    ? (vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U] 
                       & vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[1U])
                    : (vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U] 
                       | vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[1U]))
                : ((0x800U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U])
                    ? (vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U] 
                       >> (0x1fU & vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[1U]))
                    : (vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U] 
                       ^ vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[1U])))
            : ((0x1000U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U])
                ? ((0x800U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U])
                    ? ((vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U] 
                        < vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[1U])
                        ? 1U : 0U) : (VL_LTS_III(32, 
                                                 vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U], 
                                                 vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[1U])
                                       ? 1U : 0U)) : 
               ((0x800U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U])
                 ? (vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U] 
                    << (0x1fU & vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[1U]))
                 : (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_alu__DOT__adder_result))));
    vlSelf->auriga_harness__DOT__u_core__DOT__exc_cause = 2U;
    vlSelf->auriga_harness__DOT__u_core__DOT__mret = 0U;
    vlSelf->auriga_harness__DOT__u_core__DOT__sret = 0U;
    if ((1U & (~ (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__is_ecall)))) {
        if ((1U & (~ (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__is_ebreak)))) {
            if (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__is_mret) {
                vlSelf->auriga_harness__DOT__u_core__DOT__mret = 1U;
            }
            if ((1U & (~ (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__is_mret)))) {
                if ((IData)((0x4080U == (0x1fffc0U 
                                         & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])))) {
                    vlSelf->auriga_harness__DOT__u_core__DOT__sret = 1U;
                }
            }
        }
    }
    vlSelf->auriga_harness__DOT__u_core__DOT__exception = 0U;
    if (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__is_ecall) {
        vlSelf->auriga_harness__DOT__u_core__DOT__exc_cause = 0xbU;
        vlSelf->auriga_harness__DOT__u_core__DOT__exception = 1U;
    } else if (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__is_ebreak) {
        vlSelf->auriga_harness__DOT__u_core__DOT__exc_cause = 3U;
        vlSelf->auriga_harness__DOT__u_core__DOT__exception = 1U;
    }
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT____Vcellinp__u_mul_div_unit__valid_i 
        = (1U & ((~ (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__stall_r)) 
                 & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[0U] 
                    >> 2U)));
    vlSelf->auriga_harness__DOT__u_core__DOT__csr_en 
        = ((~ (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__stall_r)) 
           & (0U != (7U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                           >> 0x12U))));
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__alu_result_d[0U] 
        = (IData)((((QData)((IData)((vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U] 
                                     == vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[1U]))) 
                    << 0x22U) | (((QData)((IData)((0U 
                                                   == vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_alu__DOT__alu_out))) 
                                  << 0x21U) | (((QData)((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_alu__DOT__branch_taken)) 
                                                << 0x20U) 
                                               | (QData)((IData)(
                                                                 (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__program_cnt_q 
                                                                  + 
                                                                  VL_SHIFTL_III(32,32,32, 
                                                                                vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[0U], 1U))))))));
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__alu_result_d[1U] 
        = (((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_alu__DOT__adder_result) 
            << 3U) | (IData)(((((QData)((IData)((vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U] 
                                                 == 
                                                 vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[1U]))) 
                                << 0x22U) | (((QData)((IData)(
                                                              (0U 
                                                               == vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_alu__DOT__alu_out))) 
                                              << 0x21U) 
                                             | (((QData)((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_alu__DOT__branch_taken)) 
                                                 << 0x20U) 
                                                | (QData)((IData)(
                                                                  (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__program_cnt_q 
                                                                   + 
                                                                   VL_SHIFTL_III(32,32,32, 
                                                                                vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[0U], 1U))))))) 
                              >> 0x20U)));
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__alu_result_d[2U] 
        = ((vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_alu__DOT__alu_out 
            << 4U) | (((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_alu__DOT__adder_result) 
                       >> 0x1dU) | ((IData)((vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_alu__DOT__adder_result 
                                             >> 0x20U)) 
                                    << 3U)));
    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__alu_result_d[3U] 
        = (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_alu__DOT__alu_out 
           >> 0x1cU);
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__priv_level_d 
        = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__priv_level_q;
    if (vlSelf->auriga_harness__DOT__u_core__DOT__exception) {
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__priv_level_d = 3U;
    }
    if (vlSelf->auriga_harness__DOT__u_core__DOT__mret) {
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__priv_level_d 
            = (3U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_q 
                     >> 0xbU));
    }
    vlSelf->auriga_harness__DOT__u_core__DOT__u_hazard_detection__DOT__hazard_exe = 0U;
    if ((((vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
           >> 5U) & (0U != (0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                                     >> 0xfU)))) & 
         (((0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                     >> 0xfU)) == (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] 
                                   >> 0x1bU)) | ((0x1fU 
                                                  & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                                                     >> 0xfU)) 
                                                 == 
                                                 (0x1fU 
                                                  & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] 
                                                     >> 0x15U)))))) {
        vlSelf->auriga_harness__DOT__u_core__DOT__u_hazard_detection__DOT__hazard_exe = 1U;
    }
    vlSelf->auriga_harness__DOT__u_core__DOT__stall_comb 
        = ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_hazard_detection__DOT__hazard_exe) 
           | ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT____Vcellinp__u_mul_div_unit__valid_i) 
              | (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__valid_q)));
    vlSelf->auriga_harness__DOT__u_core__DOT__csr_rdata = 0U;
    vlSelf->auriga_harness__DOT__u_core__DOT__csr_valid = 0U;
    if (vlSelf->auriga_harness__DOT__u_core__DOT__csr_en) {
        if ((0x20000U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])) {
            if ((0x10000U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])) {
                vlSelf->auriga_harness__DOT__u_core__DOT__csr_rdata 
                    = ((0x8000U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                        ? ((0x4000U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                            ? ((0x2000U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                ? 0U : ((0x1000U & 
                                         vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                         ? 0U : ((0x800U 
                                                  & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                  ? 0U
                                                  : 
                                                 ((0x400U 
                                                   & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                   ? 
                                                  ((0x200U 
                                                    & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                    ? 0U
                                                    : 
                                                   ((0x100U 
                                                     & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                     ? 
                                                    ((0x80U 
                                                      & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                      ? 0U
                                                      : 
                                                     ((0x40U 
                                                       & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                       ? 0U
                                                       : vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mhartid_q))
                                                     : 0U))
                                                   : 0U))))
                            : 0U) : 0U);
                vlSelf->auriga_harness__DOT__u_core__DOT__csr_valid 
                    = ((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                              >> 0xfU)) && ((1U & (
                                                   vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                   >> 0xeU)) 
                                            && ((1U 
                                                 & (~ 
                                                    (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                     >> 0xdU))) 
                                                && ((1U 
                                                     & (~ 
                                                        (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                         >> 0xcU))) 
                                                    && ((1U 
                                                         & (~ 
                                                            (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                             >> 0xbU))) 
                                                        && ((1U 
                                                             & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                                >> 0xaU)) 
                                                            && ((1U 
                                                                 & (~ 
                                                                    (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                                     >> 9U))) 
                                                                && ((1U 
                                                                     & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                                        >> 8U)) 
                                                                    && ((1U 
                                                                         & (~ 
                                                                            (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                                             >> 7U))) 
                                                                        && (1U 
                                                                            & (~ 
                                                                               (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                                                >> 6U))))))))))));
            } else {
                vlSelf->auriga_harness__DOT__u_core__DOT__csr_rdata 
                    = ((0x8000U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                        ? ((0x4000U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                            ? ((0x2000U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                ? 0U : ((0x1000U & 
                                         vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                         ? 0U : ((0x800U 
                                                  & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                  ? 0U
                                                  : 
                                                 ((0x400U 
                                                   & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                   ? 0U
                                                   : 
                                                  ((0x200U 
                                                    & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                    ? 0U
                                                    : 
                                                   ((0x100U 
                                                     & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                     ? 0U
                                                     : 
                                                    ((0x80U 
                                                      & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                      ? 
                                                     ((0x40U 
                                                       & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                       ? 0U
                                                       : (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__minstret_q))
                                                      : 
                                                     ((0x40U 
                                                       & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                       ? 0U
                                                       : (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mcycle_q)))))))))
                            : 0U) : 0U);
                vlSelf->auriga_harness__DOT__u_core__DOT__csr_valid 
                    = ((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                              >> 0xfU)) && ((1U & (
                                                   vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                   >> 0xeU)) 
                                            && ((1U 
                                                 & (~ 
                                                    (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                     >> 0xdU))) 
                                                && ((1U 
                                                     & (~ 
                                                        (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                         >> 0xcU))) 
                                                    && ((1U 
                                                         & (~ 
                                                            (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                             >> 0xbU))) 
                                                        && ((1U 
                                                             & (~ 
                                                                (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                                 >> 0xaU))) 
                                                            && ((1U 
                                                                 & (~ 
                                                                    (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                                     >> 9U))) 
                                                                && ((1U 
                                                                     & (~ 
                                                                        (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                                         >> 8U))) 
                                                                    && (1U 
                                                                        & ((0x80U 
                                                                            & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                                            ? 
                                                                           (~ 
                                                                            (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                                             >> 6U))
                                                                            : 
                                                                           (~ 
                                                                            (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                                             >> 6U))))))))))));
            }
        } else {
            vlSelf->auriga_harness__DOT__u_core__DOT__csr_rdata 
                = ((0x10000U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                    ? 0U : ((0x8000U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                             ? ((0x4000U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                 ? ((0x2000U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                     ? 0U : ((0x1000U 
                                              & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                              ? ((0x800U 
                                                  & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                  ? 0U
                                                  : 
                                                 ((0x400U 
                                                   & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                   ? 0U
                                                   : 
                                                  ((0x200U 
                                                    & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                    ? 0U
                                                    : 
                                                   ((0x100U 
                                                     & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                     ? 
                                                    ((0x80U 
                                                      & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                      ? 0U
                                                      : 
                                                     ((0x40U 
                                                       & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                       ? 0U
                                                       : vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mip_q))
                                                     : 
                                                    ((0x80U 
                                                      & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                      ? 
                                                     ((0x40U 
                                                       & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                       ? vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mtval_q
                                                       : vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mcause_q)
                                                      : 
                                                     ((0x40U 
                                                       & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                       ? vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mepc_q
                                                       : vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mscratch_q))))))
                                              : ((0x800U 
                                                  & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                  ? 0U
                                                  : 
                                                 ((0x400U 
                                                   & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                   ? 0U
                                                   : 
                                                  ((0x200U 
                                                    & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                    ? 0U
                                                    : 
                                                   ((0x100U 
                                                     & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                     ? 
                                                    ((0x80U 
                                                      & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                      ? 0U
                                                      : 
                                                     ((0x40U 
                                                       & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                       ? vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mtvec_q
                                                       : vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mie_q))
                                                     : 
                                                    ((0x80U 
                                                      & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                      ? 0U
                                                      : 
                                                     ((0x40U 
                                                       & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                       ? vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__misa_q
                                                       : vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_q))))))))
                                 : 0U) : ((0x4000U 
                                           & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                           ? ((0x2000U 
                                               & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                               ? ((0x1000U 
                                                   & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                   ? 0U
                                                   : 
                                                  ((0x800U 
                                                    & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                    ? 0U
                                                    : 
                                                   ((0x400U 
                                                     & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                     ? 0U
                                                     : 
                                                    ((0x200U 
                                                      & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                      ? 0U
                                                      : 
                                                     ((0x100U 
                                                       & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                       ? 0U
                                                       : 
                                                      ((0x80U 
                                                        & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                        ? 0U
                                                        : 
                                                       ((0x40U 
                                                         & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                         ? 0U
                                                         : vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__satp_q)))))))
                                               : ((0x1000U 
                                                   & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                   ? 
                                                  ((0x800U 
                                                    & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                    ? 0U
                                                    : 
                                                   ((0x400U 
                                                     & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                     ? 0U
                                                     : 
                                                    ((0x200U 
                                                      & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                      ? 0U
                                                      : 
                                                     ((0x100U 
                                                       & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                       ? 
                                                      ((0x80U 
                                                        & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                        ? 0U
                                                        : 
                                                       ((0x40U 
                                                         & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                         ? 0U
                                                         : vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sip_q))
                                                       : 
                                                      ((0x80U 
                                                        & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                        ? 
                                                       ((0x40U 
                                                         & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                         ? vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__stval_q
                                                         : vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__scause_q)
                                                        : 
                                                       ((0x40U 
                                                         & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                         ? vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sepc_q
                                                         : vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sscratch_q))))))
                                                   : 
                                                  ((0x800U 
                                                    & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                    ? 0U
                                                    : 
                                                   ((0x400U 
                                                     & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                     ? 0U
                                                     : 
                                                    ((0x200U 
                                                      & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                      ? 0U
                                                      : 
                                                     ((0x100U 
                                                       & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                       ? 
                                                      ((0x80U 
                                                        & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                        ? 0U
                                                        : 
                                                       ((0x40U 
                                                         & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                         ? vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__stvec_q
                                                         : vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sie_q))
                                                       : 
                                                      ((0x80U 
                                                        & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                        ? 0U
                                                        : 
                                                       ((0x40U 
                                                         & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                         ? 0U
                                                         : vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sstatus_q))))))))
                                           : 0U)));
            vlSelf->auriga_harness__DOT__u_core__DOT__csr_valid 
                = ((1U & (~ (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                             >> 0x10U))) && ((0x8000U 
                                              & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                              ? ((1U 
                                                  & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                     >> 0xeU)) 
                                                 && ((1U 
                                                      & (~ 
                                                         (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                          >> 0xdU))) 
                                                     && ((0x1000U 
                                                          & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                          ? 
                                                         ((1U 
                                                           & (~ 
                                                              (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                               >> 0xbU))) 
                                                          && ((1U 
                                                               & (~ 
                                                                  (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                                   >> 0xaU))) 
                                                              && ((1U 
                                                                   & (~ 
                                                                      (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                                       >> 9U))) 
                                                                  && ((1U 
                                                                       & (~ 
                                                                          (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                                           >> 8U))) 
                                                                      || ((1U 
                                                                           & (~ 
                                                                              (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                                               >> 7U))) 
                                                                          && (1U 
                                                                              & (~ 
                                                                                (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                                                >> 6U))))))))
                                                          : 
                                                         ((1U 
                                                           & (~ 
                                                              (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                               >> 0xbU))) 
                                                          && ((1U 
                                                               & (~ 
                                                                  (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                                   >> 0xaU))) 
                                                              && ((1U 
                                                                   & (~ 
                                                                      (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                                       >> 9U))) 
                                                                  && (1U 
                                                                      & ((0x100U 
                                                                          & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                                          ? 
                                                                         (~ 
                                                                          (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                                           >> 7U))
                                                                          : 
                                                                         (~ 
                                                                          (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                                           >> 7U))))))))))
                                              : ((1U 
                                                  & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                     >> 0xeU)) 
                                                 && ((0x2000U 
                                                      & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                      ? 
                                                     ((1U 
                                                       & (~ 
                                                          (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                           >> 0xcU))) 
                                                      && ((1U 
                                                           & (~ 
                                                              (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                               >> 0xbU))) 
                                                          && ((1U 
                                                               & (~ 
                                                                  (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                                   >> 0xaU))) 
                                                              && ((1U 
                                                                   & (~ 
                                                                      (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                                       >> 9U))) 
                                                                  && ((1U 
                                                                       & (~ 
                                                                          (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                                           >> 8U))) 
                                                                      && ((1U 
                                                                           & (~ 
                                                                              (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                                               >> 7U))) 
                                                                          && (1U 
                                                                              & (~ 
                                                                                (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                                                >> 6U)))))))))
                                                      : 
                                                     ((0x1000U 
                                                       & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                       ? 
                                                      ((1U 
                                                        & (~ 
                                                           (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                            >> 0xbU))) 
                                                       && ((1U 
                                                            & (~ 
                                                               (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                                >> 0xaU))) 
                                                           && ((1U 
                                                                & (~ 
                                                                   (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                                    >> 9U))) 
                                                               && ((1U 
                                                                    & (~ 
                                                                       (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                                        >> 8U))) 
                                                                   || ((1U 
                                                                        & (~ 
                                                                           (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                                            >> 7U))) 
                                                                       && (1U 
                                                                           & (~ 
                                                                              (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                                               >> 6U))))))))
                                                       : 
                                                      ((1U 
                                                        & (~ 
                                                           (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                            >> 0xbU))) 
                                                       && ((1U 
                                                            & (~ 
                                                               (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                                >> 0xaU))) 
                                                           && ((1U 
                                                                & (~ 
                                                                   (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                                    >> 9U))) 
                                                               && (1U 
                                                                   & ((0x100U 
                                                                       & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])
                                                                       ? 
                                                                      (~ 
                                                                       (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                                        >> 7U))
                                                                       : 
                                                                      ((1U 
                                                                        & (~ 
                                                                           (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                                            >> 7U))) 
                                                                       && (1U 
                                                                           & (~ 
                                                                              (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                                               >> 6U))))))))))))));
        }
    }
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sepc_d 
        = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sepc_q;
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sscratch_d 
        = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sscratch_q;
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__stvec_d 
        = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__stvec_q;
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sie_d 
        = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sie_q;
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sstatus_d 
        = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sstatus_q;
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mtvec_d 
        = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mtvec_q;
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mie_d 
        = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mie_q;
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__misa_d 
        = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__misa_q;
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__scause_d 
        = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__scause_q;
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__stval_d 
        = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__stval_q;
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mscratch_d 
        = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mscratch_q;
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__satp_d 
        = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__satp_q;
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mtval_d 
        = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mtval_q;
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mepc_d 
        = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mepc_q;
    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mcause_d 
        = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mcause_q;
    if (((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__csr_en) 
         & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__csr_valid))) {
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d 
            = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_q;
        if ((1U == (7U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                          >> 0x12U)))) {
            if ((1U & (~ ((((((((0x300U == (0xfffU 
                                            & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                               >> 6U))) 
                                | (0x301U == (0xfffU 
                                              & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                 >> 6U)))) 
                               | (0x304U == (0xfffU 
                                             & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                >> 6U)))) 
                              | (0x305U == (0xfffU 
                                            & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                               >> 6U)))) 
                             | (0x340U == (0xfffU & 
                                           (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                            >> 6U)))) 
                            | (0x341U == (0xfffU & 
                                          (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                           >> 6U)))) 
                           | (0x342U == (0xfffU & (
                                                   vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                   >> 6U)))) 
                          | (0x343U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                  >> 6U))))))) {
                if (((((((((0x100U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                 >> 6U))) 
                           | (0x104U == (0xfffU & (
                                                   vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                   >> 6U)))) 
                          | (0x105U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                  >> 6U)))) 
                         | (0x140U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                 >> 6U)))) 
                        | (0x141U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                >> 6U)))) 
                       | (0x142U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                               >> 6U)))) 
                      | (0x143U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                              >> 6U)))) 
                     | (0x180U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                             >> 6U))))) {
                    if ((0x100U != (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                              >> 6U)))) {
                        if ((0x104U != (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                  >> 6U)))) {
                            if ((0x105U != (0xfffU 
                                            & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                               >> 6U)))) {
                                if ((0x140U != (0xfffU 
                                                & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                   >> 6U)))) {
                                    if ((0x141U == 
                                         (0xfffU & 
                                          (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                           >> 6U)))) {
                                        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sepc_d 
                                            = vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U];
                                    }
                                    if ((0x141U != 
                                         (0xfffU & 
                                          (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                           >> 6U)))) {
                                        if ((0x142U 
                                             == (0xfffU 
                                                 & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                    >> 6U)))) {
                                            vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__scause_d 
                                                = vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U];
                                        }
                                        if ((0x142U 
                                             != (0xfffU 
                                                 & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                    >> 6U)))) {
                                            if ((0x143U 
                                                 == 
                                                 (0xfffU 
                                                  & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                     >> 6U)))) {
                                                vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__stval_d 
                                                    = 
                                                    vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U];
                                            }
                                            if ((0x143U 
                                                 != 
                                                 (0xfffU 
                                                  & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                     >> 6U)))) {
                                                vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__satp_d 
                                                    = 
                                                    vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U];
                                            }
                                        }
                                    }
                                }
                                if ((0x140U == (0xfffU 
                                                & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                   >> 6U)))) {
                                    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sscratch_d 
                                        = vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U];
                                }
                            }
                            if ((0x105U == (0xfffU 
                                            & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                               >> 6U)))) {
                                vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__stvec_d 
                                    = vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U];
                            }
                        }
                        if ((0x104U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                  >> 6U)))) {
                            vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sie_d 
                                = vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U];
                        }
                    }
                    if ((0x100U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                              >> 6U)))) {
                        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sstatus_d 
                            = vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U];
                    }
                }
            }
            if (((((((((0x300U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                             >> 6U))) 
                       | (0x301U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                               >> 6U)))) 
                      | (0x304U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                              >> 6U)))) 
                     | (0x305U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                             >> 6U)))) 
                    | (0x340U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                            >> 6U)))) 
                   | (0x341U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                           >> 6U)))) 
                  | (0x342U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                          >> 6U)))) 
                 | (0x343U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                         >> 6U))))) {
                if ((0x300U != (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                          >> 6U)))) {
                    if ((0x301U != (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                              >> 6U)))) {
                        if ((0x304U != (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                  >> 6U)))) {
                            if ((0x305U == (0xfffU 
                                            & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                               >> 6U)))) {
                                vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mtvec_d 
                                    = vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U];
                            }
                            if ((0x305U != (0xfffU 
                                            & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                               >> 6U)))) {
                                if ((0x340U == (0xfffU 
                                                & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                   >> 6U)))) {
                                    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mscratch_d 
                                        = vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U];
                                }
                                if ((0x340U != (0xfffU 
                                                & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                   >> 6U)))) {
                                    if ((0x341U != 
                                         (0xfffU & 
                                          (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                           >> 6U)))) {
                                        if ((0x342U 
                                             != (0xfffU 
                                                 & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                    >> 6U)))) {
                                            vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mtval_d 
                                                = vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U];
                                        }
                                        if ((0x342U 
                                             == (0xfffU 
                                                 & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                    >> 6U)))) {
                                            vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mcause_d 
                                                = vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U];
                                        }
                                    }
                                    if ((0x341U == 
                                         (0xfffU & 
                                          (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                           >> 6U)))) {
                                        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mepc_d 
                                            = vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U];
                                    }
                                }
                            }
                        }
                        if ((0x304U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                  >> 6U)))) {
                            vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mie_d 
                                = vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U];
                        }
                    }
                    if ((0x301U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                              >> 6U)))) {
                        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__misa_d 
                            = vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U];
                    }
                }
                if ((0x300U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                          >> 6U)))) {
                    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d 
                        = vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U];
                }
            }
        } else {
            if ((2U != (7U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                              >> 0x12U)))) {
                if ((3U != (7U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                  >> 0x12U)))) {
                    if ((5U == (7U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                      >> 0x12U)))) {
                        if ((1U & (~ ((((((((0x300U 
                                             == (0xfffU 
                                                 & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                    >> 6U))) 
                                            | (0x301U 
                                               == (0xfffU 
                                                   & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                      >> 6U)))) 
                                           | (0x304U 
                                              == (0xfffU 
                                                  & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                     >> 6U)))) 
                                          | (0x305U 
                                             == (0xfffU 
                                                 & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                    >> 6U)))) 
                                         | (0x340U 
                                            == (0xfffU 
                                                & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                   >> 6U)))) 
                                        | (0x341U == 
                                           (0xfffU 
                                            & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                               >> 6U)))) 
                                       | (0x342U == 
                                          (0xfffU & 
                                           (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                            >> 6U)))) 
                                      | (0x343U == 
                                         (0xfffU & 
                                          (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                           >> 6U))))))) {
                            if (((((((((0x100U == (0xfffU 
                                                   & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                      >> 6U))) 
                                       | (0x104U == 
                                          (0xfffU & 
                                           (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                            >> 6U)))) 
                                      | (0x105U == 
                                         (0xfffU & 
                                          (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                           >> 6U)))) 
                                     | (0x140U == (0xfffU 
                                                   & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                      >> 6U)))) 
                                    | (0x141U == (0xfffU 
                                                  & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                     >> 6U)))) 
                                   | (0x142U == (0xfffU 
                                                 & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                    >> 6U)))) 
                                  | (0x143U == (0xfffU 
                                                & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                   >> 6U)))) 
                                 | (0x180U == (0xfffU 
                                               & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                  >> 6U))))) {
                                if ((0x100U != (0xfffU 
                                                & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                   >> 6U)))) {
                                    if ((0x104U != 
                                         (0xfffU & 
                                          (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                           >> 6U)))) {
                                        if ((0x105U 
                                             != (0xfffU 
                                                 & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                    >> 6U)))) {
                                            if ((0x140U 
                                                 != 
                                                 (0xfffU 
                                                  & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                     >> 6U)))) {
                                                if (
                                                    (0x141U 
                                                     == 
                                                     (0xfffU 
                                                      & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                         >> 6U)))) {
                                                    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sepc_d 
                                                        = 
                                                        (0x1fU 
                                                         & vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U]);
                                                }
                                                if (
                                                    (0x141U 
                                                     != 
                                                     (0xfffU 
                                                      & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                         >> 6U)))) {
                                                    if (
                                                        (0x142U 
                                                         == 
                                                         (0xfffU 
                                                          & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                             >> 6U)))) {
                                                        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__scause_d 
                                                            = 
                                                            (0x1fU 
                                                             & vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U]);
                                                    }
                                                    if (
                                                        (0x142U 
                                                         != 
                                                         (0xfffU 
                                                          & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                             >> 6U)))) {
                                                        if (
                                                            (0x143U 
                                                             == 
                                                             (0xfffU 
                                                              & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                                 >> 6U)))) {
                                                            vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__stval_d 
                                                                = 
                                                                (0x1fU 
                                                                 & vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U]);
                                                        }
                                                        if (
                                                            (0x143U 
                                                             != 
                                                             (0xfffU 
                                                              & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                                 >> 6U)))) {
                                                            vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__satp_d 
                                                                = 
                                                                (0x1fU 
                                                                 & vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U]);
                                                        }
                                                    }
                                                }
                                            }
                                            if ((0x140U 
                                                 == 
                                                 (0xfffU 
                                                  & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                     >> 6U)))) {
                                                vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sscratch_d 
                                                    = 
                                                    (0x1fU 
                                                     & vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U]);
                                            }
                                        }
                                        if ((0x105U 
                                             == (0xfffU 
                                                 & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                    >> 6U)))) {
                                            vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__stvec_d 
                                                = (0x1fU 
                                                   & vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U]);
                                        }
                                    }
                                }
                            }
                        }
                        if (((((((((0x300U == (0xfffU 
                                               & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                  >> 6U))) 
                                   | (0x301U == (0xfffU 
                                                 & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                    >> 6U)))) 
                                  | (0x304U == (0xfffU 
                                                & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                   >> 6U)))) 
                                 | (0x305U == (0xfffU 
                                               & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                  >> 6U)))) 
                                | (0x340U == (0xfffU 
                                              & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                 >> 6U)))) 
                               | (0x341U == (0xfffU 
                                             & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                >> 6U)))) 
                              | (0x342U == (0xfffU 
                                            & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                               >> 6U)))) 
                             | (0x343U == (0xfffU & 
                                           (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                            >> 6U))))) {
                            if ((0x300U != (0xfffU 
                                            & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                               >> 6U)))) {
                                if ((0x301U != (0xfffU 
                                                & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                   >> 6U)))) {
                                    if ((0x304U != 
                                         (0xfffU & 
                                          (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                           >> 6U)))) {
                                        if ((0x305U 
                                             == (0xfffU 
                                                 & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                    >> 6U)))) {
                                            vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mtvec_d 
                                                = (0x1fU 
                                                   & vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U]);
                                        }
                                        if ((0x305U 
                                             != (0xfffU 
                                                 & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                    >> 6U)))) {
                                            if ((0x340U 
                                                 == 
                                                 (0xfffU 
                                                  & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                     >> 6U)))) {
                                                vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mscratch_d 
                                                    = 
                                                    (0x1fU 
                                                     & vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U]);
                                            }
                                            if ((0x340U 
                                                 != 
                                                 (0xfffU 
                                                  & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                     >> 6U)))) {
                                                if (
                                                    (0x341U 
                                                     != 
                                                     (0xfffU 
                                                      & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                         >> 6U)))) {
                                                    if (
                                                        (0x342U 
                                                         != 
                                                         (0xfffU 
                                                          & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                             >> 6U)))) {
                                                        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mtval_d 
                                                            = 
                                                            (0x1fU 
                                                             & vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U]);
                                                    }
                                                    if (
                                                        (0x342U 
                                                         == 
                                                         (0xfffU 
                                                          & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                             >> 6U)))) {
                                                        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mcause_d 
                                                            = 
                                                            (0x1fU 
                                                             & vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U]);
                                                    }
                                                }
                                                if (
                                                    (0x341U 
                                                     == 
                                                     (0xfffU 
                                                      & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                         >> 6U)))) {
                                                    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mepc_d 
                                                        = 
                                                        (0x1fU 
                                                         & vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U]);
                                                }
                                            }
                                        }
                                    }
                                }
                                if ((0x301U == (0xfffU 
                                                & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                   >> 6U)))) {
                                    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__misa_d 
                                        = (0x1fU & 
                                           vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U]);
                                }
                            }
                        }
                    }
                }
            }
            if ((2U == (7U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                              >> 0x12U)))) {
                if ((0x300U != (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                          >> 6U)))) {
                    if ((0x304U != (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                              >> 6U)))) {
                        if ((0x100U != (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                  >> 6U)))) {
                            if ((0x104U == (0xfffU 
                                            & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                               >> 6U)))) {
                                vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sie_d 
                                    = (vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sie_q 
                                       | vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U]);
                            }
                        }
                        if ((0x100U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                  >> 6U)))) {
                            vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sstatus_d 
                                = (vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sstatus_q 
                                   | vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U]);
                        }
                    }
                    if ((0x304U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                              >> 6U)))) {
                        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mie_d 
                            = (vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mie_q 
                               | vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U]);
                    }
                }
                if ((0x300U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                          >> 6U)))) {
                    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d 
                        = (vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_q 
                           | vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U]);
                }
            } else if ((3U == (7U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                     >> 0x12U)))) {
                if ((0x300U != (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                          >> 6U)))) {
                    if ((0x304U != (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                              >> 6U)))) {
                        if ((0x100U != (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                  >> 6U)))) {
                            if ((0x104U == (0xfffU 
                                            & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                               >> 6U)))) {
                                vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sie_d 
                                    = (vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sie_q 
                                       & (~ vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U]));
                            }
                        }
                        if ((0x100U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                  >> 6U)))) {
                            vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sstatus_d 
                                = (vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sstatus_q 
                                   & (~ vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U]));
                        }
                    }
                    if ((0x304U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                              >> 6U)))) {
                        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mie_d 
                            = (vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mie_q 
                               & (~ vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U]));
                    }
                }
                if ((0x300U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                          >> 6U)))) {
                    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d 
                        = (vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_q 
                           & (~ vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U]));
                }
            } else if ((5U == (7U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                     >> 0x12U)))) {
                if ((1U & (~ ((((((((0x300U == (0xfffU 
                                                & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                   >> 6U))) 
                                    | (0x301U == (0xfffU 
                                                  & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                     >> 6U)))) 
                                   | (0x304U == (0xfffU 
                                                 & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                    >> 6U)))) 
                                  | (0x305U == (0xfffU 
                                                & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                   >> 6U)))) 
                                 | (0x340U == (0xfffU 
                                               & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                  >> 6U)))) 
                                | (0x341U == (0xfffU 
                                              & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                 >> 6U)))) 
                               | (0x342U == (0xfffU 
                                             & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                >> 6U)))) 
                              | (0x343U == (0xfffU 
                                            & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                               >> 6U))))))) {
                    if (((((((((0x100U == (0xfffU & 
                                           (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                            >> 6U))) 
                               | (0x104U == (0xfffU 
                                             & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                >> 6U)))) 
                              | (0x105U == (0xfffU 
                                            & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                               >> 6U)))) 
                             | (0x140U == (0xfffU & 
                                           (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                            >> 6U)))) 
                            | (0x141U == (0xfffU & 
                                          (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                           >> 6U)))) 
                           | (0x142U == (0xfffU & (
                                                   vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                   >> 6U)))) 
                          | (0x143U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                  >> 6U)))) 
                         | (0x180U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                 >> 6U))))) {
                        if ((0x100U != (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                  >> 6U)))) {
                            if ((0x104U == (0xfffU 
                                            & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                               >> 6U)))) {
                                vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sie_d 
                                    = (0x1fU & vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U]);
                            }
                        }
                        if ((0x100U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                  >> 6U)))) {
                            vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sstatus_d 
                                = (0x1fU & vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U]);
                        }
                    }
                }
                if (((((((((0x300U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                 >> 6U))) 
                           | (0x301U == (0xfffU & (
                                                   vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                   >> 6U)))) 
                          | (0x304U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                  >> 6U)))) 
                         | (0x305U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                 >> 6U)))) 
                        | (0x340U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                >> 6U)))) 
                       | (0x341U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                               >> 6U)))) 
                      | (0x342U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                              >> 6U)))) 
                     | (0x343U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                             >> 6U))))) {
                    if ((0x300U != (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                              >> 6U)))) {
                        if ((0x301U != (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                  >> 6U)))) {
                            if ((0x304U == (0xfffU 
                                            & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                               >> 6U)))) {
                                vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mie_d 
                                    = (0x1fU & vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U]);
                            }
                        }
                    }
                    if ((0x300U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                              >> 6U)))) {
                        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d 
                            = (0x1fU & vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U]);
                    }
                }
            } else if ((6U == (7U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                     >> 0x12U)))) {
                if ((0x300U != (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                          >> 6U)))) {
                    if ((0x304U != (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                              >> 6U)))) {
                        if ((0x100U != (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                  >> 6U)))) {
                            if ((0x104U == (0xfffU 
                                            & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                               >> 6U)))) {
                                vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sie_d 
                                    = (vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sie_q 
                                       | (0x1fU & vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U]));
                            }
                        }
                        if ((0x100U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                  >> 6U)))) {
                            vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sstatus_d 
                                = (vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sstatus_q 
                                   | (0x1fU & vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U]));
                        }
                    }
                    if ((0x304U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                              >> 6U)))) {
                        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mie_d 
                            = (vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mie_q 
                               | (0x1fU & vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U]));
                    }
                }
                if ((0x300U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                          >> 6U)))) {
                    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d 
                        = (vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_q 
                           | (0x1fU & vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U]));
                }
            } else if ((7U == (7U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                     >> 0x12U)))) {
                if ((0x300U != (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                          >> 6U)))) {
                    if ((0x304U != (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                              >> 6U)))) {
                        if ((0x100U != (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                  >> 6U)))) {
                            if ((0x104U == (0xfffU 
                                            & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                               >> 6U)))) {
                                vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sie_d 
                                    = (vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sie_q 
                                       & (~ (0x1fU 
                                             & vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U])));
                            }
                        }
                        if ((0x100U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                                  >> 6U)))) {
                            vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sstatus_d 
                                = (vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sstatus_q 
                                   & (~ (0x1fU & vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U])));
                        }
                    }
                    if ((0x304U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                              >> 6U)))) {
                        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mie_d 
                            = (vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mie_q 
                               & (~ (0x1fU & vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U])));
                    }
                }
                if ((0x300U == (0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                          >> 6U)))) {
                    vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d 
                        = (vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_q 
                           & (~ (0x1fU & vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U])));
                }
            }
        }
    } else {
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d 
            = vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_q;
    }
    if (vlSelf->auriga_harness__DOT__u_core__DOT__exception) {
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mtval_d = 0U;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mepc_d 
            = vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__program_cnt_q;
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mcause_d 
            = vlSelf->auriga_harness__DOT__u_core__DOT__exc_cause;
        if ((3U == (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__priv_level_q))) {
            vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d 
                = ((0xffffe7ffU & vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d) 
                   | ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__priv_level_q) 
                      << 0xbU));
            vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d 
                = ((0xffffff7fU & vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d) 
                   | (0x80U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_q 
                               << 4U)));
            vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d 
                = (0xfffffff7U & vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d);
        } else if ((1U == (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__priv_level_q))) {
            vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d 
                = ((0xffffe7ffU & vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d) 
                   | ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__priv_level_q) 
                      << 0xbU));
            vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d 
                = ((0xffffff7fU & vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d) 
                   | (0x80U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_q 
                               << 4U)));
            vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d 
                = (0xfffffff7U & vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d);
        } else {
            vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d 
                = ((0xffffe7ffU & vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d) 
                   | ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__priv_level_q) 
                      << 0xbU));
            vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d 
                = ((0xffffff7fU & vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d) 
                   | (0x80U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_q 
                               << 4U)));
            vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d 
                = (0xfffffff7U & vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d);
        }
    }
    if (vlSelf->auriga_harness__DOT__u_core__DOT__mret) {
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d 
            = ((0xfffffff7U & vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d) 
               | (8U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_q 
                        >> 4U)));
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d 
            = (0x80U | vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d);
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d 
            = (0xffffe7ffU & vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d);
    }
    if (vlSelf->auriga_harness__DOT__u_core__DOT__sret) {
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__priv_level_d 
            = (3U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_q 
                     >> 0xbU));
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d 
            = ((0xfffffff7U & vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d) 
               | (8U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_q 
                        >> 4U)));
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d 
            = (0x80U | vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d);
        vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d 
            = (0xffffe7ffU & vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d);
    }
}
