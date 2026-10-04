// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtb_buffer_extra.h for the primary calling header

#ifndef VERILATED_VTB_BUFFER_EXTRA___024ROOT_H_
#define VERILATED_VTB_BUFFER_EXTRA___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vtb_buffer_extra__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtb_buffer_extra___024root final {
  public:

    // DESIGN-SPECIFIC STATE
    CData/*0:0*/ tb_buffer_extra__DOT__clk;
    CData/*0:0*/ tb_buffer_extra__DOT__arst_n;
    CData/*1:0*/ tb_buffer_extra__DOT__mux_select;
    IData/*31:0*/ tb_buffer_extra__DOT__mux_inputs;
    CData/*7:0*/ tb_buffer_extra__DOT__demux_input;
    CData/*1:0*/ tb_buffer_extra__DOT__demux_select;
    CData/*3:0*/ tb_buffer_extra__DOT__input_valid;
    IData/*31:0*/ tb_buffer_extra__DOT__input_data;
    CData/*0:0*/ tb_buffer_extra__DOT__output_valid;
    CData/*0:0*/ tb_buffer_extra__DOT__output_ready;
    CData/*0:0*/ tb_buffer_extra__DOT__write_enable;
    CData/*3:0*/ tb_buffer_extra__DOT__write_address;
    CData/*7:0*/ tb_buffer_extra__DOT__write_data;
    CData/*3:0*/ tb_buffer_extra__DOT__read_address;
    CData/*3:0*/ tb_buffer_extra__DOT__u_mux_controller__DOT__ready_o;
    CData/*7:0*/ tb_buffer_extra__DOT__u_mux_controller__DOT__data_o;
    CData/*1:0*/ tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__rr_ptr_d;
    CData/*1:0*/ tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__rr_ptr_q;
    CData/*3:0*/ tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__arbiter_grant;
    CData/*3:0*/ tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_req;
    CData/*3:0*/ tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__gen_round_robin__DOT__rotated_grant;
    IData/*31:0*/ tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__demux_out;
    CData/*3:0*/ tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__demux_valid;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_buffer_extra__DOT__arst_n__0;
    CData/*0:0*/ __Vtrigprevexpr___TOP__tb_buffer_extra__DOT__clk__0;
    IData/*31:0*/ __Vi;
    VlUnpacked<CData/*2:0*/, 4> tb_buffer_extra__DOT__u_mux_controller__DOT__u_arbiter__DOT__priority_p_i;
    VlUnpacked<IData/*31:0*/, 2> tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_data_q;
    VlUnpacked<CData/*3:0*/, 2> tb_buffer_extra__DOT__u_demux_pipe__DOT__gen_pipe__DOT__pipe_valid_q;
    VlUnpacked<CData/*7:0*/, 2> tb_buffer_extra__DOT__u_mux_pipe__DOT__gen_pipe__DOT__pipe_q;
    VlUnpacked<CData/*7:0*/, 16> tb_buffer_extra__DOT__u_instruction_buffer__DOT__ram_q;
    VlUnpacked<QData/*63:0*/, 1> __VstlTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VicoTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VactTriggered;
    VlUnpacked<QData/*63:0*/, 1> __VactTriggeredAcc;
    VlUnpacked<QData/*63:0*/, 1> __VnbaTriggered;
    VlUnpacked<CData/*0:0*/, 7> __Vm_traceActivity;
    VlDelayScheduler __VdlySched;
    VlTriggerScheduler __VtrigSched_hd2e5038f__0;

    // INTERNAL VARIABLES
    Vtb_buffer_extra__Syms* vlSymsp;
    const char* vlNamep;

    // CONSTRUCTORS
    Vtb_buffer_extra___024root(Vtb_buffer_extra__Syms* symsp, const char* namep);
    ~Vtb_buffer_extra___024root();
    VL_UNCOPYABLE(Vtb_buffer_extra___024root);

    // INTERNAL METHODS
};


#endif  // guard
