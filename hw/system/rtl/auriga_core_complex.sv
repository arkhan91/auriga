// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Core complex: the RISC-V core, its TileLink bridge, the optional data cache,
// and the JTAG debug transport. It presents two TileLink hosts (instruction
// fetch and data) and takes the machine interrupt lines.
//
//   clk_i                    system clock; the only functional clock
//   core_reset_ni_i          resets the core and the data cache (software-resettable); the
//                            TileLink bridge is flushed by it instead and follows the system reset
//   system_reset_ni_i        resets the JTAG debug logic with the rest of the system
//   jtag_*                   JTAG pins; TCK is a separate asynchronous domain handled
//                            inside auriga_jtag_debug
//
// With ENABLE_DCACHE set, data accesses go through tlul_cache instead of the
// bridge's data port; the cache is not coherent with DMA (see the SoC guide).
//
// The CORE_* parameters are the core's configuration (see hw/core/doc/riscv_spec.md):
// CORE_PROFILE picks a preset and every other CORE_* knob overrides it when it is not -1.
//
// Debug: the JTAG debug module halts, resumes and single-steps the core, reads and
// writes its registers and CSRs, and (ENABLE_DEBUG_SBA) reaches the whole address map
// through a third TileLink host, sba_tl_*. ENABLE_TRACE adds the core's retirement
// trace port, which the debug monitor can keep as a history.
module auriga_core_complex #(
    parameter bit ENABLE_DCACHE = 1'b0,
    parameter bit ENABLE_DEBUG_SBA = 1'b1,
    parameter logic [3:0] DEBUG_SBA_SOURCE_ID = 4'd3,
    parameter bit ENABLE_TRACE = 1'b0,
    parameter int unsigned DCACHE_SIZE_BYTES = 256,
    parameter int unsigned DCACHE_LINE_WORDS = 4,
    parameter int          CORE_PROFILE        = core_pkg::PROFILE_PERFORMANCE,
    parameter int          CORE_RV32E_EN       = 0,
    parameter int          CORE_ZICSR_EN       = -1,
    parameter int          CORE_ZICNTR_EN      = -1,
    parameter int          CORE_IRQ_EN         = -1,
    parameter int          CORE_M_LEVEL        = -1,
    parameter int          CORE_MULDIV_STYLE   = -1,
    parameter int          CORE_XAURIGA_EN     = -1,
    parameter int          CORE_HPM_COUNTERS   = -1,
    parameter int          CORE_REGFILE_RESET  = -1,
    parameter logic [31:0] CORE_TRAP_ADDR      = 32'h0000_0000,
    parameter logic [31:0] CORE_BOOT_ADDR      = 32'h0000_0000,
    parameter logic [31:0] CORE_HART_ID        = 32'h0000_0000
) (
    input  logic              clk_i,
    input  logic              core_reset_ni_i,
    input  logic              system_reset_ni_i,
    input  logic              jtag_tck_i,
    input  logic              jtag_tms_i,
    input  logic              jtag_tdi_i,
    input  logic              jtag_trst_ni,
    output logic              jtag_tdo_o,
    output logic              jtag_tdo_oe_o,
    output logic              debug_halted_o,
    input  logic              irq_external_i,
    input  logic              irq_timer_i,
    input  logic              irq_software_i,
    output logic              instruction_access_error_o,
    output logic              data_access_error_o,
    output tlul_pkg::tl_h2d_t inst_tl_o,
    input  tlul_pkg::tl_d2h_t inst_tl_i,
    output tlul_pkg::tl_h2d_t data_tl_o,
    input  tlul_pkg::tl_d2h_t data_tl_i,
    output tlul_pkg::tl_h2d_t sba_tl_o,
    input  tlul_pkg::tl_d2h_t sba_tl_i,
    output core_pkg::trace_t  trace_o
);
    logic        inst_req;
    logic        inst_grant;
    logic [31:0] inst_addr;
    logic [31:0] inst_data;
    logic        inst_valid;
    logic        inst_error;
    logic        inst_tl_busy;

    logic        data_req;
    logic        data_grant;
    logic [31:0] data_addr;
    logic [31:0] data_rdata;
    logic [31:0] data_wdata;
    logic [3:0]  data_wstrb;
    logic        data_valid;
    logic        data_read;
    logic        data_write;
    logic        data_error;

    logic        debug_halt_req;
    logic        debug_resume;
    logic [31:0] debug_resume_pc;
    logic        debug_gpr_we;
    logic [4:0]  debug_gpr_addr;
    logic [31:0] debug_gpr_wdata;
    logic [31:0] debug_gpr_rdata;
    logic [31:0] debug_pc;
    logic        debug_step;
    logic        debug_ebreakm;
    logic        debug_csr_req;
    logic        debug_csr_we;
    logic [11:0] debug_csr_addr;
    logic [31:0] debug_csr_wdata;
    logic [31:0] debug_csr_rdata;
    logic        debug_csr_exists;

    core #(
        .PROFILE(CORE_PROFILE),
        .RV32E_EN(CORE_RV32E_EN),
        .ZICSR_EN(CORE_ZICSR_EN),
        .ZICNTR_EN(CORE_ZICNTR_EN),
        .IRQ_EN(CORE_IRQ_EN),
        .M_LEVEL(CORE_M_LEVEL),
        .MULDIV_STYLE(CORE_MULDIV_STYLE),
        .XAURIGA_EN(CORE_XAURIGA_EN),
        .HPM_COUNTERS(CORE_HPM_COUNTERS),
        .REGFILE_RESET(CORE_REGFILE_RESET),
        .TRAP_ADDR(CORE_TRAP_ADDR),
        .BOOT_ADDR(CORE_BOOT_ADDR),
        .HART_ID(CORE_HART_ID),
        .TRACE_EN(ENABLE_TRACE)
    ) u_core (
        .clk_i(clk_i),
        .arst_ni(core_reset_ni_i),
        .debug_halt_req_i(debug_halt_req),
        .debug_resume_i(debug_resume),
        .debug_resume_pc_i(debug_resume_pc),
        .debug_step_i(debug_step),
        .debug_ebreakm_i(debug_ebreakm),
        .debug_fetch_busy_i(inst_tl_busy),
        .debug_halted_o(debug_halted_o),
        .debug_pc_o(debug_pc),
        .debug_gpr_we_i(debug_gpr_we),
        .debug_gpr_addr_i(debug_gpr_addr),
        .debug_gpr_wdata_i(debug_gpr_wdata),
        .debug_gpr_rdata_o(debug_gpr_rdata),
        .debug_csr_req_i(debug_csr_req),
        .debug_csr_we_i(debug_csr_we),
        .debug_csr_addr_i(debug_csr_addr),
        .debug_csr_wdata_i(debug_csr_wdata),
        .debug_csr_rdata_o(debug_csr_rdata),
        .debug_csr_exists_o(debug_csr_exists),
        .irq_external_i(irq_external_i),
        .irq_timer_i(irq_timer_i),
        .irq_software_i(irq_software_i),
        .inst_req_o(inst_req),
        .inst_grnt_i(inst_grant),
        .inst_addr_o(inst_addr),
        .inst_data_i(inst_data),
        .inst_valid_i(inst_valid),
        .data_mem_req_o(data_req),
        .data_mem_grnt_i(data_grant),
        .data_mem_addr_o(data_addr),
        .data_mem_rdata_i(data_rdata),
        .data_mem_wdata_o(data_wdata),
        .data_mem_wstrb_o(data_wstrb),
        .data_mem_valid_o(data_valid),
        .data_mem_ren_o(data_read),
        .data_mem_wen_o(data_write),
        .trace_o(trace_o)
    );

    auriga_jtag_debug #(
        .ENABLE_SBA(ENABLE_DEBUG_SBA),
        .SBA_SOURCE_ID(DEBUG_SBA_SOURCE_ID)
    ) u_jtag_debug (
        .clk_i(clk_i),
        .arst_ni(system_reset_ni_i),
        .jtag_tck_i(jtag_tck_i),
        .jtag_tms_i(jtag_tms_i),
        .jtag_tdi_i(jtag_tdi_i),
        .jtag_trst_ni(jtag_trst_ni),
        .jtag_tdo_o(jtag_tdo_o),
        .jtag_tdo_oe_o(jtag_tdo_oe_o),
        .hart_halted_i(debug_halted_o),
        .hart_pc_i(debug_pc),
        .hart_halt_req_o(debug_halt_req),
        .hart_resume_o(debug_resume),
        .hart_resume_pc_o(debug_resume_pc),
        .hart_step_o(debug_step),
        .hart_ebreakm_o(debug_ebreakm),
        .hart_gpr_we_o(debug_gpr_we),
        .hart_gpr_addr_o(debug_gpr_addr),
        .hart_gpr_wdata_o(debug_gpr_wdata),
        .hart_gpr_rdata_i(debug_gpr_rdata),
        .hart_csr_req_o(debug_csr_req),
        .hart_csr_we_o(debug_csr_we),
        .hart_csr_addr_o(debug_csr_addr),
        .hart_csr_wdata_o(debug_csr_wdata),
        .hart_csr_rdata_i(debug_csr_rdata),
        .hart_csr_exists_i(debug_csr_exists),
        .sba_tl_o(sba_tl_o),
        .sba_tl_i(sba_tl_i)
    );

    // The bridge always carries instruction fetch. Its data port carries the
    // core's data accesses unless the cache sits in between.
    tlul_pkg::tl_h2d_t bridge_data_tl;
    tlul_pkg::tl_d2h_t bridge_data_tl_i;
    logic              bridge_data_req;
    logic              bridge_data_grant;
    logic [31:0]       bridge_data_rdata;
    logic              bridge_data_error;

    // The bridge follows the system reset, not the core reset: a request it has issued is
    // completed by the fabric even if the core is reset meanwhile (see tlul_core_bridge).
    tlul_core_bridge u_core_bridge (
        .clk_i(clk_i),
        .arst_ni(system_reset_ni_i),
        .flush_i(!core_reset_ni_i),
        .inst_req_i(core_reset_ni_i && inst_req),
        .inst_addr_i(inst_addr),
        .inst_busy_o(inst_tl_busy),
        .inst_grant_o(inst_grant),
        .inst_data_o(inst_data),
        .inst_valid_o(inst_valid),
        .inst_error_o(inst_error),
        .inst_tl_o(inst_tl_o),
        .inst_tl_i(inst_tl_i),
        .data_req_i(core_reset_ni_i && bridge_data_req),
        .data_addr_i(data_addr),
        .data_wdata_i(data_wdata),
        .data_wstrb_i(data_wstrb),
        .data_read_i(data_read),
        .data_write_i(data_write),
        .data_grant_o(bridge_data_grant),
        .data_rdata_o(bridge_data_rdata),
        .data_error_o(bridge_data_error),
        .data_tl_o(bridge_data_tl),
        .data_tl_i(bridge_data_tl_i)
    );

    generate
        if (ENABLE_DCACHE) begin : gen_dcache
            logic        cache_ready;
            logic        cache_error;
            logic [31:0] cache_rdata;

            tlul_cache #(
                .CACHE_SIZE_BYTES(DCACHE_SIZE_BYTES),
                .LINE_WORDS(DCACHE_LINE_WORDS)
            ) u_dcache (
                .clk_i(clk_i),
                .arst_ni(core_reset_ni_i),
                .core_req_i(core_reset_ni_i && data_req),
                .core_we_i(data_write),
                .core_addr_i(data_addr),
                .core_wdata_i(data_wdata),
                .core_byte_en_i(data_wstrb),
                .core_ready_o(cache_ready),
                .core_error_o(cache_error),
                .core_rdata_o(cache_rdata),
                .tl_o(data_tl_o),
                .tl_i(data_tl_i)
            );
            assign bridge_data_req = 1'b0;
            assign bridge_data_tl_i = '0;
            assign data_grant = cache_ready;
            assign data_rdata = cache_rdata;
            assign data_error = cache_error;
        end else begin : gen_no_dcache
            assign bridge_data_req = data_req;
            assign bridge_data_tl_i = data_tl_i;
            assign data_tl_o = bridge_data_tl;
            assign data_grant = bridge_data_grant;
            assign data_rdata = bridge_data_rdata;
            assign data_error = bridge_data_error;
        end
    endgenerate

    assign instruction_access_error_o = inst_error;
    assign data_access_error_o = data_error;
endmodule : auriga_core_complex
