// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Tracing implementation internals

#include "verilated_vcd_c.h"
#include "Vtb_apb_extra__Syms.h"


VL_ATTR_COLD void Vtb_apb_extra___024root__trace_init_dtype____0(Vtb_apb_extra___024root* vlSelf, VerilatedVcd* tracep, const char* name, uint32_t fidx, uint32_t c, VerilatedTraceSigDirection direction);
VL_ATTR_COLD void Vtb_apb_extra___024root__trace_init_dtype____1(Vtb_apb_extra___024root* vlSelf, VerilatedVcd* tracep, const char* name, uint32_t fidx, uint32_t c, VerilatedTraceSigDirection direction);
VL_ATTR_COLD void Vtb_apb_extra___024root__trace_init_dtype____2(Vtb_apb_extra___024root* vlSelf, VerilatedVcd* tracep, const char* name, uint32_t fidx, uint32_t c, VerilatedTraceSigDirection direction);

VL_ATTR_COLD void Vtb_apb_extra___024root__trace_init_sub__TOP__0(Vtb_apb_extra___024root* vlSelf, VerilatedVcd* tracep) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root__trace_init_sub__TOP__0\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    const int c = vlSymsp->__Vm_baseCode;
    VL_TRACE_PUSH_PREFIX(tracep, "tb_apb_extra", VerilatedTracePrefixType::SCOPE_MODULE, 0, 0);
    VL_TRACE_DECL_BUS(tracep,c+23,0,"NUM_MASTERS",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BUS(tracep,c+24,0,"NUM_SLAVES",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BIT(tracep,c+7,0,"clk",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BIT(tracep,c+8,0,"reset_n",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BUS(tracep,c+9,0,"master_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 23,0);
    VL_TRACE_DECL_QUAD(tracep,c+10,0,"master_wdata",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 63,0);
    VL_TRACE_DECL_BUS(tracep,c+12,0,"master_write",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 1,0);
    VL_TRACE_DECL_BUS(tracep,c+13,0,"master_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 1,0);
    VL_TRACE_DECL_BUS(tracep,c+0,0,"master_ready",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 1,0);
    VL_TRACE_DECL_QUAD(tracep,c+25,0,"master_rdata",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 63,0);
    VL_TRACE_DECL_QUAD(tracep,c+14,0,"slave_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 47,0);
    VL_TRACE_DECL_WIDE(tracep,c+16,0,"slave_wdata",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 127,0);
    VL_TRACE_DECL_BUS(tracep,c+20,0,"slave_write",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 3,0);
    VL_TRACE_DECL_BUS(tracep,c+1,0,"slave_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 3,0);
    VL_TRACE_DECL_BUS(tracep,c+27,0,"slave_select",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 3,0);
    VL_TRACE_DECL_BUS(tracep,c+27,0,"slave_ready",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 3,0);
    VL_TRACE_DECL_WIDE(tracep,c+28,0,"slave_rdata",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 127,0);
    VL_TRACE_PUSH_PREFIX(tracep, "u_apb", VerilatedTracePrefixType::SCOPE_MODULE, 0, 0);
    VL_TRACE_DECL_BUS(tracep,c+32,0,"NUM_MASTERS",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BUS(tracep,c+33,0,"NUM_SLAVES",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BUS(tracep,c+34,0,"ADDR_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BUS(tracep,c+35,0,"DATA_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BIT(tracep,c+7,0,"pclk_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BIT(tracep,c+8,0,"presetn_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BUS(tracep,c+9,0,"paddr_m",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 23,0);
    VL_TRACE_DECL_QUAD(tracep,c+10,0,"pwdata_m",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 63,0);
    VL_TRACE_DECL_BUS(tracep,c+12,0,"pwrite_m",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 1,0);
    VL_TRACE_DECL_BUS(tracep,c+13,0,"pvalid_m",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 1,0);
    VL_TRACE_DECL_BUS(tracep,c+0,0,"pready_m",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 1,0);
    VL_TRACE_DECL_QUAD(tracep,c+25,0,"prdata_m",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 63,0);
    VL_TRACE_DECL_QUAD(tracep,c+14,0,"paddr_s",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 47,0);
    VL_TRACE_DECL_WIDE(tracep,c+16,0,"pwdata_s",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 127,0);
    VL_TRACE_DECL_BUS(tracep,c+20,0,"pwrite_s",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 3,0);
    VL_TRACE_DECL_BUS(tracep,c+1,0,"pvalid_s",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 3,0);
    VL_TRACE_DECL_BUS(tracep,c+27,0,"psel_s",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 3,0);
    VL_TRACE_DECL_BUS(tracep,c+27,0,"pready_s",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 3,0);
    VL_TRACE_DECL_WIDE(tracep,c+28,0,"prdata_s",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 127,0);
    VL_TRACE_PUSH_PREFIX(tracep, "u_interconnect", VerilatedTracePrefixType::SCOPE_MODULE, 0, 0);
    VL_TRACE_DECL_BUS(tracep,c+32,0,"NUM_MASTERS",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BUS(tracep,c+33,0,"NUM_SLAVES",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BUS(tracep,c+34,0,"ADDR_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BUS(tracep,c+35,0,"DATA_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BIT(tracep,c+36,0,"ENABLE_ERR_RESP",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::BIT);
    VL_TRACE_DECL_BIT(tracep,c+7,0,"clk_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BIT(tracep,c+8,0,"arst_ni",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BUS(tracep,c+9,0,"master_addr_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 23,0);
    VL_TRACE_DECL_QUAD(tracep,c+10,0,"master_wdata_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 63,0);
    VL_TRACE_DECL_BUS(tracep,c+12,0,"master_we_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 1,0);
    VL_TRACE_DECL_BUS(tracep,c+13,0,"master_valid_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 1,0);
    VL_TRACE_DECL_BUS(tracep,c+0,0,"master_ready_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 1,0);
    VL_TRACE_DECL_QUAD(tracep,c+25,0,"master_rdata_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 63,0);
    VL_TRACE_DECL_BUS(tracep,c+0,0,"master_rvalid_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 1,0);
    VL_TRACE_DECL_QUAD(tracep,c+14,0,"slave_addr_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 47,0);
    VL_TRACE_DECL_WIDE(tracep,c+16,0,"slave_wdata_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 127,0);
    VL_TRACE_DECL_BUS(tracep,c+20,0,"slave_we_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 3,0);
    VL_TRACE_DECL_BUS(tracep,c+1,0,"slave_valid_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 3,0);
    VL_TRACE_DECL_BUS(tracep,c+27,0,"slave_cs_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 3,0);
    VL_TRACE_DECL_BUS(tracep,c+27,0,"slave_ready_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 3,0);
    VL_TRACE_DECL_WIDE(tracep,c+28,0,"slave_rdata_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 127,0);
    VL_TRACE_DECL_BUS(tracep,c+27,0,"slave_rvalid_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 3,0);
    VL_TRACE_DECL_BUS(tracep,c+0,0,"master_grant",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 1,0);
    VL_TRACE_DECL_BIT(tracep,c+2,0,"master_grant_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BUS(tracep,c+3,0,"granted_master",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 0,0);
    VL_TRACE_DECL_BUS(tracep,c+27,0,"slave_cs_match",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 3,0);
    VL_TRACE_DECL_BIT(tracep,c+37,0,"slave_cs_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BUS(tracep,c+38,0,"selected_slave",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 1,0);
    VL_TRACE_DECL_BUS(tracep,c+21,0,"slave_addr_offset",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 11,0);
    VL_TRACE_DECL_BUS(tracep,c+39,0,"slave_rdata_selected",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 31,0);
    VL_TRACE_DECL_BIT(tracep,c+37,0,"slave_rvalid_selected",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC);
    VL_TRACE_PUSH_PREFIX(tracep, "u_addr_decoder", VerilatedTracePrefixType::SCOPE_MODULE, 0, 0);
    VL_TRACE_DECL_BUS(tracep,c+33,0,"NUM_SLAVES",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BUS(tracep,c+34,0,"ADDR_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BUS(tracep,c+34,0,"RANGE_BITS",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BIT(tracep,c+36,0,"ENABLE_RAS",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::BIT);
    VL_TRACE_DECL_BUS(tracep,c+21,0,"addr_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 11,0);
    VL_TRACE_DECL_BUS(tracep,c+27,0,"cs_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 3,0);
    VL_TRACE_DECL_BIT(tracep,c+37,0,"cs_valid_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BIT(tracep,c+37,0,"cs_error_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BUS(tracep,c+38,0,"selected_slave_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 1,0);
    VL_TRACE_DECL_BUS(tracep,c+21,0,"addr_offset_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 11,0);

    Vtb_apb_extra___024root__trace_init_dtype____0(vlSelf, tracep, "BASE_ADDR", 0, c+40, VerilatedTraceSigDirection::NONE);

    Vtb_apb_extra___024root__trace_init_dtype____1(vlSelf, tracep, "ADDR_MASK", 0, c+44, VerilatedTraceSigDirection::NONE);
    VL_TRACE_DECL_BUS(tracep,c+27,0,"cs_match",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 3,0);
    VL_TRACE_DECL_BIT(tracep,c+37,0,"match_count_nonzero",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BUS(tracep,c+48,0,"match_count",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 2,0);
    VL_TRACE_DECL_BUS(tracep,c+27,0,"cs_selected",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 3,0);
    VL_TRACE_DECL_BUS(tracep,c+38,0,"slave_index",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 1,0);
    VL_TRACE_POP_PREFIX(tracep);
    VL_TRACE_PUSH_PREFIX(tracep, "u_master_arbiter", VerilatedTracePrefixType::SCOPE_MODULE, 0, 0);
    VL_TRACE_DECL_BUS(tracep,c+32,0,"NUM_PORTS",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BUS(tracep,c+49,0,"PORT_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BIT(tracep,c+7,0,"clk_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BIT(tracep,c+8,0,"arst_ni",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BUS(tracep,c+13,0,"req_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 1,0);
    VL_TRACE_DECL_BUS(tracep,c+0,0,"grant_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, 1,0);
    VL_TRACE_DECL_BIT(tracep,c+2,0,"grant_valid_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC);

    Vtb_apb_extra___024root__trace_init_dtype____2(vlSelf, tracep, "priority_p_i", 0, c+50, VerilatedTraceSigDirection::INPUT);
    VL_TRACE_DECL_BUS(tracep,c+4,0,"rr_ptr_d",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 0,0);
    VL_TRACE_DECL_BUS(tracep,c+22,0,"rr_ptr_q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 0,0);
    VL_TRACE_DECL_BUS(tracep,c+0,0,"arbiter_grant",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 1,0);
    VL_TRACE_PUSH_PREFIX(tracep, "gen_round_robin", VerilatedTracePrefixType::SCOPE_MODULE, 0, 0);
    VL_TRACE_DECL_BUS(tracep,c+5,0,"rotated_req",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 1,0);
    VL_TRACE_DECL_BUS(tracep,c+6,0,"rotated_grant",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 1,0);
    VL_TRACE_POP_PREFIX(tracep);
    VL_TRACE_POP_PREFIX(tracep);
    VL_TRACE_POP_PREFIX(tracep);
    VL_TRACE_POP_PREFIX(tracep);
    VL_TRACE_POP_PREFIX(tracep);
}

VL_ATTR_COLD void Vtb_apb_extra___024root__trace_init_dtype_sub____0(Vtb_apb_extra___024root* vlSelf, VerilatedVcd* tracep, const char* name, uint32_t fidx, uint32_t c, VerilatedTraceSigDirection direction);

VL_ATTR_COLD void Vtb_apb_extra___024root__trace_init_dtype____0(Vtb_apb_extra___024root* vlSelf, VerilatedVcd* tracep, const char* name, uint32_t fidx, uint32_t c, VerilatedTraceSigDirection direction) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root__trace_init_dtype____0\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_apb_extra___024root__trace_init_dtype_sub____0(vlSelf, tracep, name, fidx, c, direction);
}

VL_ATTR_COLD void Vtb_apb_extra___024root__trace_init_dtype_sub____0(Vtb_apb_extra___024root* vlSelf, VerilatedVcd* tracep, const char* name, uint32_t fidx, uint32_t c, VerilatedTraceSigDirection direction) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root__trace_init_dtype_sub____0\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    VL_TRACE_PUSH_PREFIX(tracep, name, VerilatedTracePrefixType::ARRAY_UNPACKED, 3, 0);
    for (int i = 0; i < 4; ++i) {
        VL_TRACE_DECL_BUS_ARRAY(tracep,c+0+i*1,fidx,"",-1, direction, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, (3 - i), 11,0);
    }
    VL_TRACE_POP_PREFIX(tracep);
}

VL_ATTR_COLD void Vtb_apb_extra___024root__trace_init_dtype_sub____1(Vtb_apb_extra___024root* vlSelf, VerilatedVcd* tracep, const char* name, uint32_t fidx, uint32_t c, VerilatedTraceSigDirection direction);

VL_ATTR_COLD void Vtb_apb_extra___024root__trace_init_dtype____1(Vtb_apb_extra___024root* vlSelf, VerilatedVcd* tracep, const char* name, uint32_t fidx, uint32_t c, VerilatedTraceSigDirection direction) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root__trace_init_dtype____1\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_apb_extra___024root__trace_init_dtype_sub____1(vlSelf, tracep, name, fidx, c, direction);
}

VL_ATTR_COLD void Vtb_apb_extra___024root__trace_init_dtype_sub____1(Vtb_apb_extra___024root* vlSelf, VerilatedVcd* tracep, const char* name, uint32_t fidx, uint32_t c, VerilatedTraceSigDirection direction) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root__trace_init_dtype_sub____1\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    VL_TRACE_PUSH_PREFIX(tracep, name, VerilatedTracePrefixType::ARRAY_UNPACKED, 3, 0);
    for (int i = 0; i < 4; ++i) {
        VL_TRACE_DECL_BUS_ARRAY(tracep,c+0+i*1,fidx,"",-1, direction, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::LOGIC, (3 - i), 11,0);
    }
    VL_TRACE_POP_PREFIX(tracep);
}

VL_ATTR_COLD void Vtb_apb_extra___024root__trace_init_dtype_sub____2(Vtb_apb_extra___024root* vlSelf, VerilatedVcd* tracep, const char* name, uint32_t fidx, uint32_t c, VerilatedTraceSigDirection direction);

VL_ATTR_COLD void Vtb_apb_extra___024root__trace_init_dtype____2(Vtb_apb_extra___024root* vlSelf, VerilatedVcd* tracep, const char* name, uint32_t fidx, uint32_t c, VerilatedTraceSigDirection direction) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root__trace_init_dtype____2\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_apb_extra___024root__trace_init_dtype_sub____2(vlSelf, tracep, name, fidx, c, direction);
}

VL_ATTR_COLD void Vtb_apb_extra___024root__trace_init_dtype_sub____2(Vtb_apb_extra___024root* vlSelf, VerilatedVcd* tracep, const char* name, uint32_t fidx, uint32_t c, VerilatedTraceSigDirection direction) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root__trace_init_dtype_sub____2\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    VL_TRACE_PUSH_PREFIX(tracep, name, VerilatedTracePrefixType::ARRAY_UNPACKED, 1, 0);
    for (int i = 0; i < 2; ++i) {
        VL_TRACE_DECL_BUS_ARRAY(tracep,c+0+i*1,fidx,"",-1, direction, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, (1 - i), 1,0);
    }
    VL_TRACE_POP_PREFIX(tracep);
}

VL_ATTR_COLD void Vtb_apb_extra___024root__trace_init_top(Vtb_apb_extra___024root* vlSelf, VerilatedVcd* tracep) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root__trace_init_top\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_apb_extra___024root__trace_init_sub__TOP__0(vlSelf, tracep);
}

VL_ATTR_COLD void Vtb_apb_extra___024root__trace_const_0(void* voidSelf, VerilatedVcd::Buffer* bufp);
VL_ATTR_COLD void Vtb_apb_extra___024root__trace_full_0(void* voidSelf, VerilatedVcd::Buffer* bufp);
void Vtb_apb_extra___024root__trace_chg_0(void* voidSelf, VerilatedVcd::Buffer* bufp);
void Vtb_apb_extra___024root__trace_cleanup(void* voidSelf, VerilatedVcd* /*unused*/);

VL_ATTR_COLD void Vtb_apb_extra___024root__trace_register(Vtb_apb_extra___024root* vlSelf, VerilatedVcd* tracep) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root__trace_register\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    tracep->addConstCb(&Vtb_apb_extra___024root__trace_const_0, 0, vlSelf);
    tracep->addFullCb(&Vtb_apb_extra___024root__trace_full_0, 0, vlSelf);
    tracep->addChgCb(&Vtb_apb_extra___024root__trace_chg_0, 0, vlSelf);
    tracep->addCleanupCb(&Vtb_apb_extra___024root__trace_cleanup, vlSelf);
}

VL_ATTR_COLD void Vtb_apb_extra___024root__trace_const_0_sub_0(Vtb_apb_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp);

VL_ATTR_COLD void Vtb_apb_extra___024root__trace_const_0(void* voidSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root__trace_const_0\n"); );
    // Body
    Vtb_apb_extra___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_apb_extra___024root*>(voidSelf);
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    Vtb_apb_extra___024root__trace_const_0_sub_0((&vlSymsp->TOP), bufp);
}

VL_ATTR_COLD void Vtb_apb_extra___024root__trace_const_dtype____0(Vtb_apb_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp, uint32_t offset, const VlUnpacked<SData/*11:0*/, 4>& __VdtypeVar);
VL_ATTR_COLD void Vtb_apb_extra___024root__trace_const_dtype____1(Vtb_apb_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp, uint32_t offset, const VlUnpacked<SData/*11:0*/, 4>& __VdtypeVar);
VL_ATTR_COLD void Vtb_apb_extra___024root__trace_const_dtype____2(Vtb_apb_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp, uint32_t offset, const VlUnpacked<CData/*1:0*/, 2>& __VdtypeVar);

VL_ATTR_COLD void Vtb_apb_extra___024root__trace_const_0_sub_0(Vtb_apb_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root__trace_const_0_sub_0\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlWide<4>/*127:0*/ __Vtemp_1;
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode);
    bufp->fullIData(oldp+23,(2U),32);
    bufp->fullIData(oldp+24,(4U),32);
    bufp->fullQData(oldp+25,(0ULL),64);
    bufp->fullCData(oldp+27,(0x0fU),4);
    __Vtemp_1[0U] = 0U;
    __Vtemp_1[1U] = 0U;
    __Vtemp_1[2U] = 0U;
    __Vtemp_1[3U] = 0U;
    bufp->fullWData(oldp+28,(__Vtemp_1),128);
    bufp->fullIData(oldp+32,(2U),32);
    bufp->fullIData(oldp+33,(4U),32);
    bufp->fullIData(oldp+34,(0x0000000cU),32);
    bufp->fullIData(oldp+35,(0x00000020U),32);
    bufp->fullBit(oldp+36,(1U));
    bufp->fullBit(oldp+37,(1U));
    bufp->fullCData(oldp+38,(0U),2);
    bufp->fullIData(oldp+39,(0U),32);
    Vtb_apb_extra___024root__trace_const_dtype____0(vlSelf, bufp, 40, vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_addr_decoder__DOT__BASE_ADDR);
    Vtb_apb_extra___024root__trace_const_dtype____1(vlSelf, bufp, 44, vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_addr_decoder__DOT__ADDR_MASK);
    bufp->fullCData(oldp+48,(4U),3);
    bufp->fullIData(oldp+49,(8U),32);
    Vtb_apb_extra___024root__trace_const_dtype____2(vlSelf, bufp, 50, vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__priority_p_i);
}

VL_ATTR_COLD void Vtb_apb_extra___024root__trace_const_dtype____0(Vtb_apb_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp, uint32_t offset, const VlUnpacked<SData/*11:0*/, 4>& __VdtypeVar) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root__trace_const_dtype____0\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode + offset);
    bufp->fullSData(oldp+0,(__VdtypeVar[3]),12);
    bufp->fullSData(oldp+1,(__VdtypeVar[2]),12);
    bufp->fullSData(oldp+2,(__VdtypeVar[1]),12);
    bufp->fullSData(oldp+3,(__VdtypeVar[0]),12);
}

VL_ATTR_COLD void Vtb_apb_extra___024root__trace_const_dtype____1(Vtb_apb_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp, uint32_t offset, const VlUnpacked<SData/*11:0*/, 4>& __VdtypeVar) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root__trace_const_dtype____1\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode + offset);
    bufp->fullSData(oldp+0,(__VdtypeVar[3]),12);
    bufp->fullSData(oldp+1,(__VdtypeVar[2]),12);
    bufp->fullSData(oldp+2,(__VdtypeVar[1]),12);
    bufp->fullSData(oldp+3,(__VdtypeVar[0]),12);
}

VL_ATTR_COLD void Vtb_apb_extra___024root__trace_const_dtype____2(Vtb_apb_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp, uint32_t offset, const VlUnpacked<CData/*1:0*/, 2>& __VdtypeVar) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root__trace_const_dtype____2\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode + offset);
    bufp->fullCData(oldp+0,(__VdtypeVar[1]),2);
    bufp->fullCData(oldp+1,(__VdtypeVar[0]),2);
}

VL_ATTR_COLD void Vtb_apb_extra___024root__trace_full_0_sub_0(Vtb_apb_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp);

VL_ATTR_COLD void Vtb_apb_extra___024root__trace_full_0(void* voidSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root__trace_full_0\n"); );
    // Body
    Vtb_apb_extra___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_apb_extra___024root*>(voidSelf);
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    Vtb_apb_extra___024root__trace_full_0_sub_0((&vlSymsp->TOP), bufp);
}

VL_ATTR_COLD void Vtb_apb_extra___024root__trace_full_0_sub_0(Vtb_apb_extra___024root* vlSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_apb_extra___024root__trace_full_0_sub_0\n"); );
    Vtb_apb_extra__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlWide<4>/*127:0*/ __Vtemp_1;
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode);
    bufp->fullCData(oldp+0,(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__arbiter_grant),2);
    bufp->fullCData(oldp+1,(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__master_grant_valid),4);
    bufp->fullBit(oldp+2,(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__master_grant_valid));
    bufp->fullBit(oldp+3,(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master));
    bufp->fullBit(oldp+4,(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__rr_ptr_d));
    bufp->fullCData(oldp+5,(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__gen_round_robin__DOT__rotated_req),2);
    bufp->fullCData(oldp+6,(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__gen_round_robin__DOT__rotated_grant),2);
    bufp->fullBit(oldp+7,(vlSelfRef.tb_apb_extra__DOT__clk));
    bufp->fullBit(oldp+8,(vlSelfRef.tb_apb_extra__DOT__reset_n));
    bufp->fullIData(oldp+9,(vlSelfRef.tb_apb_extra__DOT__master_addr),24);
    bufp->fullQData(oldp+10,(vlSelfRef.tb_apb_extra__DOT__master_wdata),64);
    bufp->fullCData(oldp+12,(vlSelfRef.tb_apb_extra__DOT__master_write),2);
    bufp->fullCData(oldp+13,(vlSelfRef.tb_apb_extra__DOT__master_valid),2);
    bufp->fullQData(oldp+14,((0x0000ffffffffffffULL 
                              & (((QData)((IData)((
                                                   (0x17U 
                                                    >= 
                                                    (0x0000001fU 
                                                     & ((IData)(0x0000000cU) 
                                                        * (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master))))
                                                    ? 
                                                   (0x00000fffU 
                                                    & (vlSelfRef.tb_apb_extra__DOT__master_addr 
                                                       >> 
                                                       (0x0000001fU 
                                                        & ((IData)(0x0000000cU) 
                                                           * (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master)))))
                                                    : 0U))) 
                                  << 0x00000024U) | 
                                 (((QData)((IData)(
                                                   ((0x17U 
                                                     >= 
                                                     (0x0000001fU 
                                                      & ((IData)(0x0000000cU) 
                                                         * (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master))))
                                                     ? 
                                                    (0x00000fffU 
                                                     & (vlSelfRef.tb_apb_extra__DOT__master_addr 
                                                        >> 
                                                        (0x0000001fU 
                                                         & ((IData)(0x0000000cU) 
                                                            * (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master)))))
                                                     : 0U))) 
                                   << 0x00000018U) 
                                  | (((QData)((IData)(
                                                      ((0x17U 
                                                        >= 
                                                        (0x0000001fU 
                                                         & ((IData)(0x0000000cU) 
                                                            * (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master))))
                                                        ? 
                                                       (0x00000fffU 
                                                        & (vlSelfRef.tb_apb_extra__DOT__master_addr 
                                                           >> 
                                                           (0x0000001fU 
                                                            & ((IData)(0x0000000cU) 
                                                               * (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master)))))
                                                        : 0U))) 
                                      << 0x0000000cU) 
                                     | (QData)((IData)(
                                                       ((0x17U 
                                                         >= 
                                                         (0x0000001fU 
                                                          & ((IData)(0x0000000cU) 
                                                             * (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master))))
                                                         ? 
                                                        (0x00000fffU 
                                                         & (vlSelfRef.tb_apb_extra__DOT__master_addr 
                                                            >> 
                                                            (0x0000001fU 
                                                             & ((IData)(0x0000000cU) 
                                                                * (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master)))))
                                                         : 0U)))))))),48);
    __Vtemp_1[0U] = (IData)((vlSelfRef.tb_apb_extra__DOT__master_wdata 
                             >> ((IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master) 
                                 << 5U)));
    __Vtemp_1[1U] = (IData)((vlSelfRef.tb_apb_extra__DOT__master_wdata 
                             >> ((IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master) 
                                 << 5U)));
    __Vtemp_1[2U] = (IData)((vlSelfRef.tb_apb_extra__DOT__master_wdata 
                             >> ((IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master) 
                                 << 5U)));
    __Vtemp_1[3U] = (IData)((vlSelfRef.tb_apb_extra__DOT__master_wdata 
                             >> ((IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master) 
                                 << 5U)));
    bufp->fullWData(oldp+16,(__Vtemp_1),128);
    bufp->fullCData(oldp+20,((0x0000000fU & (- (IData)(
                                                       (1U 
                                                        & ((IData)(vlSelfRef.tb_apb_extra__DOT__master_write) 
                                                           >> (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master))))))),4);
    bufp->fullSData(oldp+21,(((0x17U >= (0x0000001fU 
                                         & ((IData)(0x0000000cU) 
                                            * (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master))))
                               ? (0x00000fffU & (vlSelfRef.tb_apb_extra__DOT__master_addr 
                                                 >> 
                                                 (0x0000001fU 
                                                  & ((IData)(0x0000000cU) 
                                                     * (IData)(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__granted_master)))))
                               : 0U)),12);
    bufp->fullBit(oldp+22,(vlSelfRef.tb_apb_extra__DOT__u_apb__DOT__u_interconnect__DOT__u_master_arbiter__DOT__rr_ptr_q));
}
