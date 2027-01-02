// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Auriga SoC: the concrete system, independent of any pad ring or technology.
//
//   auriga_soc
//   |-- auriga_tlul_soc                 platform: core complex (core, bridge, optional
//   |                                   core-local ITCM/DTCM and data cache, JTAG debug),
//   |                                   system controller, interrupt controller, TileLink
//   |                                   crossbar
//   |-- auriga_memory_subsystem         boot ROM, main RAM, scratch TCM (bus devices)
//   |-- auriga_peripheral_subsystem     GPIO, timer, UART, SPI master (generated)
//   `-- tlul_dma                        memory-to-memory DMA (host and device)
//
// The address map and interrupt numbers come from auriga_soc_map_pkg, which is
// generated from hw/auriga/data/auriga_soc.json. This module only connects each
// block to its slot; it holds no addresses of its own.
//
// The `gen_soc_top` regions (peripheral pins, clock domains, interrupt routing and
// the peripheral subsystem) are generated from the same JSON by
// tools/socgen/gen_soc_top.py: edit the JSON and run it, not the regions.
//
// Clock and reset domains (bit in the system controller's domain registers):
//
//   0 core      gated while asleep in WFI; software core reset
//   1 memory    boot ROM, main RAM, scratch TCM: clocked only for bus accesses
//   2 DMA       software clock enable and reset hold
//   3 onwards   one per peripheral (`clock_domains` in the JSON): software clock
//               enable and reset hold; also CLOCK_CTRL and
//               RESET_CTRL.PERIPHERAL_RESET_HOLD for all of them
//
// Every device port (and the DMA host port) has an isolation cell: while its domain
// is disabled or in reset, accesses are denied and the domain's interrupts are low.
module auriga_soc #(
    parameter int unsigned ROM_WORDS = 1024,
    parameter int unsigned RAM_WORDS = 1024,
    parameter int unsigned TCM_WORDS = 1024,
    parameter string BOOT_ROM_INIT_FILE = "",
    parameter bit ENABLE_DCACHE = 1'b0,
    // Core-local instruction and data TCMs (0 words = not present; otherwise a power of two).
    // They sit inside the core complex, not on the fabric; their windows come from the
    // address map. The init files preload them in simulation and FPGA flows.
    parameter int unsigned CORE_ITCM_WORDS = 0,
    parameter string       CORE_ITCM_INIT_FILE = "",
    parameter int unsigned CORE_DTCM_WORDS = 0,
    parameter string       CORE_DTCM_INIT_FILE = "",
    // Debug: system bus access through JTAG (one more fabric host), the debug monitor
    // (ENABLE_DEBUG_MONITOR), and the number of retired instructions it remembers (0 = none,
    // else a power of two up to 64). See hw/debug/doc/debug_guide.md.
    parameter bit ENABLE_DEBUG_SBA = 1'b1,
    parameter bit ENABLE_DEBUG_MONITOR = 1'b1,
    parameter int unsigned TRACE_DEPTH = 0,
    parameter int unsigned NUM_EXTERNAL_MASTERS = 0,
    parameter int unsigned NUM_EXTERNAL_PORTS =
        (NUM_EXTERNAL_MASTERS == 0) ? 1 : NUM_EXTERNAL_MASTERS,
    // Core profile: 0 smallest, 1 small, 2 medium, 3 performance, 4 full (see core_pkg).
    // Software for the SoC must be built for the matching ISA (scripts/core_profiles.py).
    parameter int CORE_PROFILE = core_pkg::PROFILE_PERFORMANCE,
    parameter int CORE_RV32E_EN = 0,
    // -1 keeps the profile's multiply/divide unit; 2 (DSP multiply, serial divide) suits FPGAs.
    parameter int CORE_MULDIV_STYLE = -1,
    parameter logic [31:0] CORE_TRAP_ADDR = 32'h0000_0000,
    parameter logic [31:0] CORE_BOOT_ADDR = 32'h0000_0000,
    // 0 leaves every domain on clk_i (the isolation and resets are unchanged), for a
    // flow that has no clock-gate cell to put in auriga_clock_gate.
    parameter bit ENABLE_CLOCK_GATING = 1'b1
) (
    input  logic        clk_i,
    input  logic        arst_ni,
    input  logic        jtag_tck_i,
    input  logic        jtag_tms_i,
    input  logic        jtag_tdi_i,
    input  logic        jtag_trst_ni,
    output logic        jtag_tdo_o,
    output logic        jtag_tdo_oe_o,
    output logic        debug_halted_o,
    output logic        system_reset_ni_o,
    output logic        core_reset_ni_o,
    output logic        peripheral_reset_ni_o,
    output logic        peripheral_clock_enable_o,
    output logic        instruction_access_error_o,
    output logic        data_access_error_o,
    // >>> gen_soc_top: ports
    output logic [31:0] gpio_out_o,
    output logic        gpio_altfunc_o,
    output logic        pwm_o,
    input  logic        uart_rx_i,
    output logic        uart_tx_o,
    output logic        spi_sclk_o,
    output logic        spi_mosi_o,
    input  logic        spi_miso_i,
    output logic        spi_ss_n_o,
    output logic        timer_irq_o,
    output logic        uart_tx_irq_o,
    output logic        uart_rx_irq_o,
    output logic        spi_irq_o,
    output logic        dma_irq_o,
    // <<< gen_soc_top: ports
    input  logic [3:0]  irq_external_i,
    output logic        irq_external_o,
    output logic        irq_software_o,
    input  tlul_pkg::tl_h2d_t  external_host_i [NUM_EXTERNAL_PORTS],
    output tlul_pkg::tl_d2h_t  external_host_o [NUM_EXTERNAL_PORTS]
);
    import tlul_pkg::*;
    import auriga_soc_map_pkg::*;

    localparam int unsigned NUM_DMA_MASTERS = 1;

    // >>> gen_soc_top: domains
    // Device clock/reset domains (the core's is separate); register bit is index + 1.
    localparam int unsigned DOM_MEMORY = 0;
    localparam int unsigned DOM_DMA    = 1;
    localparam int unsigned DOM_GPIO   = 2;
    localparam int unsigned DOM_TIMER  = 3;
    localparam int unsigned DOM_UART   = 4;
    localparam int unsigned DOM_SPI    = 5;
    localparam int unsigned NUM_CLOCK_DOMAINS = 6;
    localparam logic [NUM_CLOCK_DOMAINS-1:0] AUTO_DOMAIN_MASK =
        NUM_CLOCK_DOMAINS'(1 << DOM_MEMORY);
    // Domains that CLOCK_CTRL and RESET_CTRL.PERIPHERAL_RESET_HOLD also control
    localparam logic [NUM_CLOCK_DOMAINS-1:0] PERIPHERAL_DOMAIN_MASK = NUM_CLOCK_DOMAINS'(
        (1 << DOM_GPIO) | (1 << DOM_TIMER) | (1 << DOM_UART) | (1 << DOM_SPI));

    function automatic int unsigned slot_domain(input int unsigned slot);
        case (slot)
            GPIO_INDEX:     return DOM_GPIO;
            TIMER_INDEX:    return DOM_TIMER;
            UART_INDEX:     return DOM_UART;
            SPI_INDEX:      return DOM_SPI;
            DMA_CTRL_INDEX: return DOM_DMA;
            default:        return DOM_MEMORY;
        endcase
    endfunction
    // <<< gen_soc_top: domains

    logic [31:0] dev_base [NUM_DEVICES];
    logic [31:0] dev_mask [NUM_DEVICES];
    tl_h2d_t     dev_host [NUM_DEVICES];     // requests leaving the fabric
    tl_d2h_t     dev_rsp [NUM_DEVICES];      // responses entering it
    tl_h2d_t     blk_host [NUM_DEVICES];     // the same, past the isolation cells
    tl_d2h_t     blk_rsp [NUM_DEVICES];
    tl_h2d_t     dma_host_i [NUM_DMA_MASTERS];
    tl_d2h_t     dma_host_o [NUM_DMA_MASTERS];
    tl_h2d_t     dma_request;
    tl_d2h_t     dma_response;

    logic [NUM_CLOCK_DOMAINS-1:0] domain_clk;
    logic [NUM_CLOCK_DOMAINS-1:0] domain_reset_n;
    logic [NUM_CLOCK_DOMAINS-1:0] domain_isolate;
    logic [NUM_CLOCK_DOMAINS-1:0] domain_busy;
    logic [NUM_CLOCK_DOMAINS-1:0] domain_active;
    logic [NUM_DEVICES-1:0]       slot_busy;
    logic [NUM_DEVICES-1:0]       slot_active;
    logic                         dma_host_busy;
    logic                         dma_host_active;

    for (genvar device = 0; device < NUM_DEVICES; device++) begin : gen_window
        assign dev_base[device] = auriga_soc_map_pkg::device_base(device);
        assign dev_mask[device] = auriga_soc_map_pkg::device_mask(device);
    end

    for (genvar device = 0; device < NUM_DEVICES; device++) begin : gen_isolate
        auriga_tlul_isolate u_isolate (
            .clk_i(clk_i),
            .arst_ni(system_reset_ni_o),
            .isolate_i(domain_isolate[slot_domain(device)]),
            .host_i(dev_host[device]),
            .host_o(dev_rsp[device]),
            .device_o(blk_host[device]),
            .device_i(blk_rsp[device]),
            .busy_o(slot_busy[device]),
            .active_o(slot_active[device])
        );
    end

    // The DMA is also a host: its requests are held off, not answered, while isolated.
    auriga_tlul_isolate #(
        .ERROR_RESPONSE(1'b0)
    ) u_dma_host_isolate (
        .clk_i(clk_i),
        .arst_ni(system_reset_ni_o),
        .isolate_i(domain_isolate[DOM_DMA]),
        .host_i(dma_request),
        .host_o(dma_response),
        .device_o(dma_host_i[0]),
        .device_i(dma_host_o[0]),
        .busy_o(dma_host_busy),
        .active_o(dma_host_active)
    );

    always_comb begin
        domain_busy = '0;
        domain_active = '0;
        for (int unsigned slot = 0; slot < NUM_DEVICES; slot++) begin
            domain_busy[slot_domain(slot)] |= slot_busy[slot];
            domain_active[slot_domain(slot)] |= slot_active[slot];
        end
        domain_busy[DOM_DMA] |= dma_host_busy;
        domain_active[DOM_DMA] |= dma_host_active;
    end

    // >>> gen_soc_top: interrupts
    logic timer_irq_raw;
    logic uart_tx_irq_raw;
    logic uart_rx_irq_raw;
    logic spi_irq_raw;
    logic dma_irq_raw;
    logic machine_timer_irq;
    logic [NUM_IRQ_SOURCES-1:0] irq_source;

    // A stopped block cannot clear its interrupt, so isolation holds it low.
    assign timer_irq_o = timer_irq_raw && !domain_isolate[DOM_TIMER];
    assign uart_tx_irq_o = uart_tx_irq_raw && !domain_isolate[DOM_UART];
    assign uart_rx_irq_o = uart_rx_irq_raw && !domain_isolate[DOM_UART];
    assign spi_irq_o = spi_irq_raw && !domain_isolate[DOM_SPI];
    assign dma_irq_o = dma_irq_raw && !domain_isolate[DOM_DMA];

    always_comb begin
        irq_source = '0;
        irq_source[IRQ_UART_TX - 1] = uart_tx_irq_o;
        irq_source[IRQ_UART_RX - 1] = uart_rx_irq_o;
        irq_source[IRQ_SPI - 1] = spi_irq_o;
        irq_source[IRQ_DMA - 1] = dma_irq_o;
        irq_source[IRQ_EXTERNAL0 - 1] = irq_external_i[0];
        irq_source[IRQ_EXTERNAL1 - 1] = irq_external_i[1];
        irq_source[IRQ_EXTERNAL2 - 1] = irq_external_i[2];
        irq_source[IRQ_EXTERNAL3 - 1] = irq_external_i[3];
    end
    assign machine_timer_irq = timer_irq_o;
    // <<< gen_soc_top: interrupts

    auriga_tlul_soc #(
        .NUM_DMA_MASTERS(NUM_DMA_MASTERS),
        .NUM_EXTERNAL_MASTERS(NUM_EXTERNAL_MASTERS),
        .NUM_DEVICES(NUM_DEVICES),
        .NUM_IRQ_SOURCES(NUM_IRQ_SOURCES),
        .ENABLE_DCACHE(ENABLE_DCACHE),
        .CORE_ITCM_WORDS(CORE_ITCM_WORDS),
        .CORE_ITCM_BASE(ITCM_BASE),
        .CORE_ITCM_INIT_FILE(CORE_ITCM_INIT_FILE),
        .CORE_DTCM_WORDS(CORE_DTCM_WORDS),
        .CORE_DTCM_BASE(DTCM_BASE),
        .CORE_DTCM_INIT_FILE(CORE_DTCM_INIT_FILE),
        .ENABLE_DEBUG_SBA(ENABLE_DEBUG_SBA),
        .ENABLE_DEBUG_MONITOR(ENABLE_DEBUG_MONITOR),
        .TRACE_DEPTH(TRACE_DEPTH),
        .CORE_PROFILE(CORE_PROFILE),
        .CORE_RV32E_EN(CORE_RV32E_EN),
        .CORE_MULDIV_STYLE(CORE_MULDIV_STYLE),
        .CORE_TRAP_ADDR(CORE_TRAP_ADDR),
        .CORE_BOOT_ADDR(CORE_BOOT_ADDR),
        .SYSCON_BASE_ADDR(SYSCON_BASE),
        .SYSCON_ADDR_MASK(SYSCON_MASK),
        .IRQ_CTRL_BASE_ADDR(IRQ_CTRL_BASE),
        .IRQ_CTRL_ADDR_MASK(IRQ_CTRL_MASK),
        .SOC_VERSION(SOC_VERSION),
        .NUM_CLOCK_DOMAINS(NUM_CLOCK_DOMAINS),
        .AUTO_DOMAIN_MASK(AUTO_DOMAIN_MASK),
        .PERIPHERAL_DOMAIN_MASK(PERIPHERAL_DOMAIN_MASK),
        .ENABLE_CLOCK_GATING(ENABLE_CLOCK_GATING)
    ) u_platform (
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .jtag_tck_i(jtag_tck_i),
        .jtag_tms_i(jtag_tms_i),
        .jtag_tdi_i(jtag_tdi_i),
        .jtag_trst_ni(jtag_trst_ni),
        .jtag_tdo_o(jtag_tdo_o),
        .jtag_tdo_oe_o(jtag_tdo_oe_o),
        .debug_halted_o(debug_halted_o),
        .system_reset_ni_o(system_reset_ni_o),
        .core_reset_ni_o(core_reset_ni_o),
        .peripheral_reset_ni_o(peripheral_reset_ni_o),
        .peripheral_clock_enable_o(peripheral_clock_enable_o),
        .domain_busy_i(domain_busy),
        .domain_active_i(domain_active),
        .domain_clk_o(domain_clk),
        .domain_reset_no(domain_reset_n),
        .domain_isolate_o(domain_isolate),
        .instruction_access_error_o(instruction_access_error_o),
        .data_access_error_o(data_access_error_o),
        .irq_source_i(irq_source),
        .irq_timer_i(machine_timer_irq),
        .irq_external_o(irq_external_o),
        .irq_software_o(irq_software_o),
        .device_base_i(dev_base),
        .device_mask_i(dev_mask),
        .dma_host_i(dma_host_i),
        .dma_host_o(dma_host_o),
        .external_host_i(external_host_i),
        .external_host_o(external_host_o),
        .device_host_o(dev_host),
        .device_host_i(dev_rsp)
    );

    auriga_memory_subsystem #(
        .ROM_WORDS(ROM_WORDS),
        .RAM_WORDS(RAM_WORDS),
        .TCM_WORDS(TCM_WORDS),
        .ROM_BASE(BOOT_ROM_BASE),
        .RAM_BASE(MAIN_RAM_BASE),
        .TCM_BASE(TCM_BASE),
        .ROM_WINDOW_BYTES(BOOT_ROM_SIZE),
        .RAM_WINDOW_BYTES(MAIN_RAM_SIZE),
        .TCM_WINDOW_BYTES(TCM_SIZE),
        .BOOT_ROM_INIT_FILE(BOOT_ROM_INIT_FILE)
    ) u_memory (
        .clk_i(domain_clk[DOM_MEMORY]),
        .arst_ni(domain_reset_n[DOM_MEMORY]),
        .rom_host_i(blk_host[BOOT_ROM_INDEX]),
        .rom_device_o(blk_rsp[BOOT_ROM_INDEX]),
        .ram_host_i(blk_host[MAIN_RAM_INDEX]),
        .ram_device_o(blk_rsp[MAIN_RAM_INDEX]),
        .tcm_host_i(blk_host[TCM_INDEX]),
        .tcm_device_o(blk_rsp[TCM_INDEX])
    );

    // >>> gen_soc_top: peripherals
    auriga_peripheral_subsystem u_peripherals (
        .gpio_clk_i(domain_clk[DOM_GPIO]),
        .gpio_rst_ni(domain_reset_n[DOM_GPIO]),
        .gpio_host_i(blk_host[GPIO_INDEX]),
        .gpio_device_o(blk_rsp[GPIO_INDEX]),
        .timer_clk_i(domain_clk[DOM_TIMER]),
        .timer_rst_ni(domain_reset_n[DOM_TIMER]),
        .timer_host_i(blk_host[TIMER_INDEX]),
        .timer_device_o(blk_rsp[TIMER_INDEX]),
        .uart_clk_i(domain_clk[DOM_UART]),
        .uart_rst_ni(domain_reset_n[DOM_UART]),
        .uart_host_i(blk_host[UART_INDEX]),
        .uart_device_o(blk_rsp[UART_INDEX]),
        .spi_clk_i(domain_clk[DOM_SPI]),
        .spi_rst_ni(domain_reset_n[DOM_SPI]),
        .spi_host_i(blk_host[SPI_INDEX]),
        .spi_device_o(blk_rsp[SPI_INDEX]),
        .gpio_out_o(gpio_out_o),
        .gpio_altfunc_o(gpio_altfunc_o),
        .pwm_o(pwm_o),
        .uart_rx_i(uart_rx_i),
        .uart_tx_o(uart_tx_o),
        .spi_sclk_o(spi_sclk_o),
        .spi_mosi_o(spi_mosi_o),
        .spi_miso_i(spi_miso_i),
        .spi_ss_n_o(spi_ss_n_o),
        .timer_irq_o(timer_irq_raw),
        .uart_tx_irq_o(uart_tx_irq_raw),
        .uart_rx_irq_o(uart_rx_irq_raw),
        .spi_irq_o(spi_irq_raw)
    );
    // <<< gen_soc_top: peripherals

    tlul_dma #(
        .SOURCE_ID(4'(HOST_DMA))
    ) u_dma (
        .clk_i(domain_clk[DOM_DMA]),
        .arst_ni(domain_reset_n[DOM_DMA]),
        .control_host_i(blk_host[DMA_CTRL_INDEX]),
        .control_device_o(blk_rsp[DMA_CTRL_INDEX]),
        .dma_host_o(dma_request),
        .dma_device_i(dma_response),
        .irq_o(dma_irq_raw)
    );
endmodule : auriga_soc
