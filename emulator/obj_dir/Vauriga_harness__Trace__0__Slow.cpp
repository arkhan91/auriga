// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Tracing implementation internals
#include "verilated_fst_c.h"
#include "Vauriga_harness__Syms.h"


VL_ATTR_COLD void Vauriga_harness___024root__trace_init_sub__TOP__0(Vauriga_harness___024root* vlSelf, VerilatedFst* tracep) {
    if (false && vlSelf) {}  // Prevent unused
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root__trace_init_sub__TOP__0\n"); );
    // Init
    const int c = vlSymsp->__Vm_baseCode;
    // Body
    tracep->declBit(c+332,0,"clk_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+333,0,"arst_ni",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+334,0,"inst_req_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+335,0,"inst_grnt_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+336,0,"inst_addr_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+337,0,"inst_data_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+338,0,"inst_valid_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+339,0,"data_mem_req_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+340,0,"data_mem_grnt_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+341,0,"data_mem_addr_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+342,0,"data_mem_rdata_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+343,0,"data_mem_wdata_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+344,0,"data_mem_valid_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+345,0,"data_mem_ren_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+346,0,"data_mem_wen_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->pushPrefix("auriga_harness", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBit(c+332,0,"clk_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+333,0,"arst_ni",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+334,0,"inst_req_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+335,0,"inst_grnt_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+336,0,"inst_addr_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+337,0,"inst_data_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+338,0,"inst_valid_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+339,0,"data_mem_req_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+340,0,"data_mem_grnt_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+341,0,"data_mem_addr_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+342,0,"data_mem_rdata_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+343,0,"data_mem_wdata_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+344,0,"data_mem_valid_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+345,0,"data_mem_ren_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+346,0,"data_mem_wen_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+3,0,"mock_inst_grnt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+4,0,"mock_inst_data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+5,0,"mock_inst_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+6,0,"mock_data_mem_grnt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+7,0,"mock_data_mem_rdata",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->pushPrefix("u_core", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBit(c+332,0,"clk_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+333,0,"arst_ni",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+334,0,"inst_req_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+3,0,"inst_grnt_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+336,0,"inst_addr_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+4,0,"inst_data_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+5,0,"inst_valid_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+339,0,"data_mem_req_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+6,0,"data_mem_grnt_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+341,0,"data_mem_addr_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+7,0,"data_mem_rdata_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+343,0,"data_mem_wdata_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+344,0,"data_mem_valid_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+345,0,"data_mem_ren_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+346,0,"data_mem_wen_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+336,0,"pc_fetch",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+8,0,"pc_dec",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+350,0,"pc_exe",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+351,0,"pc_mem",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+352,0,"pc_wb",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+9,0,"instruction",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+10,0,"instruction_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+140,0,"stall_comb",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+141,0,"stall_r",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->pushPrefix("operands_dec", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+329,0,"op_a",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+330,0,"op_b",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+331,0,"sign_extended",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("operands_fwd", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+353,0,"op_a",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+354,0,"op_b",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+355,0,"sign_extended",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("operands_mem", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+356,0,"op_a",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+357,0,"op_b",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+358,0,"sign_extended",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("operands_wb", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+359,0,"op_a",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+360,0,"op_b",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+361,0,"sign_extended",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->popPrefix();
    tracep->declBus(c+142,0,"forward_a",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+143,0,"forward_b",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBit(c+347,0,"mul_busy",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+362,0,"rd_exe",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+363,0,"rd_mem",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+364,0,"rd_wb",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+11,0,"alu_result_exe",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+12,0,"alu_result_mem",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+13,0,"alu_result_wb",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+144,0,"forward_data_a",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+145,0,"forward_data_b",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+14,0,"rd_mem_data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+15,0,"reg_write_exe",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+16,0,"reg_write_mem",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+16,0,"reg_write_wb",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+146,0,"csr_en",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+147,0,"csr_op",1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+148,0,"csr_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+353,0,"csr_wdata",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+149,0,"csr_rdata",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+150,0,"csr_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+151,0,"exception",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+152,0,"exc_cause",2, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+8,0,"exc_pc",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+365,0,"exc_tval",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+153,0,"mret",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+154,0,"sret",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+17,0,"priv_level",3, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+18,0,"trap_vector",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->pushPrefix("core_ctrl_dec", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->pushPrefix("addr", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+155,0,"rs1_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+156,0,"rs1_addr_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+157,0,"rs2_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+158,0,"rs2_addr_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+159,0,"rd_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+160,0,"rd_addr_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("alu_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+161,0,"alu_op",4, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+162,0,"alu_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+163,0,"invert",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("mem_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+164,0,"mem_op",5, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+165,0,"mem_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+166,0,"load_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+167,0,"store_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("branch_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+168,0,"branch_op",6, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+169,0,"branch_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("operand_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+170,0,"op_mux_sel_0",7, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+171,0,"op_mux_sel_1",7, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBit(c+172,0,"sign_ext_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+173,0,"rd_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->popPrefix();
    tracep->pushPrefix("csr_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+147,0,"csr_op",1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+148,0,"csr_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+174,0,"csr_data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("mul_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+175,0,"mul_op",8, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+176,0,"mul_en",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->declBit(c+177,0,"reg_write_en",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+178,0,"illegal_inst",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("core_ctrl_exe", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->pushPrefix("addr", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+19,0,"rs1_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+20,0,"rs1_addr_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+21,0,"rs2_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+22,0,"rs2_addr_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+23,0,"rd_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+24,0,"rd_addr_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("alu_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+25,0,"alu_op",4, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+26,0,"alu_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+27,0,"invert",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("mem_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+28,0,"mem_op",5, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+29,0,"mem_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+30,0,"load_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+31,0,"store_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("branch_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+32,0,"branch_op",6, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+33,0,"branch_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("operand_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+34,0,"op_mux_sel_0",7, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+35,0,"op_mux_sel_1",7, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBit(c+36,0,"sign_ext_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+37,0,"rd_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->popPrefix();
    tracep->pushPrefix("csr_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+38,0,"csr_op",1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+39,0,"csr_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+40,0,"csr_data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("mul_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+41,0,"mul_op",8, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+42,0,"mul_en",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->declBit(c+43,0,"reg_write_en",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+44,0,"illegal_inst",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("core_ctrl_mem", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->pushPrefix("addr", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+45,0,"rs1_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+46,0,"rs1_addr_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+47,0,"rs2_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+48,0,"rs2_addr_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+49,0,"rd_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+50,0,"rd_addr_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("alu_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+51,0,"alu_op",4, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+52,0,"alu_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+53,0,"invert",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("mem_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+54,0,"mem_op",5, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+55,0,"mem_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+56,0,"load_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+57,0,"store_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("branch_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+58,0,"branch_op",6, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+59,0,"branch_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("operand_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+60,0,"op_mux_sel_0",7, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+61,0,"op_mux_sel_1",7, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBit(c+62,0,"sign_ext_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+63,0,"rd_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->popPrefix();
    tracep->pushPrefix("csr_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+64,0,"csr_op",1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+65,0,"csr_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+66,0,"csr_data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("mul_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+67,0,"mul_op",8, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+68,0,"mul_en",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->declBit(c+69,0,"reg_write_en",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+70,0,"illegal_inst",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("core_ctrl_wb", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->pushPrefix("addr", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+45,0,"rs1_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+46,0,"rs1_addr_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+47,0,"rs2_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+48,0,"rs2_addr_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+49,0,"rd_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+50,0,"rd_addr_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("alu_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+51,0,"alu_op",4, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+52,0,"alu_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+53,0,"invert",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("mem_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+54,0,"mem_op",5, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+55,0,"mem_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+56,0,"load_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+57,0,"store_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("branch_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+58,0,"branch_op",6, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+59,0,"branch_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("operand_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+60,0,"op_mux_sel_0",7, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+61,0,"op_mux_sel_1",7, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBit(c+62,0,"sign_ext_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+63,0,"rd_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->popPrefix();
    tracep->pushPrefix("csr_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+64,0,"csr_op",1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+65,0,"csr_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+66,0,"csr_data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("mul_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+67,0,"mul_op",8, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+68,0,"mul_en",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->declBit(c+69,0,"reg_write_en",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+70,0,"illegal_inst",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->declBus(c+136,0,"rs1_data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+137,0,"rs2_data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+366,0,"stall",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->pushPrefix("u_core_decoder", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBit(c+332,0,"clk_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+333,0,"arst_ni",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+141,0,"stall_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+9,0,"instruction_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+336,0,"program_cnt_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+364,0,"rd_addr_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+13,0,"rd_data_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->pushPrefix("core_ctrl_i", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->pushPrefix("addr", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+45,0,"rs1_addr",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+46,0,"rs1_addr_sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+47,0,"rs2_addr",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+48,0,"rs2_addr_sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+49,0,"rd_addr",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+50,0,"rd_addr_sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("alu_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+51,0,"alu_op",4, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+52,0,"alu_sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+53,0,"invert",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("mem_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+54,0,"mem_op",5, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+55,0,"mem_sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+56,0,"load_sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+57,0,"store_sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("branch_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+58,0,"branch_op",6, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+59,0,"branch_sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("operand_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+60,0,"op_mux_sel_0",7, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+61,0,"op_mux_sel_1",7, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBit(c+62,0,"sign_ext_sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+63,0,"rd_addr",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->popPrefix();
    tracep->pushPrefix("csr_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+64,0,"csr_op",1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+65,0,"csr_addr",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+66,0,"csr_data",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("mul_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+67,0,"mul_op",8, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+68,0,"mul_en",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->declBit(c+69,0,"reg_write_en",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+70,0,"illegal_inst",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("operands_o", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+329,0,"op_a",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+330,0,"op_b",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+331,0,"sign_extended",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->popPrefix();
    tracep->declBus(c+8,0,"program_cnt_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->pushPrefix("core_ctrl_o", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->pushPrefix("addr", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+155,0,"rs1_addr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+156,0,"rs1_addr_sel",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+157,0,"rs2_addr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+158,0,"rs2_addr_sel",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+159,0,"rd_addr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+160,0,"rd_addr_sel",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("alu_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+161,0,"alu_op",4, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+162,0,"alu_sel",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+163,0,"invert",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("mem_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+164,0,"mem_op",5, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+165,0,"mem_sel",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+166,0,"load_sel",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+167,0,"store_sel",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("branch_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+168,0,"branch_op",6, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+169,0,"branch_sel",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("operand_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+170,0,"op_mux_sel_0",7, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+171,0,"op_mux_sel_1",7, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBit(c+172,0,"sign_ext_sel",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+173,0,"rd_addr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->popPrefix();
    tracep->pushPrefix("csr_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+147,0,"csr_op",1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+148,0,"csr_addr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+174,0,"csr_data",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("mul_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+175,0,"mul_op",8, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+176,0,"mul_en",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->declBit(c+177,0,"reg_write_en",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+178,0,"illegal_inst",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->declBit(c+71,0,"mul_div_req_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+72,0,"mul_div_op_o",8, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+73,0,"mul_div_valid_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+138,0,"rs1_data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+139,0,"rs2_data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+74,0,"opcode",9, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 6,0);
    tracep->declBus(c+75,0,"alu_op",4, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+76,0,"mul_op",8, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+75,0,"mem_op",5, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+75,0,"branch_op",6, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->pushPrefix("core_ctrl_d", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->pushPrefix("addr", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+179,0,"rs1_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+180,0,"rs1_addr_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+181,0,"rs2_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+182,0,"rs2_addr_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+183,0,"rd_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+184,0,"rd_addr_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("alu_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+185,0,"alu_op",4, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+186,0,"alu_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+187,0,"invert",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("mem_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+188,0,"mem_op",5, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+189,0,"mem_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+190,0,"load_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+191,0,"store_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("branch_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+192,0,"branch_op",6, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+193,0,"branch_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("operand_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+194,0,"op_mux_sel_0",7, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+195,0,"op_mux_sel_1",7, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBit(c+196,0,"sign_ext_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+197,0,"rd_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->popPrefix();
    tracep->pushPrefix("csr_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+198,0,"csr_op",1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+199,0,"csr_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+200,0,"csr_data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("mul_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+201,0,"mul_op",8, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+202,0,"mul_en",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->declBit(c+203,0,"reg_write_en",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+204,0,"illegal_inst",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("core_ctrl_q", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->pushPrefix("addr", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+155,0,"rs1_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+156,0,"rs1_addr_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+157,0,"rs2_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+158,0,"rs2_addr_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+159,0,"rd_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+160,0,"rd_addr_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("alu_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+161,0,"alu_op",4, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+162,0,"alu_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+163,0,"invert",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("mem_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+164,0,"mem_op",5, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+165,0,"mem_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+166,0,"load_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+167,0,"store_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("branch_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+168,0,"branch_op",6, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+169,0,"branch_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("operand_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+170,0,"op_mux_sel_0",7, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+171,0,"op_mux_sel_1",7, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBit(c+172,0,"sign_ext_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+173,0,"rd_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->popPrefix();
    tracep->pushPrefix("csr_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+147,0,"csr_op",1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+148,0,"csr_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+174,0,"csr_data",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("mul_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+175,0,"mul_op",8, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+176,0,"mul_en",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->declBit(c+177,0,"reg_write_en",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+178,0,"illegal_inst",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("alu_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+205,0,"alu_op",4, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+206,0,"alu_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+207,0,"invert",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("mem_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+208,0,"mem_op",5, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+209,0,"mem_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+210,0,"load_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+211,0,"store_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("branch_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+212,0,"branch_op",6, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+213,0,"branch_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("operand_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+214,0,"op_mux_sel_0",7, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+215,0,"op_mux_sel_1",7, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBit(c+216,0,"sign_ext_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+217,0,"rd_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->popPrefix();
    tracep->pushPrefix("regfile_addr", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+218,0,"rs1_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+219,0,"rs1_addr_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+220,0,"rs2_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+221,0,"rs2_addr_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+222,0,"rd_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+223,0,"rd_addr_sel",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->declBus(c+77,0,"imm_full",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+8,0,"program_cnt_q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+78,0,"is_mul_div",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+79,0,"is_mul",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+80,0,"is_div",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+81,0,"decode_immediate__Vstatic__imm",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->pushPrefix("u_core_regfile", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBit(c+332,0,"clk_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+333,0,"arst_ni",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+141,0,"stall_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+69,0,"rdes_we_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+218,0,"rsrc0_addr_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+220,0,"rsrc1_addr_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+364,0,"rdes_addr_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+13,0,"rdes_data_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+138,0,"rsrc0_data_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+139,0,"rsrc1_data_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->pushPrefix("regfile", VerilatedTracePrefixType::ARRAY_UNPACKED);
    for (int i = 0; i < 32; ++i) {
        tracep->declBus(c+224+i*1,0,"",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, true,(i+0), 31,0);
    }
    tracep->popPrefix();
    tracep->declBus(c+218,0,"rs0_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+220,0,"rs1_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+364,0,"rd_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->pushPrefix("unnamedblk1", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+82,0,"i",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->popPrefix();
    tracep->popPrefix();
    tracep->popPrefix();
    tracep->pushPrefix("u_core_execution", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBit(c+332,0,"clk_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+333,0,"arst_ni",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+141,0,"stall_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->pushPrefix("operands_i", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+353,0,"op_a",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+354,0,"op_b",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+355,0,"sign_extended",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->popPrefix();
    tracep->declBus(c+8,0,"program_cnt_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->pushPrefix("core_ctrl_i", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->pushPrefix("addr", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+155,0,"rs1_addr",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+156,0,"rs1_addr_sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+157,0,"rs2_addr",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+158,0,"rs2_addr_sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+159,0,"rd_addr",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+160,0,"rd_addr_sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("alu_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+161,0,"alu_op",4, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+162,0,"alu_sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+163,0,"invert",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("mem_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+164,0,"mem_op",5, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+165,0,"mem_sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+166,0,"load_sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+167,0,"store_sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("branch_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+168,0,"branch_op",6, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+169,0,"branch_sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("operand_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+170,0,"op_mux_sel_0",7, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+171,0,"op_mux_sel_1",7, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBit(c+172,0,"sign_ext_sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+173,0,"rd_addr",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->popPrefix();
    tracep->pushPrefix("csr_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+147,0,"csr_op",1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+148,0,"csr_addr",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+174,0,"csr_data",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("mul_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+175,0,"mul_op",8, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+176,0,"mul_en",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->declBit(c+177,0,"reg_write_en",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+178,0,"illegal_inst",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("core_ctrl_o", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->pushPrefix("addr", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+19,0,"rs1_addr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+20,0,"rs1_addr_sel",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+21,0,"rs2_addr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+22,0,"rs2_addr_sel",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+23,0,"rd_addr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+24,0,"rd_addr_sel",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("alu_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+25,0,"alu_op",4, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+26,0,"alu_sel",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+27,0,"invert",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("mem_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+28,0,"mem_op",5, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+29,0,"mem_sel",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+30,0,"load_sel",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+31,0,"store_sel",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("branch_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+32,0,"branch_op",6, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+33,0,"branch_sel",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("operand_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+34,0,"op_mux_sel_0",7, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+35,0,"op_mux_sel_1",7, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBit(c+36,0,"sign_ext_sel",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+37,0,"rd_addr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->popPrefix();
    tracep->pushPrefix("csr_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+38,0,"csr_op",1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+39,0,"csr_addr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+40,0,"csr_data",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("mul_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+41,0,"mul_op",8, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+42,0,"mul_en",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->declBit(c+43,0,"reg_write_en",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+44,0,"illegal_inst",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("alu_result_o", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+83,0,"alu_out",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declQuad(c+84,0,"adder",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 32,0);
    tracep->declBit(c+86,0,"compare",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+87,0,"zero",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+88,0,"branch_taken",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+11,0,"branch_target",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->popPrefix();
    tracep->declBit(c+146,0,"csr_en_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+147,0,"csr_op_o",1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+148,0,"csr_addr_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+353,0,"csr_wdata_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+149,0,"csr_rdata_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+150,0,"csr_valid_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+347,0,"mul_busy_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+151,0,"exception_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+152,0,"exc_cause_o",2, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+8,0,"exc_pc_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+365,0,"exc_tval_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+153,0,"mret_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+154,0,"sret_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->pushPrefix("alu_result_d", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+256,0,"alu_out",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declQuad(c+257,0,"adder",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 32,0);
    tracep->declBit(c+259,0,"compare",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+260,0,"zero",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+261,0,"branch_taken",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+262,0,"branch_target",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->popPrefix();
    tracep->declBit(c+263,0,"is_csr_instr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+264,0,"is_ecall",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+265,0,"is_ebreak",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+266,0,"is_mret",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+267,0,"is_sret",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+176,0,"is_mul_instr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+89,0,"mul_result",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+90,0,"mul_result_valid",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+347,0,"mul_busy",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->pushPrefix("u_alu", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->pushPrefix("operands_i", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+353,0,"op_a",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+354,0,"op_b",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+355,0,"sign_extended",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("alu_ctrl_i", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+161,0,"alu_op",4, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+162,0,"alu_sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+163,0,"invert",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->declBus(c+8,0,"program_cnt_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->pushPrefix("branch_ctrl_i", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+168,0,"branch_op",6, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+169,0,"branch_sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("alu_result_o", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+256,0,"alu_out",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declQuad(c+257,0,"adder",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 32,0);
    tracep->declBit(c+259,0,"compare",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+260,0,"zero",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+261,0,"branch_taken",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+262,0,"branch_target",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->popPrefix();
    tracep->declBus(c+268,0,"alu_out",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declQuad(c+269,0,"adder_result",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 32,0);
    tracep->declBus(c+367,0,"mul_result",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+1,0,"div_result",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+2,0,"rem_result",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+271,0,"branch_taken",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+368,0,"srl_result",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+353,0,"op_a_debug",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+354,0,"op_b_debug",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("u_mul_div_unit", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBit(c+332,0,"clk_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+333,0,"arst_ni",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+353,0,"operand_a_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+354,0,"operand_b_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+175,0,"mul_op_i",8, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+272,0,"valid_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+89,0,"result_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+90,0,"result_valid_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+347,0,"busy_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+91,0,"operand_a_q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+92,0,"operand_b_q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+93,0,"mul_op_q",8, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+90,0,"valid_q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declQuad(c+94,0,"mul_result_unsigned",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 63,0);
    tracep->declQuad(c+96,0,"mul_result_signed",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 63,0);
    tracep->declQuad(c+94,0,"mul_result_signed_unsigned",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 63,0);
    tracep->declBus(c+98,0,"div_result",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+99,0,"rem_result",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+100,0,"div_by_zero",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+369,0,"extended_a",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+370,0,"extended_b",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+101,0,"div_result_unsigned",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+102,0,"rem_result_unsigned",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->popPrefix();
    tracep->popPrefix();
    tracep->pushPrefix("u_core_fetch", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBit(c+332,0,"clk_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+333,0,"arst_ni",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+141,0,"stall_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+334,0,"inst_req_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+3,0,"inst_grnt_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+336,0,"inst_addr_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+4,0,"inst_data_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+5,0,"inst_valid_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+371,0,"flush_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+371,0,"exception_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+371,0,"branch_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+336,0,"pc_next_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+365,0,"branch_pc_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+9,0,"instruction_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+10,0,"instruction_valid_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+336,0,"program_cnt_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+103,0,"program_counter_q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+323,0,"program_counter_d",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+324,0,"instruction_d",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+9,0,"instruction_q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+325,0,"instr_req_d",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+104,0,"instr_req_q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+326,0,"instr_valid_d",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+10,0,"instr_valid_q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+327,0,"flush_from_bp",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+348,0,"predicted_pc",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->pushPrefix("u_BranchPredictionUnit", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBit(c+332,0,"clk_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+333,0,"arst_ni",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+336,0,"PC",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+371,0,"exception_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+371,0,"Branch",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+371,0,"BranchTaken",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+365,0,"BranchTarget",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+348,0,"PredictedPC",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+327,0,"Flush_IF",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+327,0,"Flush_ID",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+105,0,"index",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 7,0);
    tracep->declBus(c+328,0,"state",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->pushPrefix("unnamedblk1", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+349,0,"i",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->popPrefix();
    tracep->popPrefix();
    tracep->popPrefix();
    tracep->pushPrefix("u_core_mem", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBit(c+332,0,"clk_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+333,0,"arst_ni",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->pushPrefix("core_ctrl_i", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->pushPrefix("addr", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+19,0,"rs1_addr",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+20,0,"rs1_addr_sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+21,0,"rs2_addr",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+22,0,"rs2_addr_sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+23,0,"rd_addr",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+24,0,"rd_addr_sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("alu_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+25,0,"alu_op",4, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+26,0,"alu_sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+27,0,"invert",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("mem_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+28,0,"mem_op",5, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+29,0,"mem_sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+30,0,"load_sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+31,0,"store_sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("branch_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+32,0,"branch_op",6, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+33,0,"branch_sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("operand_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+34,0,"op_mux_sel_0",7, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+35,0,"op_mux_sel_1",7, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBit(c+36,0,"sign_ext_sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+37,0,"rd_addr",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->popPrefix();
    tracep->pushPrefix("csr_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+38,0,"csr_op",1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+39,0,"csr_addr",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+40,0,"csr_data",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("mul_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+41,0,"mul_op",8, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+42,0,"mul_en",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->declBit(c+43,0,"reg_write_en",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+44,0,"illegal_inst",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->declBus(c+11,0,"alu_result_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+354,0,"operands_b_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+141,0,"stall_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->pushPrefix("core_ctrl_o", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->pushPrefix("addr", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+45,0,"rs1_addr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+46,0,"rs1_addr_sel",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+47,0,"rs2_addr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+48,0,"rs2_addr_sel",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+49,0,"rd_addr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+50,0,"rd_addr_sel",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("alu_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+51,0,"alu_op",4, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+52,0,"alu_sel",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+53,0,"invert",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("mem_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+54,0,"mem_op",5, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+55,0,"mem_sel",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+56,0,"load_sel",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+57,0,"store_sel",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("branch_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+58,0,"branch_op",6, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+59,0,"branch_sel",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("operand_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+60,0,"op_mux_sel_0",7, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+61,0,"op_mux_sel_1",7, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBit(c+62,0,"sign_ext_sel",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+63,0,"rd_addr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->popPrefix();
    tracep->pushPrefix("csr_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+64,0,"csr_op",1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+65,0,"csr_addr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+66,0,"csr_data",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("mul_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+67,0,"mul_op",8, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+68,0,"mul_en",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->declBit(c+69,0,"reg_write_en",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+70,0,"illegal_inst",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->declBus(c+12,0,"alu_result_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+14,0,"mem_rdata_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+339,0,"data_mem_req_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+6,0,"data_mem_grnt_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+341,0,"data_mem_addr_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+7,0,"data_mem_rdata_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+343,0,"data_mem_wdata_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+344,0,"data_mem_valid_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+345,0,"data_mem_ren_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+346,0,"data_mem_wen_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+14,0,"mem_rdata",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("u_core_regfile", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBit(c+332,0,"clk_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+333,0,"arst_ni",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+366,0,"stall_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+69,0,"rdes_we_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+155,0,"rsrc0_addr_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+157,0,"rsrc1_addr_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+63,0,"rdes_addr_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+13,0,"rdes_data_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+136,0,"rsrc0_data_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+137,0,"rsrc1_data_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->pushPrefix("regfile", VerilatedTracePrefixType::ARRAY_UNPACKED);
    for (int i = 0; i < 32; ++i) {
        tracep->declBus(c+273+i*1,0,"",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, true,(i+0), 31,0);
    }
    tracep->popPrefix();
    tracep->declBus(c+155,0,"rs0_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+157,0,"rs1_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+63,0,"rd_addr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->pushPrefix("unnamedblk1", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+106,0,"i",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INT, false,-1, 31,0);
    tracep->popPrefix();
    tracep->popPrefix();
    tracep->pushPrefix("u_core_writeback", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBit(c+332,0,"clk_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+333,0,"arst_ni",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+141,0,"stall_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+12,0,"alu_result_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+14,0,"mem_read_data_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->pushPrefix("core_ctrl_i", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->pushPrefix("addr", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+45,0,"rs1_addr",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+46,0,"rs1_addr_sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+47,0,"rs2_addr",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+48,0,"rs2_addr_sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+49,0,"rd_addr",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+50,0,"rd_addr_sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("alu_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+51,0,"alu_op",4, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+52,0,"alu_sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+53,0,"invert",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("mem_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+54,0,"mem_op",5, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+55,0,"mem_sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+56,0,"load_sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+57,0,"store_sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("branch_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+58,0,"branch_op",6, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+59,0,"branch_sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("operand_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+60,0,"op_mux_sel_0",7, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+61,0,"op_mux_sel_1",7, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBit(c+62,0,"sign_ext_sel",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+63,0,"rd_addr",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->popPrefix();
    tracep->pushPrefix("csr_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+64,0,"csr_op",1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+65,0,"csr_addr",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+66,0,"csr_data",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("mul_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+67,0,"mul_op",8, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+68,0,"mul_en",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->declBit(c+69,0,"reg_write_en",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+70,0,"illegal_inst",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("core_ctrl_o", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->pushPrefix("addr", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+45,0,"rs1_addr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+46,0,"rs1_addr_sel",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+47,0,"rs2_addr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+48,0,"rs2_addr_sel",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+49,0,"rd_addr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+50,0,"rd_addr_sel",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("alu_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+51,0,"alu_op",4, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+52,0,"alu_sel",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+53,0,"invert",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("mem_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+54,0,"mem_op",5, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+55,0,"mem_sel",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+56,0,"load_sel",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+57,0,"store_sel",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("branch_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+58,0,"branch_op",6, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+59,0,"branch_sel",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->pushPrefix("operand_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+60,0,"op_mux_sel_0",7, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+61,0,"op_mux_sel_1",7, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBit(c+62,0,"sign_ext_sel",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+63,0,"rd_addr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->popPrefix();
    tracep->pushPrefix("csr_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+64,0,"csr_op",1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+65,0,"csr_addr",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+66,0,"csr_data",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("mul_ctrl", VerilatedTracePrefixType::STRUCT_PACKED);
    tracep->declBus(c+67,0,"mul_op",8, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBit(c+68,0,"mul_en",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->declBit(c+69,0,"reg_write_en",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+70,0,"illegal_inst",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->declBus(c+13,0,"wb_result_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+107,0,"alu_result_q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+108,0,"mem_read_data_q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("u_csr_unit", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBit(c+332,0,"clk_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+333,0,"arst_ni",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+146,0,"csr_en_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+147,0,"csr_op_i",1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 2,0);
    tracep->declBus(c+148,0,"csr_addr_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 11,0);
    tracep->declBus(c+353,0,"csr_wdata_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+149,0,"csr_rdata_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+150,0,"csr_valid_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+151,0,"exception_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+152,0,"exc_cause_i",2, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+8,0,"exc_pc_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+365,0,"exc_tval_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+153,0,"mret_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+154,0,"sret_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+17,0,"priv_level_o",3, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+18,0,"trap_vector_o",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+371,0,"ext_interrupt_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+371,0,"timer_interrupt_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+371,0,"sw_interrupt_i",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+109,0,"mstatus_q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+305,0,"mstatus_d",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+110,0,"misa_q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+306,0,"misa_d",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+111,0,"mie_q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+307,0,"mie_d",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+112,0,"mtvec_q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+308,0,"mtvec_d",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+113,0,"mscratch_q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+309,0,"mscratch_d",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+114,0,"mepc_q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+310,0,"mepc_d",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+115,0,"mcause_q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+311,0,"mcause_d",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+116,0,"mtval_q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+312,0,"mtval_d",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+117,0,"mip_q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+118,0,"mip_d",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declQuad(c+119,0,"mcycle_q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 63,0);
    tracep->declQuad(c+121,0,"mcycle_d",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 63,0);
    tracep->declQuad(c+123,0,"minstret_q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 63,0);
    tracep->declQuad(c+123,0,"minstret_d",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 63,0);
    tracep->declBus(c+125,0,"mhartid_q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+126,0,"sstatus_q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+313,0,"sstatus_d",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+127,0,"sie_q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+314,0,"sie_d",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+128,0,"stvec_q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+315,0,"stvec_d",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+129,0,"sscratch_q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+316,0,"sscratch_d",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+130,0,"sepc_q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+317,0,"sepc_d",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+131,0,"scause_q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+318,0,"scause_d",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+132,0,"stval_q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+319,0,"stval_d",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+133,0,"sip_q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+134,0,"sip_d",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+135,0,"satp_q",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+320,0,"satp_d",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+17,0,"priv_level_q",3, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+321,0,"priv_level_d",3, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->popPrefix();
    tracep->pushPrefix("u_forwarding", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+155,0,"rs1_decode",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+157,0,"rs2_decode",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+23,0,"rd_execute",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+49,0,"rd_memory",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+49,0,"rd_writeback",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+15,0,"reg_write_exe",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+16,0,"reg_write_mem",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+16,0,"reg_write_wb",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+11,0,"result_execute",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+12,0,"result_memory",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+13,0,"result_writeback",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBit(c+55,0,"mem_read_mem",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+347,0,"mul_div_pending",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBus(c+142,0,"forward_a",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+143,0,"forward_b",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 1,0);
    tracep->declBus(c+144,0,"operand_a_fwd",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->declBus(c+145,0,"operand_b_fwd",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 31,0);
    tracep->popPrefix();
    tracep->pushPrefix("u_hazard_detection", VerilatedTracePrefixType::SCOPE_MODULE);
    tracep->declBus(c+155,0,"rs1_dec",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+157,0,"rs2_dec",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+23,0,"rd_exe",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBus(c+49,0,"rd_mem",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1, 4,0);
    tracep->declBit(c+29,0,"mem_read_exe",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+55,0,"mem_read_mem",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+347,0,"mul_div_busy",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+140,0,"stall",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+322,0,"hazard_exe",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->declBit(c+371,0,"hazard_mem",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, false,-1);
    tracep->popPrefix();
    tracep->popPrefix();
    tracep->popPrefix();
}

VL_ATTR_COLD void Vauriga_harness___024root__trace_init_top(Vauriga_harness___024root* vlSelf, VerilatedFst* tracep) {
    if (false && vlSelf) {}  // Prevent unused
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root__trace_init_top\n"); );
    // Body
    Vauriga_harness___024root__trace_init_sub__TOP__0(vlSelf, tracep);
}

VL_ATTR_COLD void Vauriga_harness___024root__trace_const_0(void* voidSelf, VerilatedFst::Buffer* bufp);
VL_ATTR_COLD void Vauriga_harness___024root__trace_full_0(void* voidSelf, VerilatedFst::Buffer* bufp);
void Vauriga_harness___024root__trace_chg_0(void* voidSelf, VerilatedFst::Buffer* bufp);
void Vauriga_harness___024root__trace_cleanup(void* voidSelf, VerilatedFst* /*unused*/);

VL_ATTR_COLD void Vauriga_harness___024root__trace_register(Vauriga_harness___024root* vlSelf, VerilatedFst* tracep) {
    if (false && vlSelf) {}  // Prevent unused
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root__trace_register\n"); );
    // Body
    tracep->addConstCb(&Vauriga_harness___024root__trace_const_0, 0U, vlSelf);
    tracep->addFullCb(&Vauriga_harness___024root__trace_full_0, 0U, vlSelf);
    tracep->addChgCb(&Vauriga_harness___024root__trace_chg_0, 0U, vlSelf);
    tracep->addCleanupCb(&Vauriga_harness___024root__trace_cleanup, vlSelf);
}

VL_ATTR_COLD void Vauriga_harness___024root__trace_const_0_sub_0(Vauriga_harness___024root* vlSelf, VerilatedFst::Buffer* bufp);

VL_ATTR_COLD void Vauriga_harness___024root__trace_const_0(void* voidSelf, VerilatedFst::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root__trace_const_0\n"); );
    // Init
    Vauriga_harness___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vauriga_harness___024root*>(voidSelf);
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    // Body
    Vauriga_harness___024root__trace_const_0_sub_0((&vlSymsp->TOP), bufp);
}

VL_ATTR_COLD void Vauriga_harness___024root__trace_const_0_sub_0(Vauriga_harness___024root* vlSelf, VerilatedFst::Buffer* bufp) {
    if (false && vlSelf) {}  // Prevent unused
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root__trace_const_0_sub_0\n"); );
    // Init
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode);
    // Body
    bufp->fullIData(oldp+350,(vlSelf->auriga_harness__DOT__u_core__DOT__pc_exe),32);
    bufp->fullIData(oldp+351,(vlSelf->auriga_harness__DOT__u_core__DOT__pc_mem),32);
    bufp->fullIData(oldp+352,(vlSelf->auriga_harness__DOT__u_core__DOT__pc_wb),32);
    bufp->fullIData(oldp+353,(vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U]),32);
    bufp->fullIData(oldp+354,(vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[1U]),32);
    bufp->fullIData(oldp+355,(vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[0U]),32);
    bufp->fullIData(oldp+356,(vlSelf->auriga_harness__DOT__u_core__DOT__operands_mem[2U]),32);
    bufp->fullIData(oldp+357,(vlSelf->auriga_harness__DOT__u_core__DOT__operands_mem[1U]),32);
    bufp->fullIData(oldp+358,(vlSelf->auriga_harness__DOT__u_core__DOT__operands_mem[0U]),32);
    bufp->fullIData(oldp+359,(vlSelf->auriga_harness__DOT__u_core__DOT__operands_wb[2U]),32);
    bufp->fullIData(oldp+360,(vlSelf->auriga_harness__DOT__u_core__DOT__operands_wb[1U]),32);
    bufp->fullIData(oldp+361,(vlSelf->auriga_harness__DOT__u_core__DOT__operands_wb[0U]),32);
    bufp->fullCData(oldp+362,(vlSelf->auriga_harness__DOT__u_core__DOT__rd_exe),5);
    bufp->fullCData(oldp+363,(vlSelf->auriga_harness__DOT__u_core__DOT__rd_mem),5);
    bufp->fullCData(oldp+364,(vlSelf->auriga_harness__DOT__u_core__DOT__rd_wb),5);
    bufp->fullIData(oldp+365,(0U),32);
    bufp->fullBit(oldp+366,(vlSelf->auriga_harness__DOT__u_core__DOT__stall));
    bufp->fullIData(oldp+367,((vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U] 
                               * vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[1U])),32);
    bufp->fullIData(oldp+368,((vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[2U] 
                               >> (0x1fU & vlSelf->auriga_harness__DOT__u_core__DOT__operands_fwd[1U]))),32);
    bufp->fullIData(oldp+369,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__extended_a),32);
    bufp->fullIData(oldp+370,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__extended_b),32);
    bufp->fullBit(oldp+371,(0U));
}

VL_ATTR_COLD void Vauriga_harness___024root__trace_full_0_sub_0(Vauriga_harness___024root* vlSelf, VerilatedFst::Buffer* bufp);

VL_ATTR_COLD void Vauriga_harness___024root__trace_full_0(void* voidSelf, VerilatedFst::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root__trace_full_0\n"); );
    // Init
    Vauriga_harness___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vauriga_harness___024root*>(voidSelf);
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    // Body
    Vauriga_harness___024root__trace_full_0_sub_0((&vlSymsp->TOP), bufp);
}

VL_ATTR_COLD void Vauriga_harness___024root__trace_full_0_sub_0(Vauriga_harness___024root* vlSelf, VerilatedFst::Buffer* bufp) {
    if (false && vlSelf) {}  // Prevent unused
    Vauriga_harness__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vauriga_harness___024root__trace_full_0_sub_0\n"); );
    // Init
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode);
    // Body
    bufp->fullIData(oldp+1,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_alu__DOT__div_result),32);
    bufp->fullIData(oldp+2,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_alu__DOT__rem_result),32);
    bufp->fullBit(oldp+3,(vlSelf->auriga_harness__DOT__mock_inst_grnt));
    bufp->fullIData(oldp+4,(vlSelf->auriga_harness__DOT__mock_inst_data),32);
    bufp->fullBit(oldp+5,(vlSelf->auriga_harness__DOT__mock_inst_valid));
    bufp->fullBit(oldp+6,(vlSelf->auriga_harness__DOT__mock_data_mem_grnt));
    bufp->fullIData(oldp+7,(vlSelf->auriga_harness__DOT__mock_data_mem_rdata),32);
    bufp->fullIData(oldp+8,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__program_cnt_q),32);
    bufp->fullIData(oldp+9,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q),32);
    bufp->fullBit(oldp+10,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instr_valid_q));
    bufp->fullIData(oldp+11,(vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[0U]),32);
    bufp->fullIData(oldp+12,(vlSelf->auriga_harness__DOT__u_core__DOT__alu_result_mem),32);
    bufp->fullIData(oldp+13,(vlSelf->auriga_harness__DOT__u_core__DOT__alu_result_wb),32);
    bufp->fullIData(oldp+14,(((0x100U & vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U])
                               ? ((0x80U & vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U])
                                   ? 0U : ((0x40U & 
                                            vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U])
                                            ? (0xffffU 
                                               & vlSelf->auriga_harness__DOT__mock_data_mem_rdata)
                                            : (0xffU 
                                               & vlSelf->auriga_harness__DOT__mock_data_mem_rdata)))
                               : ((0x80U & vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U])
                                   ? ((0x40U & vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U])
                                       ? 0U : vlSelf->auriga_harness__DOT__mock_data_mem_rdata)
                                   : ((0x40U & vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U])
                                       ? (((- (IData)(
                                                      (1U 
                                                       & (vlSelf->auriga_harness__DOT__mock_data_mem_rdata 
                                                          >> 0xfU)))) 
                                           << 0x10U) 
                                          | (0xffffU 
                                             & vlSelf->auriga_harness__DOT__mock_data_mem_rdata))
                                       : (((- (IData)(
                                                      (1U 
                                                       & (vlSelf->auriga_harness__DOT__mock_data_mem_rdata 
                                                          >> 7U)))) 
                                           << 8U) | 
                                          (0xffU & vlSelf->auriga_harness__DOT__mock_data_mem_rdata)))))),32);
    bufp->fullBit(oldp+15,((0U != (0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[1U] 
                                            >> 0x15U)))));
    bufp->fullBit(oldp+16,((0U != (0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[1U] 
                                            >> 0x15U)))));
    bufp->fullCData(oldp+17,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__priv_level_q),2);
    bufp->fullIData(oldp+18,(((3U == (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__priv_level_q))
                               ? vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mtvec_q
                               : vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__stvec_q)),32);
    bufp->fullCData(oldp+19,((vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                              >> 0x1bU)),5);
    bufp->fullBit(oldp+20,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                                  >> 0x1aU))));
    bufp->fullCData(oldp+21,((0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                                       >> 0x15U))),5);
    bufp->fullBit(oldp+22,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                                  >> 0x14U))));
    bufp->fullCData(oldp+23,((0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                                       >> 0xfU))),5);
    bufp->fullBit(oldp+24,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                                  >> 0xeU))));
    bufp->fullCData(oldp+25,((7U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                                    >> 0xbU))),3);
    bufp->fullBit(oldp+26,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                                  >> 0xaU))));
    bufp->fullBit(oldp+27,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                                  >> 9U))));
    bufp->fullCData(oldp+28,((7U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                                    >> 6U))),3);
    bufp->fullBit(oldp+29,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                                  >> 5U))));
    bufp->fullBit(oldp+30,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                                  >> 4U))));
    bufp->fullBit(oldp+31,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U] 
                                  >> 3U))));
    bufp->fullCData(oldp+32,((7U & vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[2U])),3);
    bufp->fullBit(oldp+33,((vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[1U] 
                            >> 0x1fU)));
    bufp->fullCData(oldp+34,((3U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[1U] 
                                    >> 0x1dU))),2);
    bufp->fullCData(oldp+35,((3U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[1U] 
                                    >> 0x1bU))),2);
    bufp->fullBit(oldp+36,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[1U] 
                                  >> 0x1aU))));
    bufp->fullCData(oldp+37,((0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[1U] 
                                       >> 0x15U))),5);
    bufp->fullCData(oldp+38,((7U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[1U] 
                                    >> 0x12U))),3);
    bufp->fullSData(oldp+39,((0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[1U] 
                                        >> 6U))),12);
    bufp->fullIData(oldp+40,(((vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[1U] 
                               << 0x1aU) | (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[0U] 
                                            >> 6U))),32);
    bufp->fullCData(oldp+41,((7U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[0U] 
                                    >> 3U))),3);
    bufp->fullBit(oldp+42,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[0U] 
                                  >> 2U))));
    bufp->fullBit(oldp+43,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[0U] 
                                  >> 1U))));
    bufp->fullBit(oldp+44,((1U & vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_exe[0U])));
    bufp->fullCData(oldp+45,((vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U] 
                              >> 0x1bU)),5);
    bufp->fullBit(oldp+46,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U] 
                                  >> 0x1aU))));
    bufp->fullCData(oldp+47,((0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U] 
                                       >> 0x15U))),5);
    bufp->fullBit(oldp+48,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U] 
                                  >> 0x14U))));
    bufp->fullCData(oldp+49,((0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U] 
                                       >> 0xfU))),5);
    bufp->fullBit(oldp+50,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U] 
                                  >> 0xeU))));
    bufp->fullCData(oldp+51,((7U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U] 
                                    >> 0xbU))),3);
    bufp->fullBit(oldp+52,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U] 
                                  >> 0xaU))));
    bufp->fullBit(oldp+53,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U] 
                                  >> 9U))));
    bufp->fullCData(oldp+54,((7U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U] 
                                    >> 6U))),3);
    bufp->fullBit(oldp+55,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U] 
                                  >> 5U))));
    bufp->fullBit(oldp+56,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U] 
                                  >> 4U))));
    bufp->fullBit(oldp+57,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U] 
                                  >> 3U))));
    bufp->fullCData(oldp+58,((7U & vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[2U])),3);
    bufp->fullBit(oldp+59,((vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[1U] 
                            >> 0x1fU)));
    bufp->fullCData(oldp+60,((3U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[1U] 
                                    >> 0x1dU))),2);
    bufp->fullCData(oldp+61,((3U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[1U] 
                                    >> 0x1bU))),2);
    bufp->fullBit(oldp+62,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[1U] 
                                  >> 0x1aU))));
    bufp->fullCData(oldp+63,((0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[1U] 
                                       >> 0x15U))),5);
    bufp->fullCData(oldp+64,((7U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[1U] 
                                    >> 0x12U))),3);
    bufp->fullSData(oldp+65,((0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[1U] 
                                        >> 6U))),12);
    bufp->fullIData(oldp+66,(((vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[1U] 
                               << 0x1aU) | (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[0U] 
                                            >> 6U))),32);
    bufp->fullCData(oldp+67,((7U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[0U] 
                                    >> 3U))),3);
    bufp->fullBit(oldp+68,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[0U] 
                                  >> 2U))));
    bufp->fullBit(oldp+69,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[0U] 
                                  >> 1U))));
    bufp->fullBit(oldp+70,((1U & vlSelf->auriga_harness__DOT__u_core__DOT__core_ctrl_mem[0U])));
    bufp->fullBit(oldp+71,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mul_div_req_o));
    bufp->fullCData(oldp+72,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mul_div_op_o),3);
    bufp->fullBit(oldp+73,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mul_div_valid_o));
    bufp->fullCData(oldp+74,((0x7fU & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q)),7);
    bufp->fullCData(oldp+75,((7U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_q 
                                    >> 0xcU))),3);
    bufp->fullCData(oldp+76,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mul_op),3);
    bufp->fullIData(oldp+77,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__imm_full),32);
    bufp->fullBit(oldp+78,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__is_mul_div));
    bufp->fullBit(oldp+79,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__is_mul));
    bufp->fullBit(oldp+80,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__is_div));
    bufp->fullIData(oldp+81,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__decode_immediate__Vstatic__imm),32);
    bufp->fullIData(oldp+82,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__unnamedblk1__DOT__i),32);
    bufp->fullIData(oldp+83,(((vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[3U] 
                               << 0x1cU) | (vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[2U] 
                                            >> 4U))),32);
    bufp->fullQData(oldp+84,((0x1ffffffffULL & (((QData)((IData)(
                                                                 vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[2U])) 
                                                 << 0x1dU) 
                                                | ((QData)((IData)(
                                                                   vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[1U])) 
                                                   >> 3U)))),33);
    bufp->fullBit(oldp+86,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[1U] 
                                  >> 2U))));
    bufp->fullBit(oldp+87,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[1U] 
                                  >> 1U))));
    bufp->fullBit(oldp+88,((1U & vlSelf->auriga_harness__DOT__u_core__DOT____Vcellout__u_core_execution__alu_result_o[1U])));
    bufp->fullIData(oldp+89,(((4U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_op_q))
                               ? ((2U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_op_q))
                                   ? ((1U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_op_q))
                                       ? ((0U == vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q)
                                           ? vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q
                                           : VL_MODDIV_III(32, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q))
                                       : ((0U == vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q)
                                           ? vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q
                                           : VL_MODDIVS_III(32, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q)))
                                   : ((1U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_op_q))
                                       ? ((0U == vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q)
                                           ? 0xffffffffU
                                           : VL_DIV_III(32, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q))
                                       : ((0U == vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q)
                                           ? 0xffffffffU
                                           : VL_DIVS_III(32, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q))))
                               : ((2U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_op_q))
                                   ? (IData)((vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_result_unsigned 
                                              >> 0x20U))
                                   : ((1U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_op_q))
                                       ? (IData)((VL_MULS_QQQ(64, 
                                                              VL_EXTENDS_QI(64,32, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q), 
                                                              VL_EXTENDS_QI(64,32, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q)) 
                                                  >> 0x20U))
                                       : (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_result_unsigned))))),32);
    bufp->fullBit(oldp+90,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__valid_q));
    bufp->fullIData(oldp+91,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q),32);
    bufp->fullIData(oldp+92,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q),32);
    bufp->fullCData(oldp+93,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_op_q),3);
    bufp->fullQData(oldp+94,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__mul_result_unsigned),64);
    bufp->fullQData(oldp+96,(VL_MULS_QQQ(64, VL_EXTENDS_QI(64,32, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q), 
                                         VL_EXTENDS_QI(64,32, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q))),64);
    bufp->fullIData(oldp+98,(((0U == vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q)
                               ? 0xffffffffU : VL_DIVS_III(32, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q))),32);
    bufp->fullIData(oldp+99,(((0U == vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q)
                               ? vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q
                               : VL_MODDIVS_III(32, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q))),32);
    bufp->fullBit(oldp+100,((0U == vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q)));
    bufp->fullIData(oldp+101,(((0U == vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q)
                                ? 0xffffffffU : VL_DIV_III(32, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q))),32);
    bufp->fullIData(oldp+102,(((0U == vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q)
                                ? vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q
                                : VL_MODDIV_III(32, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_a_q, vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__operand_b_q))),32);
    bufp->fullIData(oldp+103,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__program_counter_q),32);
    bufp->fullBit(oldp+104,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instr_req_q));
    bufp->fullCData(oldp+105,((0xffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__program_counter_q 
                                        >> 2U))),8);
    bufp->fullIData(oldp+106,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__unnamedblk1__DOT__i),32);
    bufp->fullIData(oldp+107,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_writeback__DOT__alu_result_q),32);
    bufp->fullIData(oldp+108,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_writeback__DOT__mem_read_data_q),32);
    bufp->fullIData(oldp+109,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_q),32);
    bufp->fullIData(oldp+110,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__misa_q),32);
    bufp->fullIData(oldp+111,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mie_q),32);
    bufp->fullIData(oldp+112,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mtvec_q),32);
    bufp->fullIData(oldp+113,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mscratch_q),32);
    bufp->fullIData(oldp+114,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mepc_q),32);
    bufp->fullIData(oldp+115,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mcause_q),32);
    bufp->fullIData(oldp+116,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mtval_q),32);
    bufp->fullIData(oldp+117,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mip_q),32);
    bufp->fullIData(oldp+118,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mip_d),32);
    bufp->fullQData(oldp+119,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mcycle_q),64);
    bufp->fullQData(oldp+121,((1ULL + vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mcycle_q)),64);
    bufp->fullQData(oldp+123,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__minstret_q),64);
    bufp->fullIData(oldp+125,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mhartid_q),32);
    bufp->fullIData(oldp+126,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sstatus_q),32);
    bufp->fullIData(oldp+127,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sie_q),32);
    bufp->fullIData(oldp+128,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__stvec_q),32);
    bufp->fullIData(oldp+129,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sscratch_q),32);
    bufp->fullIData(oldp+130,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sepc_q),32);
    bufp->fullIData(oldp+131,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__scause_q),32);
    bufp->fullIData(oldp+132,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__stval_q),32);
    bufp->fullIData(oldp+133,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sip_q),32);
    bufp->fullIData(oldp+134,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sip_d),32);
    bufp->fullIData(oldp+135,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__satp_q),32);
    bufp->fullIData(oldp+136,(vlSelf->auriga_harness__DOT__u_core__DOT__rs1_data),32);
    bufp->fullIData(oldp+137,(vlSelf->auriga_harness__DOT__u_core__DOT__rs2_data),32);
    bufp->fullIData(oldp+138,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__rs1_data),32);
    bufp->fullIData(oldp+139,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__rs2_data),32);
    bufp->fullBit(oldp+140,(vlSelf->auriga_harness__DOT__u_core__DOT__stall_comb));
    bufp->fullBit(oldp+141,(vlSelf->auriga_harness__DOT__u_core__DOT__stall_r));
    bufp->fullCData(oldp+142,(vlSelf->auriga_harness__DOT__u_core__DOT__forward_a),2);
    bufp->fullCData(oldp+143,(vlSelf->auriga_harness__DOT__u_core__DOT__forward_b),2);
    bufp->fullIData(oldp+144,(vlSelf->auriga_harness__DOT__u_core__DOT__forward_data_a),32);
    bufp->fullIData(oldp+145,(vlSelf->auriga_harness__DOT__u_core__DOT__forward_data_b),32);
    bufp->fullBit(oldp+146,(vlSelf->auriga_harness__DOT__u_core__DOT__csr_en));
    bufp->fullCData(oldp+147,((7U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                     >> 0x12U))),3);
    bufp->fullSData(oldp+148,((0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                         >> 6U))),12);
    bufp->fullIData(oldp+149,(vlSelf->auriga_harness__DOT__u_core__DOT__csr_rdata),32);
    bufp->fullBit(oldp+150,(vlSelf->auriga_harness__DOT__u_core__DOT__csr_valid));
    bufp->fullBit(oldp+151,(vlSelf->auriga_harness__DOT__u_core__DOT__exception));
    bufp->fullCData(oldp+152,(vlSelf->auriga_harness__DOT__u_core__DOT__exc_cause),5);
    bufp->fullBit(oldp+153,(vlSelf->auriga_harness__DOT__u_core__DOT__mret));
    bufp->fullBit(oldp+154,(vlSelf->auriga_harness__DOT__u_core__DOT__sret));
    bufp->fullCData(oldp+155,((vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] 
                               >> 0x1bU)),5);
    bufp->fullBit(oldp+156,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] 
                                   >> 0x1aU))));
    bufp->fullCData(oldp+157,((0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] 
                                        >> 0x15U))),5);
    bufp->fullBit(oldp+158,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] 
                                   >> 0x14U))));
    bufp->fullCData(oldp+159,((0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] 
                                        >> 0xfU))),5);
    bufp->fullBit(oldp+160,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] 
                                   >> 0xeU))));
    bufp->fullCData(oldp+161,((7U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] 
                                     >> 0xbU))),3);
    bufp->fullBit(oldp+162,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] 
                                   >> 0xaU))));
    bufp->fullBit(oldp+163,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] 
                                   >> 9U))));
    bufp->fullCData(oldp+164,((7U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] 
                                     >> 6U))),3);
    bufp->fullBit(oldp+165,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] 
                                   >> 5U))));
    bufp->fullBit(oldp+166,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] 
                                   >> 4U))));
    bufp->fullBit(oldp+167,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U] 
                                   >> 3U))));
    bufp->fullCData(oldp+168,((7U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[2U])),3);
    bufp->fullBit(oldp+169,((vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                             >> 0x1fU)));
    bufp->fullCData(oldp+170,((3U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                     >> 0x1dU))),2);
    bufp->fullCData(oldp+171,((3U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                     >> 0x1bU))),2);
    bufp->fullBit(oldp+172,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                   >> 0x1aU))));
    bufp->fullCData(oldp+173,((0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                        >> 0x15U))),5);
    bufp->fullIData(oldp+174,(((vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                << 0x1aU) | (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[0U] 
                                             >> 6U))),32);
    bufp->fullCData(oldp+175,((7U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[0U] 
                                     >> 3U))),3);
    bufp->fullBit(oldp+176,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[0U] 
                                   >> 2U))));
    bufp->fullBit(oldp+177,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[0U] 
                                   >> 1U))));
    bufp->fullBit(oldp+178,((1U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[0U])));
    bufp->fullCData(oldp+179,((vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[2U] 
                               >> 0x1bU)),5);
    bufp->fullBit(oldp+180,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[2U] 
                                   >> 0x1aU))));
    bufp->fullCData(oldp+181,((0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[2U] 
                                        >> 0x15U))),5);
    bufp->fullBit(oldp+182,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[2U] 
                                   >> 0x14U))));
    bufp->fullCData(oldp+183,((0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[2U] 
                                        >> 0xfU))),5);
    bufp->fullBit(oldp+184,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[2U] 
                                   >> 0xeU))));
    bufp->fullCData(oldp+185,((7U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[2U] 
                                     >> 0xbU))),3);
    bufp->fullBit(oldp+186,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[2U] 
                                   >> 0xaU))));
    bufp->fullBit(oldp+187,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[2U] 
                                   >> 9U))));
    bufp->fullCData(oldp+188,((7U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[2U] 
                                     >> 6U))),3);
    bufp->fullBit(oldp+189,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[2U] 
                                   >> 5U))));
    bufp->fullBit(oldp+190,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[2U] 
                                   >> 4U))));
    bufp->fullBit(oldp+191,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[2U] 
                                   >> 3U))));
    bufp->fullCData(oldp+192,((7U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[2U])),3);
    bufp->fullBit(oldp+193,((vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[1U] 
                             >> 0x1fU)));
    bufp->fullCData(oldp+194,((3U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[1U] 
                                     >> 0x1dU))),2);
    bufp->fullCData(oldp+195,((3U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[1U] 
                                     >> 0x1bU))),2);
    bufp->fullBit(oldp+196,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[1U] 
                                   >> 0x1aU))));
    bufp->fullCData(oldp+197,((0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[1U] 
                                        >> 0x15U))),5);
    bufp->fullCData(oldp+198,((7U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[1U] 
                                     >> 0x12U))),3);
    bufp->fullSData(oldp+199,((0xfffU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[1U] 
                                         >> 6U))),12);
    bufp->fullIData(oldp+200,(((vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[1U] 
                                << 0x1aU) | (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                                             >> 6U))),32);
    bufp->fullCData(oldp+201,((7U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                                     >> 3U))),3);
    bufp->fullBit(oldp+202,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                                   >> 2U))));
    bufp->fullBit(oldp+203,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U] 
                                   >> 1U))));
    bufp->fullBit(oldp+204,((1U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_d[0U])));
    bufp->fullCData(oldp+205,((7U & ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__alu_ctrl) 
                                     >> 2U))),3);
    bufp->fullBit(oldp+206,((1U & ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__alu_ctrl) 
                                   >> 1U))));
    bufp->fullBit(oldp+207,((1U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__alu_ctrl))));
    bufp->fullCData(oldp+208,((7U & ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mem_ctrl) 
                                     >> 3U))),3);
    bufp->fullBit(oldp+209,((1U & ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mem_ctrl) 
                                   >> 2U))));
    bufp->fullBit(oldp+210,((1U & ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mem_ctrl) 
                                   >> 1U))));
    bufp->fullBit(oldp+211,((1U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__mem_ctrl))));
    bufp->fullCData(oldp+212,((7U & ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__branch_ctrl) 
                                     >> 1U))),3);
    bufp->fullBit(oldp+213,((1U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__branch_ctrl))));
    bufp->fullCData(oldp+214,((3U & ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl) 
                                     >> 8U))),2);
    bufp->fullCData(oldp+215,((3U & ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl) 
                                     >> 6U))),2);
    bufp->fullBit(oldp+216,((1U & ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl) 
                                   >> 5U))));
    bufp->fullCData(oldp+217,((0x1fU & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__operand_ctrl))),5);
    bufp->fullCData(oldp+218,((0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__regfile_addr 
                                        >> 0xdU))),5);
    bufp->fullBit(oldp+219,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__regfile_addr 
                                   >> 0xcU))));
    bufp->fullCData(oldp+220,((0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__regfile_addr 
                                        >> 7U))),5);
    bufp->fullBit(oldp+221,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__regfile_addr 
                                   >> 6U))));
    bufp->fullCData(oldp+222,((0x1fU & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__regfile_addr 
                                        >> 1U))),5);
    bufp->fullBit(oldp+223,((1U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__regfile_addr)));
    bufp->fullIData(oldp+224,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[0]),32);
    bufp->fullIData(oldp+225,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[1]),32);
    bufp->fullIData(oldp+226,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[2]),32);
    bufp->fullIData(oldp+227,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[3]),32);
    bufp->fullIData(oldp+228,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[4]),32);
    bufp->fullIData(oldp+229,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[5]),32);
    bufp->fullIData(oldp+230,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[6]),32);
    bufp->fullIData(oldp+231,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[7]),32);
    bufp->fullIData(oldp+232,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[8]),32);
    bufp->fullIData(oldp+233,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[9]),32);
    bufp->fullIData(oldp+234,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[10]),32);
    bufp->fullIData(oldp+235,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[11]),32);
    bufp->fullIData(oldp+236,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[12]),32);
    bufp->fullIData(oldp+237,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[13]),32);
    bufp->fullIData(oldp+238,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[14]),32);
    bufp->fullIData(oldp+239,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[15]),32);
    bufp->fullIData(oldp+240,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[16]),32);
    bufp->fullIData(oldp+241,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[17]),32);
    bufp->fullIData(oldp+242,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[18]),32);
    bufp->fullIData(oldp+243,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[19]),32);
    bufp->fullIData(oldp+244,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[20]),32);
    bufp->fullIData(oldp+245,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[21]),32);
    bufp->fullIData(oldp+246,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[22]),32);
    bufp->fullIData(oldp+247,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[23]),32);
    bufp->fullIData(oldp+248,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[24]),32);
    bufp->fullIData(oldp+249,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[25]),32);
    bufp->fullIData(oldp+250,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[26]),32);
    bufp->fullIData(oldp+251,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[27]),32);
    bufp->fullIData(oldp+252,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[28]),32);
    bufp->fullIData(oldp+253,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[29]),32);
    bufp->fullIData(oldp+254,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[30]),32);
    bufp->fullIData(oldp+255,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__u_core_regfile__DOT__regfile[31]),32);
    bufp->fullIData(oldp+256,(((vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__alu_result_d[3U] 
                                << 0x1cU) | (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__alu_result_d[2U] 
                                             >> 4U))),32);
    bufp->fullQData(oldp+257,((0x1ffffffffULL & (((QData)((IData)(
                                                                  vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__alu_result_d[2U])) 
                                                  << 0x1dU) 
                                                 | ((QData)((IData)(
                                                                    vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__alu_result_d[1U])) 
                                                    >> 3U)))),33);
    bufp->fullBit(oldp+259,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__alu_result_d[1U] 
                                   >> 2U))));
    bufp->fullBit(oldp+260,((1U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__alu_result_d[1U] 
                                   >> 1U))));
    bufp->fullBit(oldp+261,((1U & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__alu_result_d[1U])));
    bufp->fullIData(oldp+262,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__alu_result_d[0U]),32);
    bufp->fullBit(oldp+263,((0U != (7U & (vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U] 
                                          >> 0x12U)))));
    bufp->fullBit(oldp+264,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__is_ecall));
    bufp->fullBit(oldp+265,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__is_ebreak));
    bufp->fullBit(oldp+266,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__is_mret));
    bufp->fullBit(oldp+267,((IData)((0x4080U == (0x1fffc0U 
                                                 & vlSelf->auriga_harness__DOT__u_core__DOT__u_core_decoder__DOT__core_ctrl_q[1U])))));
    bufp->fullIData(oldp+268,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_alu__DOT__alu_out),32);
    bufp->fullQData(oldp+269,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_alu__DOT__adder_result),33);
    bufp->fullBit(oldp+271,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_alu__DOT__branch_taken));
    bufp->fullBit(oldp+272,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT____Vcellinp__u_mul_div_unit__valid_i));
    bufp->fullIData(oldp+273,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[0]),32);
    bufp->fullIData(oldp+274,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[1]),32);
    bufp->fullIData(oldp+275,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[2]),32);
    bufp->fullIData(oldp+276,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[3]),32);
    bufp->fullIData(oldp+277,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[4]),32);
    bufp->fullIData(oldp+278,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[5]),32);
    bufp->fullIData(oldp+279,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[6]),32);
    bufp->fullIData(oldp+280,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[7]),32);
    bufp->fullIData(oldp+281,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[8]),32);
    bufp->fullIData(oldp+282,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[9]),32);
    bufp->fullIData(oldp+283,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[10]),32);
    bufp->fullIData(oldp+284,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[11]),32);
    bufp->fullIData(oldp+285,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[12]),32);
    bufp->fullIData(oldp+286,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[13]),32);
    bufp->fullIData(oldp+287,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[14]),32);
    bufp->fullIData(oldp+288,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[15]),32);
    bufp->fullIData(oldp+289,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[16]),32);
    bufp->fullIData(oldp+290,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[17]),32);
    bufp->fullIData(oldp+291,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[18]),32);
    bufp->fullIData(oldp+292,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[19]),32);
    bufp->fullIData(oldp+293,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[20]),32);
    bufp->fullIData(oldp+294,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[21]),32);
    bufp->fullIData(oldp+295,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[22]),32);
    bufp->fullIData(oldp+296,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[23]),32);
    bufp->fullIData(oldp+297,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[24]),32);
    bufp->fullIData(oldp+298,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[25]),32);
    bufp->fullIData(oldp+299,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[26]),32);
    bufp->fullIData(oldp+300,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[27]),32);
    bufp->fullIData(oldp+301,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[28]),32);
    bufp->fullIData(oldp+302,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[29]),32);
    bufp->fullIData(oldp+303,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[30]),32);
    bufp->fullIData(oldp+304,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_regfile__DOT__regfile[31]),32);
    bufp->fullIData(oldp+305,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mstatus_d),32);
    bufp->fullIData(oldp+306,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__misa_d),32);
    bufp->fullIData(oldp+307,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mie_d),32);
    bufp->fullIData(oldp+308,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mtvec_d),32);
    bufp->fullIData(oldp+309,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mscratch_d),32);
    bufp->fullIData(oldp+310,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mepc_d),32);
    bufp->fullIData(oldp+311,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mcause_d),32);
    bufp->fullIData(oldp+312,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__mtval_d),32);
    bufp->fullIData(oldp+313,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sstatus_d),32);
    bufp->fullIData(oldp+314,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sie_d),32);
    bufp->fullIData(oldp+315,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__stvec_d),32);
    bufp->fullIData(oldp+316,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sscratch_d),32);
    bufp->fullIData(oldp+317,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__sepc_d),32);
    bufp->fullIData(oldp+318,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__scause_d),32);
    bufp->fullIData(oldp+319,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__stval_d),32);
    bufp->fullIData(oldp+320,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__satp_d),32);
    bufp->fullCData(oldp+321,(vlSelf->auriga_harness__DOT__u_core__DOT__u_csr_unit__DOT__priv_level_d),2);
    bufp->fullBit(oldp+322,(vlSelf->auriga_harness__DOT__u_core__DOT__u_hazard_detection__DOT__hazard_exe));
    bufp->fullIData(oldp+323,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__program_counter_d),32);
    bufp->fullIData(oldp+324,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instruction_d),32);
    bufp->fullBit(oldp+325,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instr_req_d));
    bufp->fullBit(oldp+326,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__instr_valid_d));
    bufp->fullBit(oldp+327,((1U & ((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__u_BranchPredictionUnit__DOT__state) 
                                   >> 1U))));
    bufp->fullCData(oldp+328,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__u_BranchPredictionUnit__DOT__state),2);
    bufp->fullIData(oldp+329,(vlSelf->auriga_harness__DOT__u_core__DOT__operands_dec[2U]),32);
    bufp->fullIData(oldp+330,(vlSelf->auriga_harness__DOT__u_core__DOT__operands_dec[1U]),32);
    bufp->fullIData(oldp+331,(vlSelf->auriga_harness__DOT__u_core__DOT__operands_dec[0U]),32);
    bufp->fullBit(oldp+332,(vlSelf->clk_i));
    bufp->fullBit(oldp+333,(vlSelf->arst_ni));
    bufp->fullBit(oldp+334,(vlSelf->inst_req_o));
    bufp->fullBit(oldp+335,(vlSelf->inst_grnt_i));
    bufp->fullIData(oldp+336,(vlSelf->inst_addr_o),32);
    bufp->fullIData(oldp+337,(vlSelf->inst_data_i),32);
    bufp->fullBit(oldp+338,(vlSelf->inst_valid_i));
    bufp->fullBit(oldp+339,(vlSelf->data_mem_req_o));
    bufp->fullBit(oldp+340,(vlSelf->data_mem_grnt_i));
    bufp->fullIData(oldp+341,(vlSelf->data_mem_addr_o),32);
    bufp->fullIData(oldp+342,(vlSelf->data_mem_rdata_i),32);
    bufp->fullIData(oldp+343,(vlSelf->data_mem_wdata_o),32);
    bufp->fullBit(oldp+344,(vlSelf->data_mem_valid_o));
    bufp->fullBit(oldp+345,(vlSelf->data_mem_ren_o));
    bufp->fullBit(oldp+346,(vlSelf->data_mem_wen_o));
    bufp->fullBit(oldp+347,(((IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT____Vcellinp__u_mul_div_unit__valid_i) 
                             | (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_execution__DOT__u_mul_div_unit__DOT__valid_q))));
    bufp->fullIData(oldp+348,(((2U & (IData)(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__u_BranchPredictionUnit__DOT__state))
                                ? 0U : ((IData)(4U) 
                                        + vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__program_counter_q))),32);
    bufp->fullIData(oldp+349,(vlSelf->auriga_harness__DOT__u_core__DOT__u_core_fetch__DOT__u_BranchPredictionUnit__DOT__unnamedblk1__DOT__i),32);
}
