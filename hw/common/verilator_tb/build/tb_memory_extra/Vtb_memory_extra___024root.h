// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_memory_extra.h for the primary calling header

#ifndef VERILATED_VTB_MEMORY_EXTRA___024ROOT_H_
#define VERILATED_VTB_MEMORY_EXTRA___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vtb_memory_extra__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_memory_extra___024root final {
  public:

    // DESIGN-SPECIFIC STATE
    CData/*0:0*/ tb_memory_extra__DOT__wclk;
    CData/*0:0*/ tb_memory_extra__DOT__rclk;
    CData/*0:0*/ tb_memory_extra__DOT__rst_n;
    CData/*0:0*/ tb_memory_extra__DOT__write_enable;
    CData/*0:0*/ tb_memory_extra__DOT__read_enable;
    CData/*7:0*/ tb_memory_extra__DOT__write_data;
    CData/*7:0*/ tb_memory_extra__DOT__read_data;
    CData/*0:0*/ tb_memory_extra__DOT__memory_clk;
    CData/*0:0*/ tb_memory_extra__DOT__memory_write_enable;
    CData/*0:0*/ tb_memory_extra__DOT__memory_read_enable;
    CData/*1:0*/ tb_memory_extra__DOT__memory_address;
    CData/*7:0*/ tb_memory_extra__DOT__memory_write_data;
    CData/*7:0*/ tb_memory_extra__DOT__dp_read_data;
    CData/*0:0*/ tb_memory_extra__DOT__fifo_write_enable;
    CData/*7:0*/ tb_memory_extra__DOT__fifo_write_data;
    CData/*0:0*/ tb_memory_extra__DOT__u_fifo_scd__DOT__fifo_almost_full_o;
    CData/*0:0*/ tb_memory_extra__DOT__u_fifo_scd__DOT__overflow_o;
    CData/*7:0*/ tb_memory_extra__DOT__u_fifo_scd__DOT__rdata_o;
    CData/*0:0*/ tb_memory_extra__DOT__u_fifo_scd__DOT__fifo_almost_empty_o;
    CData/*0:0*/ tb_memory_extra__DOT__u_fifo_scd__DOT__underflow_o;
    CData/*3:0*/ tb_memory_extra__DOT__u_fifo_scd__DOT__rptr;
    CData/*3:0*/ tb_memory_extra__DOT__u_fifo_scd__DOT__wptr;
    CData/*1:0*/ tb_memory_extra__DOT__u_fifo_scd__DOT__cstate;
    CData/*1:0*/ tb_memory_extra__DOT__u_fifo_scd__DOT__nstate;
    CData/*0:0*/ tb_memory_extra__DOT__u_fifo_scd__DOT__wptr_en;
    CData/*1:0*/ tb_memory_extra__DOT__u_sram__DOT__raddr_q;
    CData/*0:0*/ tb_memory_extra__DOT__u_async_fifo__DOT__full;
    CData/*0:0*/ tb_memory_extra__DOT__u_async_fifo__DOT__empty;
    CData/*2:0*/ tb_memory_extra__DOT__u_async_fifo__DOT__wr_ptr;
    CData/*2:0*/ tb_memory_extra__DOT__u_async_fifo__DOT__wr_ptr_gray;
    CData/*2:0*/ tb_memory_extra__DOT__u_async_fifo__DOT__wr_ptr_gray_sync;
    CData/*2:0*/ tb_memory_extra__DOT__u_async_fifo__DOT__rd_ptr;
    CData/*2:0*/ tb_memory_extra__DOT__u_async_fifo__DOT__rd_ptr_gray;
    CData/*2:0*/ tb_memory_extra__DOT__u_async_fifo__DOT__rd_ptr_gray_sync;
    CData/*2:0*/ __Vdly__tb_memory_extra__DOT__u_async_fifo__DOT__wr_ptr;
    CData/*7:0*/ __VdlyVal__tb_memory_extra__DOT__u_async_fifo__DOT__fifo_mem__v0;
    CData/*1:0*/ __VdlyDim0__tb_memory_extra__DOT__u_async_fifo__DOT__fifo_mem__v0;
    CData/*0:0*/ __VdlySet__tb_memory_extra__DOT__u_async_fifo__DOT__fifo_mem__v0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_memory_extra__DOT__memory_clk__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_memory_extra__DOT__rst_n__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_memory_extra__DOT__wclk__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_memory_extra__DOT__rclk__0;
    IData/*31:0*/ tb_memory_extra__DOT__u_async_fifo__DOT__gray_to_bin__Vstatic__i;
    IData/*31:0*/ __Vi;
    VlUnpacked<CData/*7:0*/, 2> tb_memory_extra__DOT__u_dp_memory__DOT__dp_ram;
    VlUnpacked<CData/*7:0*/, 2> tb_memory_extra__DOT__u_sram__DOT__ram;
    VlUnpacked<CData/*7:0*/, 4> tb_memory_extra__DOT__u_async_fifo__DOT__fifo_mem;
    VlUnpacked<QData/*63:0*/, 1> __VstlTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VicoTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VactTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VactTriggeredAcc;
    VlUnpacked<QData/*63:0*/, 1> __VnbaTriggered;
    VlUnpacked<CData/*0:0*/, 8> __Vm_traceActivity;
    VlDelayScheduler __VdlySched;
    VlTriggerScheduler __VtrigSched_h3c0dae15__0;
    VlTriggerScheduler __VtrigSched_haf17a760__0;
    VlTriggerScheduler __VtrigSched_h26a6a82d__0;

    // INTERNAL VARIABLES
    Vtb_memory_extra__Syms* vlSymsp;
    const char* vlNamep;

    // CONSTRUCTORS
    Vtb_memory_extra___024root(Vtb_memory_extra__Syms* symsp, const char* namep);
    ~Vtb_memory_extra___024root();
    VL_UNCOPYABLE(Vtb_memory_extra___024root);

    // INTERNAL METHODS
};


#endif  // guard
