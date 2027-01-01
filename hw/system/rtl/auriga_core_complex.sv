// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Core complex: the RISC-V core, its TileLink bridge, optional core-local memories (an
// instruction TCM, a data TCM and a data cache), and the JTAG debug transport. It presents
// two TileLink hosts (instruction fetch and data) and takes the machine interrupt lines.
//
//   clk_i                    root clock, always on: bridge, TCMs, data cache, debug logic
//   core_clk_i               the core's clock: clk_i, stopped while the core sleeps
//   core_reset_ni_i          resets the core, the TCMs' control state and the data cache
//                            (software-resettable); the TileLink bridge is flushed by it
//                            instead and follows the system reset
//   system_reset_ni_i        resets the JTAG debug logic with the rest of the system
//   core_isolate_i           a core reset is coming: no new data cache or TCM debug request
//   core_bus_busy_o          such a request is still outstanding; the reset must wait
//   core_sleep_o             the core is asleep in WFI and core_clk_i may stop
//   jtag_*                   JTAG pins; TCK is a separate asynchronous domain handled
//                            inside auriga_jtag_debug
//
// Where an access goes (decided by its address, per port):
//
//                       instruction fetch              load / store
//   in the ITCM window  ITCM, no bus (1 word/cycle)    ITCM (loads 1 wait cycle)
//   in the DTCM window  bus (not executable)           DTCM (loads 1 wait cycle)
//   anywhere else       bridge -> crossbar             data cache (if enabled) or bridge
//
// The TCMs are private to the core: the crossbar does not see them, so DMA cannot reach them\n// (the core loads them with ordinary stores). The JTAG system bus access can: requests in a\n// TCM window go to its debug port instead of out through sba_tl_*. Their contents survive a\n// core reset. With ENABLE_DCACHE set, data accesses outside the TCMs go
// through tlul_cache instead of the bridge's data port; the cache is not coherent with
// DMA (see the SoC guide).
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
    // Core-local tightly coupled memories (0 words = not present). Each is a power of two
    // number of 32-bit words at a base address aligned to its size. See auriga_core_tcm.
    parameter int unsigned ITCM_WORDS = 0,
    parameter logic [31:0] ITCM_BASE = 32'h1000_0000,
    parameter string       ITCM_INIT_FILE = "",
    parameter int unsigned DTCM_WORDS = 0,
    parameter logic [31:0] DTCM_BASE = 32'h1001_0000,
    parameter string       DTCM_INIT_FILE = "",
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
    parameter int          CORE_BTB_ENTRIES    = -1,
    parameter logic [31:0] CORE_TRAP_ADDR      = 32'h0000_0000,
    parameter logic [31:0] CORE_BOOT_ADDR      = 32'h0000_0000,
    parameter logic [31:0] CORE_HART_ID        = 32'h0000_0000
) (
    input  logic              clk_i,
    input  logic              core_clk_i,
    input  logic              core_reset_ni_i,
    input  logic              system_reset_ni_i,
    input  logic              core_isolate_i,
    output logic              core_sleep_o,
    output logic              core_bus_busy_o,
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

    // The debugger's system bus access host: requests for a core-local TCM go to its debug port,
    // everything else leaves through sba_tl_*.
    tlul_pkg::tl_h2d_t sba_req;
    tlul_pkg::tl_d2h_t sba_rsp;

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
        .BTB_ENTRIES(CORE_BTB_ENTRIES),
        .TRAP_ADDR(CORE_TRAP_ADDR),
        .BOOT_ADDR(CORE_BOOT_ADDR),
        .HART_ID(CORE_HART_ID),
        .TRACE_EN(ENABLE_TRACE)
    ) u_core (
        .clk_i(core_clk_i),
        .arst_ni(core_reset_ni_i),
        .sleep_o(core_sleep_o),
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
        .sba_tl_o(sba_req),
        .sba_tl_i(sba_rsp)
    );

    // ------------------------------------------------------------------
    // Core-local memories (see auriga_core_tcm): answered inside the core complex, so a hit
    // never reaches the bridge, the data cache or the crossbar.
    // ------------------------------------------------------------------
    logic        itcm_i_hit;
    logic        itcm_i_grant;
    logic [31:0] itcm_i_rdata;
    logic        itcm_d_hit;
    logic        itcm_d_grant;
    logic [31:0] itcm_d_rdata;
    logic        dtcm_d_hit;
    logic        dtcm_d_grant;
    logic [31:0] dtcm_d_rdata;
    tlul_pkg::tl_h2d_t itcm_dbg_h;
    tlul_pkg::tl_d2h_t itcm_dbg_d;
    logic              itcm_dbg_hit;
    tlul_pkg::tl_h2d_t dtcm_dbg_h;
    tlul_pkg::tl_d2h_t dtcm_dbg_d;
    logic              dtcm_dbg_hit;

    initial begin
        if (ITCM_WORDS != 0 && DTCM_WORDS != 0 &&
            64'(ITCM_BASE) < 64'(DTCM_BASE) + 64'(DTCM_WORDS) * 4 &&
            64'(DTCM_BASE) < 64'(ITCM_BASE) + 64'(ITCM_WORDS) * 4)
            $fatal(1, "auriga_core_complex: the ITCM and DTCM windows overlap");
    end

    generate
        if (ITCM_WORDS != 0) begin : gen_itcm
            auriga_core_tcm #(
                .WORDS(ITCM_WORDS),
                .BASE_ADDR(ITCM_BASE),
                .ENABLE_IPORT(1'b1),
                .INIT_FILE(ITCM_INIT_FILE)
            ) u_itcm (
                .clk_i(clk_i),
                .arst_ni(core_reset_ni_i),
                .i_req_i(core_reset_ni_i && inst_req),
                .i_addr_i(inst_addr),
                .i_hit_o(itcm_i_hit),
                .i_grant_o(itcm_i_grant),
                .i_rdata_o(itcm_i_rdata),
                .d_req_i(core_reset_ni_i && data_req),
                .d_addr_i(data_addr),
                .d_write_i(data_write),
                .d_wdata_i(data_wdata),
                .d_wstrb_i(data_wstrb),
                .d_hit_o(itcm_d_hit),
                .d_grant_o(itcm_d_grant),
                .d_rdata_o(itcm_d_rdata),
                .dbg_host_i(itcm_dbg_h),
                .dbg_device_o(itcm_dbg_d),
                .dbg_hit_o(itcm_dbg_hit)
            );
        end else begin : gen_no_itcm
            assign itcm_i_hit = 1'b0;
            assign itcm_i_grant = 1'b0;
            assign itcm_i_rdata = '0;
            assign itcm_d_hit = 1'b0;
            assign itcm_d_grant = 1'b0;
            assign itcm_d_rdata = '0;
            assign itcm_dbg_d = '0;
            assign itcm_dbg_hit = 1'b0;
        end

        if (DTCM_WORDS != 0) begin : gen_dtcm
            logic unused_i_hit;
            logic unused_i_grant;

            auriga_core_tcm #(
                .WORDS(DTCM_WORDS),
                .BASE_ADDR(DTCM_BASE),
                .ENABLE_IPORT(1'b0),
                .INIT_FILE(DTCM_INIT_FILE)
            ) u_dtcm (
                .clk_i(clk_i),
                .arst_ni(core_reset_ni_i),
                .i_req_i(1'b0),
                .i_addr_i(inst_addr),
                .i_hit_o(unused_i_hit),
                .i_grant_o(unused_i_grant),
                .i_rdata_o(),
                .d_req_i(core_reset_ni_i && data_req),
                .d_addr_i(data_addr),
                .d_write_i(data_write),
                .d_wdata_i(data_wdata),
                .d_wstrb_i(data_wstrb),
                .d_hit_o(dtcm_d_hit),
                .d_grant_o(dtcm_d_grant),
                .d_rdata_o(dtcm_d_rdata),
                .dbg_host_i(dtcm_dbg_h),
                .dbg_device_o(dtcm_dbg_d),
                .dbg_hit_o(dtcm_dbg_hit)
            );
        end else begin : gen_no_dtcm
            assign dtcm_d_hit = 1'b0;
            assign dtcm_d_grant = 1'b0;
            assign dtcm_d_rdata = '0;
            assign dtcm_dbg_d = '0;
            assign dtcm_dbg_hit = 1'b0;
        end
    endgenerate

    logic data_tcm_hit;
    assign data_tcm_hit = itcm_d_hit || dtcm_d_hit;

    // System bus access routing (one request in flight, so at most one source has a response)
    logic sba_tcm_hit;
    logic sba_tcm_blocked;
    logic sba_tcm_busy_q;

    // The TCMs are reset with the core, so a debugger access to them waits while a core
    // reset is requested or active, and one already accepted delays the reset.
    assign sba_tcm_hit = itcm_dbg_hit || dtcm_dbg_hit;
    assign sba_tcm_blocked = sba_tcm_hit && core_isolate_i;

    always_comb begin
        itcm_dbg_h = sba_req;
        itcm_dbg_h.a_valid = sba_req.a_valid && itcm_dbg_hit && !core_isolate_i;
        dtcm_dbg_h = sba_req;
        dtcm_dbg_h.a_valid = sba_req.a_valid && dtcm_dbg_hit && !core_isolate_i;

        sba_tl_o = sba_req;
        sba_tl_o.a_valid = sba_req.a_valid && !sba_tcm_hit;

        sba_rsp.a_ready = (itcm_dbg_hit ? itcm_dbg_d.a_ready :
                           dtcm_dbg_hit ? dtcm_dbg_d.a_ready : sba_tl_i.a_ready) &&
                          !sba_tcm_blocked;
        sba_rsp.d_valid = itcm_dbg_d.d_valid || dtcm_dbg_d.d_valid || sba_tl_i.d_valid;
        sba_rsp.d = itcm_dbg_d.d_valid ? itcm_dbg_d.d :
                    dtcm_dbg_d.d_valid ? dtcm_dbg_d.d : sba_tl_i.d;
    end

    always_ff @(posedge clk_i or negedge system_reset_ni_i) begin
        if (!system_reset_ni_i)
            sba_tcm_busy_q <= 1'b0;
        else if (sba_req.a_valid && sba_rsp.a_ready && sba_tcm_hit)
            sba_tcm_busy_q <= 1'b1;
        else if (sba_rsp.d_valid && sba_req.d_ready)
            sba_tcm_busy_q <= 1'b0;
    end
    // ------------------------------------------------------------------
    // Everything else goes to the bridge. It always carries instruction fetch; its data
    // port carries the core's data accesses unless the cache sits in between.
    // ------------------------------------------------------------------
    tlul_pkg::tl_h2d_t bridge_data_tl;
    tlul_pkg::tl_d2h_t bridge_data_tl_i;
    logic              bridge_data_req;
    logic              bridge_data_grant;
    logic [31:0]       bridge_data_rdata;
    logic              bridge_data_error;
    logic              bridge_inst_grant;
    logic [31:0]       bridge_inst_data;
    logic              bridge_inst_valid;
    logic              mem_data_grant;
    logic [31:0]       mem_data_rdata;
    logic              mem_data_error;

    // The bridge follows the system reset, not the core reset: a request it has issued is
    // completed by the fabric even if the core is reset meanwhile (see tlul_core_bridge).
    tlul_core_bridge u_core_bridge (
        .clk_i(clk_i),
        .arst_ni(system_reset_ni_i),
        .flush_i(!core_reset_ni_i),
        .inst_req_i(core_reset_ni_i && inst_req && !itcm_i_hit),
        .inst_addr_i(inst_addr),
        .inst_busy_o(inst_tl_busy),
        .inst_grant_o(bridge_inst_grant),
        .inst_data_o(bridge_inst_data),
        .inst_valid_o(bridge_inst_valid),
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
            logic        cache_busy;
            tlul_pkg::tl_h2d_t cache_tl_h;
            tlul_pkg::tl_d2h_t cache_tl_d;

            tlul_cache #(
                .CACHE_SIZE_BYTES(DCACHE_SIZE_BYTES),
                .LINE_WORDS(DCACHE_LINE_WORDS)
            ) u_dcache (
                .clk_i(clk_i),
                .arst_ni(core_reset_ni_i),
                .core_req_i(core_reset_ni_i && data_req && !data_tcm_hit),
                .core_we_i(data_write),
                .core_addr_i(data_addr),
                .core_wdata_i(data_wdata),
                .core_byte_en_i(data_wstrb),
                .core_ready_o(cache_ready),
                .core_error_o(cache_error),
                .core_rdata_o(cache_rdata),
                .tl_o(cache_tl_h),
                .tl_i(cache_tl_d)
            );

            // The cache is reset with the core, but the fabric is not: drain it first.
            auriga_tlul_isolate #(
                .ERROR_RESPONSE(1'b0)
            ) u_cache_isolate (
                .clk_i(clk_i),
                .arst_ni(system_reset_ni_i),
                .isolate_i(core_isolate_i),
                .host_i(cache_tl_h),
                .host_o(cache_tl_d),
                .device_o(data_tl_o),
                .device_i(data_tl_i),
                .busy_o(cache_busy),
                .active_o()
            );
            assign core_bus_busy_o = cache_busy || sba_tcm_busy_q;
            assign bridge_data_req = 1'b0;
            assign bridge_data_tl_i = '0;
            assign mem_data_grant = cache_ready;
            assign mem_data_rdata = cache_rdata;
            assign mem_data_error = cache_error;
        end else begin : gen_no_dcache
            // The bridge is not reset with the core, so it needs no draining.
            assign core_bus_busy_o = sba_tcm_busy_q;
            assign bridge_data_req = data_req && !data_tcm_hit;
            assign bridge_data_tl_i = data_tl_i;
            assign data_tl_o = bridge_data_tl;
            assign mem_data_grant = bridge_data_grant;
            assign mem_data_rdata = bridge_data_rdata;
            assign mem_data_error = bridge_data_error;
        end
    endgenerate

    // Into the core: the TCM that matches the address answers, else the bridge or cache.
    assign inst_grant = itcm_i_hit ? itcm_i_grant : bridge_inst_grant;
    assign inst_valid = itcm_i_hit ? itcm_i_grant : bridge_inst_valid;
    assign inst_data  = itcm_i_hit ? itcm_i_rdata : bridge_inst_data;

    assign data_grant = itcm_d_hit ? itcm_d_grant :
                        dtcm_d_hit ? dtcm_d_grant : mem_data_grant;
    assign data_rdata = itcm_d_hit ? itcm_d_rdata :
                        dtcm_d_hit ? dtcm_d_rdata : mem_data_rdata;
    assign data_error = data_tcm_hit ? 1'b0 : mem_data_error;

    assign instruction_access_error_o = inst_error;
    assign data_access_error_o = data_error;
endmodule : auriga_core_complex