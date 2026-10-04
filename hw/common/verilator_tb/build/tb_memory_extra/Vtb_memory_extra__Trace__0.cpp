// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Tracing implementation internals

#include "verilated_vcd_c.h"
#include "Vtb_memory_extra__Syms.h"


void Vtb_memory_extra___024root__trace_chg_0_sub_0(Vtb_memory_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp);

void Vtb_memory_extra___024root__trace_chg_0(void* voidSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root__trace_chg_0\n"); );
    // Body
    Vtb_memory_extra___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_memory_extra___024root*>(voidSelf);
    Vtb_memory_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    if (VL_UNLIKELY(!vlSymsp->__Vm_activity)) return;
    Vtb_memory_extra___024root__trace_chg_0_sub_0((&vlSymsp->TOP), bufp);
}

void Vtb_memory_extra___024root__trace_chg_dtype____0(Vtb_memory_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp, uint32_t offset, const VlUnpacked<CData/*7:0*/, 2>& __VdtypeVar);
void Vtb_memory_extra___024root__trace_chg_dtype____1(Vtb_memory_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp, uint32_t offset, const VlUnpacked<CData/*7:0*/, 2>& __VdtypeVar);
void Vtb_memory_extra___024root__trace_chg_dtype____2(Vtb_memory_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp, uint32_t offset, const VlUnpacked<CData/*7:0*/, 4>& __VdtypeVar);

void Vtb_memory_extra___024root__trace_chg_0_sub_0(Vtb_memory_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root__trace_chg_0_sub_0\n"); );
    Vtb_memory_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode + 0);
    if (VL_UNLIKELY((((vlSelfRef.__Vm_traceActivity[1U] 
                       | vlSelfRef.__Vm_traceActivity[2U]) 
                      | vlSelfRef.__Vm_traceActivity[3U])))) {
        bufp->chgBit(oldp+0,(vlSelfRef.tb_memory_extra__DOT__rst_n));
        bufp->chgBit(oldp+1,(vlSelfRef.tb_memory_extra__DOT__write_enable));
        bufp->chgBit(oldp+2,(vlSelfRef.tb_memory_extra__DOT__read_enable));
        bufp->chgCData(oldp+3,(vlSelfRef.tb_memory_extra__DOT__write_data),8);
        bufp->chgBit(oldp+4,(vlSelfRef.tb_memory_extra__DOT__memory_write_enable));
        bufp->chgBit(oldp+5,(vlSelfRef.tb_memory_extra__DOT__memory_read_enable));
        bufp->chgCData(oldp+6,(vlSelfRef.tb_memory_extra__DOT__memory_address),2);
        bufp->chgCData(oldp+7,(vlSelfRef.tb_memory_extra__DOT__memory_write_data),8);
        bufp->chgBit(oldp+8,(vlSelfRef.tb_memory_extra__DOT__fifo_write_enable));
        bufp->chgCData(oldp+9,(vlSelfRef.tb_memory_extra__DOT__fifo_write_data),8);
    }
    if (VL_UNLIKELY((vlSelfRef.__Vm_traceActivity[4U]))) {
        bufp->chgCData(oldp+10,(vlSelfRef.tb_memory_extra__DOT__u_sram__DOT__ram
                                [(1U & (IData)(vlSelfRef.tb_memory_extra__DOT__u_sram__DOT__raddr_q))]),8);
        bufp->chgCData(oldp+11,(vlSelfRef.tb_memory_extra__DOT__dp_read_data),8);
        Vtb_memory_extra___024root__trace_chg_dtype____0(vlSelf, bufp, 12, vlSelfRef.tb_memory_extra__DOT__u_dp_memory__DOT__dp_ram);
        Vtb_memory_extra___024root__trace_chg_dtype____1(vlSelf, bufp, 14, vlSelfRef.tb_memory_extra__DOT__u_sram__DOT__ram);
        bufp->chgCData(oldp+16,(vlSelfRef.tb_memory_extra__DOT__u_sram__DOT__raddr_q),2);
    }
    if (VL_UNLIKELY((vlSelfRef.__Vm_traceActivity[5U]))) {
        bufp->chgCData(oldp+17,(vlSelfRef.tb_memory_extra__DOT__read_data),8);
        bufp->chgBit(oldp+18,(vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__empty));
        bufp->chgCData(oldp+19,(vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__wr_ptr_gray_sync),3);
        bufp->chgCData(oldp+20,(vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__rd_ptr),3);
        bufp->chgCData(oldp+21,(vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__rd_ptr_gray),3);
        bufp->chgCData(oldp+22,((3U & (IData)(vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__rd_ptr))),2);
    }
    if (VL_UNLIKELY((vlSelfRef.__Vm_traceActivity[6U]))) {
        bufp->chgBit(oldp+23,((1U == (IData)(vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__cstate))));
        bufp->chgBit(oldp+24,((0U == (IData)(vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__cstate))));
        bufp->chgCData(oldp+25,(vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__rptr),4);
        bufp->chgCData(oldp+26,(vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__wptr),4);
        bufp->chgCData(oldp+27,(vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__cstate),2);
    }
    if (VL_UNLIKELY((vlSelfRef.__Vm_traceActivity[7U]))) {
        bufp->chgBit(oldp+28,(vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__full));
        Vtb_memory_extra___024root__trace_chg_dtype____2(vlSelf, bufp, 29, vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__fifo_mem);
        bufp->chgCData(oldp+33,(vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__wr_ptr),3);
        bufp->chgCData(oldp+34,(vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__wr_ptr_gray),3);
        bufp->chgCData(oldp+35,((3U & (IData)(vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__wr_ptr))),2);
    }
    bufp->chgBit(oldp+36,(vlSelfRef.tb_memory_extra__DOT__wclk));
    bufp->chgBit(oldp+37,(vlSelfRef.tb_memory_extra__DOT__rclk));
    bufp->chgBit(oldp+38,(vlSelfRef.tb_memory_extra__DOT__memory_clk));
    bufp->chgCData(oldp+39,(vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__rd_ptr_gray_sync),3);
    bufp->chgIData(oldp+40,(vlSelfRef.tb_memory_extra__DOT__u_async_fifo__DOT__gray_to_bin__Vstatic__i),32);
    bufp->chgCData(oldp+41,(((0U == (IData)(vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__cstate))
                              ? ((IData)(vlSelfRef.tb_memory_extra__DOT__fifo_write_enable)
                                  ? 2U : (IData)(vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__cstate))
                              : ((2U == (IData)(vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__cstate))
                                  ? ((3U == (IData)(vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__wptr))
                                      ? 1U : ((IData)(vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__cstate) 
                                              & (- (IData)(
                                                           (3U 
                                                            != (IData)(vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__rptr))))))
                                  : (IData)(vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__cstate)))),2);
    bufp->chgBit(oldp+42,(vlSelfRef.tb_memory_extra__DOT__u_fifo_scd__DOT__wptr_en));
}

void Vtb_memory_extra___024root__trace_chg_dtype____0(Vtb_memory_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp, uint32_t offset, const VlUnpacked<CData/*7:0*/, 2>& __VdtypeVar) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root__trace_chg_dtype____0\n"); );
    Vtb_memory_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode +  offset);
    bufp->chgCData(oldp+0,(__VdtypeVar[1]),8);
    bufp->chgCData(oldp+1,(__VdtypeVar[0]),8);
}

void Vtb_memory_extra___024root__trace_chg_dtype____1(Vtb_memory_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp, uint32_t offset, const VlUnpacked<CData/*7:0*/, 2>& __VdtypeVar) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root__trace_chg_dtype____1\n"); );
    Vtb_memory_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode +  offset);
    bufp->chgCData(oldp+0,(__VdtypeVar[1]),8);
    bufp->chgCData(oldp+1,(__VdtypeVar[0]),8);
}

void Vtb_memory_extra___024root__trace_chg_dtype____2(Vtb_memory_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp, uint32_t offset, const VlUnpacked<CData/*7:0*/, 4>& __VdtypeVar) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root__trace_chg_dtype____2\n"); );
    Vtb_memory_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode +  offset);
    bufp->chgCData(oldp+0,(__VdtypeVar[3]),8);
    bufp->chgCData(oldp+1,(__VdtypeVar[2]),8);
    bufp->chgCData(oldp+2,(__VdtypeVar[1]),8);
    bufp->chgCData(oldp+3,(__VdtypeVar[0]),8);
}

void Vtb_memory_extra___024root__trace_cleanup(void* voidSelf, VerilatedVcd* /*unused*/) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_memory_extra___024root__trace_cleanup\n"); );
    // Body
    Vtb_memory_extra___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_memory_extra___024root*>(voidSelf);
    Vtb_memory_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    vlSymsp->__Vm_activity = false;
    vlSymsp->TOP.__Vm_traceActivity[0U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[1U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[2U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[3U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[4U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[5U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[6U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[7U] = 0U;
}
