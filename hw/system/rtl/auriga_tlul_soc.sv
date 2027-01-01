// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Auriga SoC platform: the technology-independent, configurable core of the SoC.
//
//   auriga_tlul_soc
//   |-- auriga_core_complex   core, bridge, optional ITCM/DTCM and data cache, JTAG debug
//   |-- auriga_syscon         clock and reset controllers, ID, scratch, software interrupt
//   |-- auriga_irq_ctrl       platform interrupt controller -> core external interrupt
//   |-- auriga_debug_monitor  link monitors, error flags, retirement history
//   `-- tlul_interconnect     crossbar joining the hosts and all devices
//
// Clocks and resets: clk_i is the root clock and stays on; the fabric, system controller,
// interrupt controller and debug logic run on it. The core has its own gated clock (it
// sleeps in WFI) and its own reset. For the external devices the platform provides
// NUM_CLOCK_DOMAINS clock/reset domains: the integrator clocks and resets each block from
// its domain, puts an auriga_tlul_isolate cell on each of its bus ports, and returns the
// cells' busy/active state. See doc/soc_clock_reset_and_power_management_specification.md.
//
// The platform owns policy and composition; it does not own the address map. The
// two internal devices (system controller, interrupt controller) take fabric
// slots 0 and 1. Every other device, and the DMA hosts, are external: the
// integrator supplies one base/mask per device slot and wires the device ports.
// auriga_soc (hw/auriga) does that from the generated address map.
//
// Host order on the fabric: 0 instruction fetch, 1 core data, then the DMA hosts, the
// external hosts, and last the JTAG debug system bus access host (when enabled).
//
// Debug: auriga_debug_monitor watches every host and device port and the core's error
// flags; its registers appear in the system controller's window (offsets 0x28 and
// 0x100 and up). TRACE_DEPTH > 0 also keeps the last TRACE_DEPTH retired instructions.
// ENABLE_DEBUG_MONITOR = 0 leaves the monitor out (about 210 flip-flops per host and per
// device slot): those offsets are then denied, and TRACE_DEPTH has no effect.
module auriga_tlul_soc #(
    parameter int unsigned NUM_DMA_MASTERS = 1,
    parameter int unsigned NUM_EXTERNAL_MASTERS = 0,
    parameter int unsigned NUM_DEVICES = 4,
    parameter int unsigned NUM_DMA_PORTS =
        (NUM_DMA_MASTERS == 0) ? 1 : NUM_DMA_MASTERS,
    parameter int unsigned NUM_EXTERNAL_PORTS =
        (NUM_EXTERNAL_MASTERS == 0) ? 1 : NUM_EXTERNAL_MASTERS,
    parameter int unsigned NUM_IRQ_SOURCES = 4,
    parameter bit ENABLE_DCACHE = 1'b0,
    parameter bit ENABLE_DEBUG_SBA = 1'b1,
    parameter bit ENABLE_DEBUG_MONITOR = 1'b1,
    parameter int unsigned TRACE_DEPTH = 0,
    parameter int unsigned DCACHE_SIZE_BYTES = 256,
    parameter int unsigned DCACHE_LINE_WORDS = 4,
    // Core-local TCMs inside the core complex (0 words = not present), see auriga_core_tcm.
    parameter int unsigned CORE_ITCM_WORDS = 0,
    parameter logic [31:0] CORE_ITCM_BASE = 32'h1000_0000,
    parameter string       CORE_ITCM_INIT_FILE = "",
    parameter int unsigned CORE_DTCM_WORDS = 0,
    parameter logic [31:0] CORE_DTCM_BASE = 32'h1001_0000,
    parameter string       CORE_DTCM_INIT_FILE = "",
    // Core configuration, see auriga_core_complex and hw/core/doc/riscv_spec.md.
    parameter int          CORE_PROFILE = core_pkg::PROFILE_PERFORMANCE,
    parameter int          CORE_RV32E_EN = 0,
    parameter int          CORE_ZICSR_EN = -1,
    parameter int          CORE_ZICNTR_EN = -1,
    parameter int          CORE_IRQ_EN = -1,
    parameter int          CORE_M_LEVEL = -1,
    parameter int          CORE_MULDIV_STYLE = -1,
    parameter int          CORE_XAURIGA_EN = -1,
    parameter int          CORE_HPM_COUNTERS = -1,
    parameter int          CORE_REGFILE_RESET = -1,
    parameter int          CORE_BTB_ENTRIES = -1,
    parameter logic [31:0] CORE_TRAP_ADDR = 32'h0000_0000,
    parameter logic [31:0] CORE_BOOT_ADDR = 32'h0000_0000,
    parameter logic [31:0] SYSCON_BASE_ADDR = 32'hF000_0000,
    parameter logic [31:0] SYSCON_ADDR_MASK = 32'hFFFF_F000,
    parameter logic [31:0] IRQ_CTRL_BASE_ADDR = 32'hF000_1000,
    parameter logic [31:0] IRQ_CTRL_ADDR_MASK = 32'hFFFF_F000,
    parameter logic [31:0] SOC_VERSION = 32'h0001_0000,
    // Device clock/reset domains, see auriga_syscon.
    parameter int unsigned NUM_CLOCK_DOMAINS = 1,
    parameter logic [NUM_CLOCK_DOMAINS-1:0] AUTO_DOMAIN_MASK = '0,
    parameter logic [NUM_CLOCK_DOMAINS-1:0] PERIPHERAL_DOMAIN_MASK = '0,
    parameter bit ENABLE_CLOCK_GATING = 1'b1
) (
    input  logic                       clk_i,
    input  logic                       arst_ni,
    input  logic                       jtag_tck_i,
    input  logic                       jtag_tms_i,
    input  logic                       jtag_tdi_i,
    input  logic                       jtag_trst_ni,
    output logic                       jtag_tdo_o,
    output logic                       jtag_tdo_oe_o,
    output logic                       debug_halted_o,
    output logic                       system_reset_ni_o,
    output logic                       core_reset_ni_o,
    output logic                       peripheral_reset_ni_o,
    output logic                       peripheral_clock_enable_o,
    input  logic [NUM_CLOCK_DOMAINS-1:0] domain_busy_i,
    input  logic [NUM_CLOCK_DOMAINS-1:0] domain_active_i,
    output logic [NUM_CLOCK_DOMAINS-1:0] domain_clk_o,
    output logic [NUM_CLOCK_DOMAINS-1:0] domain_reset_no,
    output logic [NUM_CLOCK_DOMAINS-1:0] domain_isolate_o,
    output logic                       instruction_access_error_o,
    output logic                       data_access_error_o,
    input  logic [NUM_IRQ_SOURCES-1:0] irq_source_i,
    input  logic                       irq_timer_i,
    output logic                       irq_external_o,
    output logic                       irq_software_o,
    input  logic [31:0]                device_base_i [NUM_DEVICES],
    input  logic [31:0]                device_mask_i [NUM_DEVICES],
    input  tlul_pkg::tl_h2d_t          dma_host_i [NUM_DMA_PORTS],
    output tlul_pkg::tl_d2h_t          dma_host_o [NUM_DMA_PORTS],
    input  tlul_pkg::tl_h2d_t          external_host_i [NUM_EXTERNAL_PORTS],
    output tlul_pkg::tl_d2h_t          external_host_o [NUM_EXTERNAL_PORTS],
    output tlul_pkg::tl_h2d_t          device_host_o [NUM_DEVICES],
    input  tlul_pkg::tl_d2h_t          device_host_i [NUM_DEVICES]
);
    localparam int unsigned NUM_DEBUG_HOSTS = ENABLE_DEBUG_SBA ? 1 : 0;
    localparam int unsigned NUM_HOSTS =
        NUM_DMA_MASTERS + NUM_EXTERNAL_MASTERS + 2 + NUM_DEBUG_HOSTS;
    localparam int unsigned DEBUG_HOST_INDEX = NUM_HOSTS - 1;
    localparam int unsigned NUM_INTERNAL_DEVICES = 2;
    localparam int unsigned NUM_FABRIC_DEVICES = NUM_DEVICES + NUM_INTERNAL_DEVICES;
    localparam int unsigned FABRIC_SYSCON = 0;
    localparam int unsigned FABRIC_IRQ_CTRL = 1;

    initial begin
        if (NUM_FABRIC_DEVICES > 16)
            $fatal(1, "auriga_tlul_soc: at most %0d external devices fit the fabric",
                   16 - NUM_INTERNAL_DEVICES);
    end

    tlul_pkg::tl_h2d_t host_i [NUM_HOSTS];
    tlul_pkg::tl_d2h_t host_o [NUM_HOSTS];
    tlul_pkg::tl_h2d_t fabric_device_host [NUM_FABRIC_DEVICES];
    tlul_pkg::tl_d2h_t fabric_device_rsp [NUM_FABRIC_DEVICES];
    logic [31:0]       fabric_device_base [NUM_FABRIC_DEVICES];
    logic [31:0]       fabric_device_mask [NUM_FABRIC_DEVICES];

    logic              irq_external;
    logic              irq_software;
    logic              debug_halted;
    logic              core_clk;
    logic              core_sleep;
    logic              core_busy;
    logic              core_isolate;
    tlul_pkg::tl_h2d_t sba_h2d;
    tlul_pkg::tl_d2h_t sba_d2h;
    core_pkg::trace_t  core_trace;
    logic              debug_reg_we;
    logic [11:0]       debug_reg_addr;
    logic [31:0]       debug_reg_wdata;
    logic [31:0]       debug_reg_rdata;
    logic              debug_reg_error;

    // ------------------------------------------------------------------
    // Hosts
    // ------------------------------------------------------------------
    auriga_core_complex #(
        .ENABLE_DCACHE(ENABLE_DCACHE),
        .ENABLE_DEBUG_SBA(ENABLE_DEBUG_SBA),
        .DEBUG_SBA_SOURCE_ID(4'(DEBUG_HOST_INDEX)),
        .ENABLE_TRACE(ENABLE_DEBUG_MONITOR && TRACE_DEPTH > 0),
        .DCACHE_SIZE_BYTES(DCACHE_SIZE_BYTES),
        .DCACHE_LINE_WORDS(DCACHE_LINE_WORDS),
        .ITCM_WORDS(CORE_ITCM_WORDS),
        .ITCM_BASE(CORE_ITCM_BASE),
        .ITCM_INIT_FILE(CORE_ITCM_INIT_FILE),
        .DTCM_WORDS(CORE_DTCM_WORDS),
        .DTCM_BASE(CORE_DTCM_BASE),
        .DTCM_INIT_FILE(CORE_DTCM_INIT_FILE),
        .CORE_PROFILE(CORE_PROFILE),
        .CORE_RV32E_EN(CORE_RV32E_EN),
        .CORE_ZICSR_EN(CORE_ZICSR_EN),
        .CORE_ZICNTR_EN(CORE_ZICNTR_EN),
        .CORE_IRQ_EN(CORE_IRQ_EN),
        .CORE_M_LEVEL(CORE_M_LEVEL),
        .CORE_MULDIV_STYLE(CORE_MULDIV_STYLE),
        .CORE_XAURIGA_EN(CORE_XAURIGA_EN),
        .CORE_HPM_COUNTERS(CORE_HPM_COUNTERS),
        .CORE_REGFILE_RESET(CORE_REGFILE_RESET),
        .CORE_BTB_ENTRIES(CORE_BTB_ENTRIES),
        .CORE_TRAP_ADDR(CORE_TRAP_ADDR),
        .CORE_BOOT_ADDR(CORE_BOOT_ADDR)
    ) u_core_complex (
        .clk_i(clk_i),
        .core_clk_i(core_clk),
        .core_reset_ni_i(core_reset_ni_o),
        .system_reset_ni_i(system_reset_ni_o),
        .core_isolate_i(core_isolate),
        .core_sleep_o(core_sleep),
        .core_bus_busy_o(core_busy),
        .jtag_tck_i(jtag_tck_i),
        .jtag_tms_i(jtag_tms_i),
        .jtag_tdi_i(jtag_tdi_i),
        .jtag_trst_ni(jtag_trst_ni),
        .jtag_tdo_o(jtag_tdo_o),
        .jtag_tdo_oe_o(jtag_tdo_oe_o),
        .debug_halted_o(debug_halted),
        .irq_external_i(irq_external),
        .irq_timer_i(irq_timer_i),
        .irq_software_i(irq_software),
        .instruction_access_error_o(instruction_access_error_o),
        .data_access_error_o(data_access_error_o),
        .inst_tl_o(host_i[0]),
        .inst_tl_i(host_o[0]),
        .data_tl_o(host_i[1]),
        .data_tl_i(host_o[1]),
        .sba_tl_o(sba_h2d),
        .sba_tl_i(sba_d2h),
        .trace_o(core_trace)
    );

    // Debug system bus access host: last on the fabric.
    if (ENABLE_DEBUG_SBA) begin : gen_debug_host
        assign host_i[DEBUG_HOST_INDEX] = sba_h2d;
        assign sba_d2h = host_o[DEBUG_HOST_INDEX];
    end else begin : gen_no_debug_host
        assign sba_d2h = '0;
    end

    for (genvar dma = 0; dma < NUM_DMA_MASTERS; dma++) begin : gen_dma_host
        assign host_i[dma + 2] = dma_host_i[dma];
        assign dma_host_o[dma] = host_o[dma + 2];
    end
    if (NUM_DMA_MASTERS == 0) begin : gen_no_dma_host
        assign dma_host_o[0] = '0;
    end
    for (genvar external = 0; external < NUM_EXTERNAL_MASTERS; external++) begin : gen_external_host
        assign host_i[external + NUM_DMA_MASTERS + 2] =
            external_host_i[external];
        assign external_host_o[external] =
            host_o[external + NUM_DMA_MASTERS + 2];
    end
    if (NUM_EXTERNAL_MASTERS == 0) begin : gen_no_external_host
        assign external_host_o[0] = '0;
    end

    assign debug_halted_o = debug_halted;
    assign irq_external_o = irq_external;
    assign irq_software_o = irq_software;

    // ------------------------------------------------------------------
    // Internal devices
    // ------------------------------------------------------------------
    auriga_syscon #(
        .SOC_VERSION(SOC_VERSION),
        .NUM_IRQ_SOURCES(NUM_IRQ_SOURCES),
        .NUM_HOSTS(NUM_HOSTS),
        .NUM_DEVICES(NUM_FABRIC_DEVICES),
        .NUM_DMA_MASTERS(NUM_DMA_MASTERS),
        .NUM_CLOCK_DOMAINS(NUM_CLOCK_DOMAINS),
        .AUTO_DOMAIN_MASK(AUTO_DOMAIN_MASK),
        .PERIPHERAL_DOMAIN_MASK(PERIPHERAL_DOMAIN_MASK),
        .ENABLE_CLOCK_GATING(ENABLE_CLOCK_GATING)
    ) u_syscon (
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .host_i(fabric_device_host[FABRIC_SYSCON]),
        .device_o(fabric_device_rsp[FABRIC_SYSCON]),
        .debug_halted_i(debug_halted),
        .system_reset_ni_o(system_reset_ni_o),
        .core_reset_ni_o(core_reset_ni_o),
        .peripheral_reset_ni_o(peripheral_reset_ni_o),
        .peripheral_clock_enable_o(peripheral_clock_enable_o),
        .software_irq_o(irq_software),
        .core_sleep_i(core_sleep),
        .core_busy_i(core_busy),
        .core_clk_o(core_clk),
        .core_isolate_o(core_isolate),
        .domain_busy_i(domain_busy_i),
        .domain_active_i(domain_active_i),
        .domain_clk_o(domain_clk_o),
        .domain_reset_no(domain_reset_no),
        .domain_isolate_o(domain_isolate_o),
        .debug_reg_addr_o(debug_reg_addr),
        .debug_reg_we_o(debug_reg_we),
        .debug_reg_wdata_o(debug_reg_wdata),
        .debug_reg_rdata_i(debug_reg_rdata),
        .debug_reg_error_i(debug_reg_error)
    );

    if (ENABLE_DEBUG_MONITOR) begin : gen_debug_monitor
        auriga_debug_monitor #(
            .NUM_HOSTS(NUM_HOSTS),
            .NUM_DEVICES(NUM_FABRIC_DEVICES),
            .TRACE_DEPTH(TRACE_DEPTH)
        ) u_debug_monitor (
            .clk_i(clk_i),
            .arst_ni(system_reset_ni_o),
            .reg_addr_i(debug_reg_addr),
            .reg_we_i(debug_reg_we),
            .reg_wdata_i(debug_reg_wdata),
            .reg_rdata_o(debug_reg_rdata),
            .reg_error_o(debug_reg_error),
            .host_h2d_i(host_i),
            .host_d2h_i(host_o),
            .device_h2d_i(fabric_device_host),
            .device_d2h_i(fabric_device_rsp),
            .instruction_error_i(instruction_access_error_o),
            .data_error_i(data_access_error_o),
            .trace_i(core_trace)
        );
    end else begin : gen_no_debug_monitor
        assign debug_reg_rdata = '0;
        assign debug_reg_error = 1'b1;
    end

    auriga_irq_ctrl #(
        .NUM_SOURCES(NUM_IRQ_SOURCES)
    ) u_irq_ctrl (
        .clk_i(clk_i),
        .arst_ni(system_reset_ni_o),
        .host_i(fabric_device_host[FABRIC_IRQ_CTRL]),
        .device_o(fabric_device_rsp[FABRIC_IRQ_CTRL]),
        .sources_i(irq_source_i),
        .irq_o(irq_external)
    );

    // ------------------------------------------------------------------
    // Fabric: internal devices first, then the external device slots
    // ------------------------------------------------------------------
    assign fabric_device_base[FABRIC_SYSCON] = SYSCON_BASE_ADDR;
    assign fabric_device_mask[FABRIC_SYSCON] = SYSCON_ADDR_MASK;
    assign fabric_device_base[FABRIC_IRQ_CTRL] = IRQ_CTRL_BASE_ADDR;
    assign fabric_device_mask[FABRIC_IRQ_CTRL] = IRQ_CTRL_ADDR_MASK;

    for (genvar device = 0; device < NUM_DEVICES; device++) begin : gen_external_device
        assign fabric_device_base[device + NUM_INTERNAL_DEVICES] = device_base_i[device];
        assign fabric_device_mask[device + NUM_INTERNAL_DEVICES] = device_mask_i[device];
        assign device_host_o[device] = fabric_device_host[device + NUM_INTERNAL_DEVICES];
        assign fabric_device_rsp[device + NUM_INTERNAL_DEVICES] = device_host_i[device];
    end

    tlul_interconnect #(
        .NUM_MASTERS(NUM_HOSTS),
        .NUM_SLAVES(NUM_FABRIC_DEVICES)
    ) u_tlul_interconnect (
        .clk_i(clk_i),
        .arst_ni(system_reset_ni_o),
        .slave_base_i(fabric_device_base),
        .slave_mask_i(fabric_device_mask),
        .host_i(host_i),
        .host_o(host_o),
        .device_o(fabric_device_host),
        .device_i(fabric_device_rsp)
    );
endmodule : auriga_tlul_soc
