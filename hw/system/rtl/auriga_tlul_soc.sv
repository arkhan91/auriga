// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Auriga SoC platform: the technology-independent, configurable core of the SoC.
//
//   auriga_tlul_soc
//   |-- auriga_core_complex   core, bridge, optional data cache, JTAG debug
//   |-- auriga_syscon         reset/clock control, ID, scratch, software interrupt
//   |-- auriga_irq_ctrl       platform interrupt controller -> core external interrupt
//   `-- tlul_interconnect     crossbar joining the hosts and all devices
//
// The platform owns policy and composition; it does not own the address map. The
// two internal devices (system controller, interrupt controller) take fabric
// slots 0 and 1. Every other device, and the DMA hosts, are external: the
// integrator supplies one base/mask per device slot and wires the device ports.
// auriga_soc (hw/auriga) does that from the generated address map.
//
// Host order on the fabric: 0 instruction fetch, 1 core data, 2.. DMA hosts.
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
    parameter int unsigned DCACHE_SIZE_BYTES = 256,
    parameter int unsigned DCACHE_LINE_WORDS = 4,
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
    parameter logic [31:0] CORE_TRAP_ADDR = 32'h0000_0000,
    parameter logic [31:0] CORE_BOOT_ADDR = 32'h0000_0000,
    parameter logic [31:0] SYSCON_BASE_ADDR = 32'hF000_0000,
    parameter logic [31:0] SYSCON_ADDR_MASK = 32'hFFFF_F000,
    parameter logic [31:0] IRQ_CTRL_BASE_ADDR = 32'hF000_1000,
    parameter logic [31:0] IRQ_CTRL_ADDR_MASK = 32'hFFFF_F000,
    parameter logic [31:0] SOC_VERSION = 32'h0001_0000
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
    localparam int unsigned NUM_HOSTS =
        NUM_DMA_MASTERS + NUM_EXTERNAL_MASTERS + 2;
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

    // ------------------------------------------------------------------
    // Hosts
    // ------------------------------------------------------------------
    auriga_core_complex #(
        .ENABLE_DCACHE(ENABLE_DCACHE),
        .DCACHE_SIZE_BYTES(DCACHE_SIZE_BYTES),
        .DCACHE_LINE_WORDS(DCACHE_LINE_WORDS),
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
        .CORE_TRAP_ADDR(CORE_TRAP_ADDR),
        .CORE_BOOT_ADDR(CORE_BOOT_ADDR)
    ) u_core_complex (
        .clk_i(clk_i),
        .core_reset_ni_i(core_reset_ni_o),
        .system_reset_ni_i(system_reset_ni_o),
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
        .data_tl_i(host_o[1])
    );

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
        .NUM_DMA_MASTERS(NUM_DMA_MASTERS)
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
        .software_irq_o(irq_software)
    );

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
