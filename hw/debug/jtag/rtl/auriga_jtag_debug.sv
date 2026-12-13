// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
module auriga_jtag_debug #(
    parameter logic [31:0] IDCODE = 32'h10E3_1913
) (
    input  logic        clk_i,
    input  logic        arst_ni,
    input  logic        jtag_tck_i,
    input  logic        jtag_tms_i,
    input  logic        jtag_tdi_i,
    input  logic        jtag_trst_ni,
    output logic        jtag_tdo_o,
    output logic        jtag_tdo_oe_o,
    input  logic        hart_halted_i,
    input  logic [31:0] hart_pc_i,
    output logic        hart_halt_req_o,
    output logic        hart_resume_o,
    output logic [31:0] hart_resume_pc_o,
    output logic        hart_gpr_we_o,
    output logic [4:0]  hart_gpr_addr_o,
    output logic [31:0] hart_gpr_wdata_o,
    input  logic [31:0] hart_gpr_rdata_i
);
    logic dmi_req;
    logic [6:0] dmi_addr;
    logic [1:0] dmi_op;
    logic [31:0] dmi_data;
    logic dmi_resp_valid;
    logic [1:0] dmi_resp_op;
    logic [31:0] dmi_resp_data;

    riscv_debug_tap #(.IDCODE(IDCODE)) u_riscv_debug_tap (
        .tck_i(jtag_tck_i),
        .tms_i(jtag_tms_i),
        .tdi_i(jtag_tdi_i),
        .trst_ni(jtag_trst_ni),
        .tdo_o(jtag_tdo_o),
        .tdo_oe_o(jtag_tdo_oe_o),
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .dmi_req_o(dmi_req),
        .dmi_addr_o(dmi_addr),
        .dmi_op_o(dmi_op),
        .dmi_data_o(dmi_data),
        .dmi_resp_valid_i(dmi_resp_valid),
        .dmi_resp_op_i(dmi_resp_op),
        .dmi_resp_data_i(dmi_resp_data)
    );

    riscv_debug_module u_riscv_debug_module (
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .dmi_req_i(dmi_req),
        .dmi_addr_i(dmi_addr),
        .dmi_op_i(dmi_op),
        .dmi_data_i(dmi_data),
        .dmi_resp_valid_o(dmi_resp_valid),
        .dmi_resp_op_o(dmi_resp_op),
        .dmi_resp_data_o(dmi_resp_data),
        .hart_halted_i(hart_halted_i),
        .hart_pc_i(hart_pc_i),
        .hart_halt_req_o(hart_halt_req_o),
        .hart_resume_o(hart_resume_o),
        .hart_resume_pc_o(hart_resume_pc_o),
        .hart_gpr_we_o(hart_gpr_we_o),
        .hart_gpr_addr_o(hart_gpr_addr_o),
        .hart_gpr_wdata_o(hart_gpr_wdata_o),
        .hart_gpr_rdata_i(hart_gpr_rdata_i)
    );
endmodule
