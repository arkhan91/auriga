// SPDX-License-Identifier: MIT
// Copyright (c) 2026 arkhan91
module auriga_soc_wrapper #(
    parameter int unsigned ROM_WORDS = 1024,
    parameter int unsigned RAM_WORDS = 1024,
    parameter int unsigned TCM_WORDS = 1024,
    parameter string BOOT_ROM_INIT_FILE = ""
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
    output logic        core_reset_ni_o,
    output logic        peripheral_reset_ni_o,
    output logic        peripheral_clock_enable_o,
    output logic        instruction_access_error_o,
    output logic        data_access_error_o,
    output logic [31:0] gpio_out_o,
    output logic        gpio_altfunc_o,
    input  logic        uart_rx_i,
    output logic        uart_tx_o,
    output logic        uart_tx_irq_o,
    output logic        uart_rx_irq_o,
    output logic        timer_irq_o,
    output logic        spi_irq_o,
    output logic        spi_sclk_o,
    output logic        spi_mosi_o,
    input  logic        spi_miso_i,
    output logic        spi_ss_n_o,
    output logic        dma_irq_o
);
    import tlul_pkg::*;

    localparam int unsigned NUM_DMA_MASTERS = 1;
    localparam int unsigned NUM_DEVICES = 8;

    localparam logic [31:0] ROM_BASE = 32'h0000_0000;
    localparam logic [31:0] RAM_BASE = 32'h0000_1000;
    localparam logic [31:0] TCM_BASE = 32'h0000_2000;
    localparam logic [31:0] GPIO_BASE = 32'h4000_0000;
    localparam logic [31:0] TIMER_BASE = 32'h4000_1000;
    localparam logic [31:0] UART_BASE = 32'h4000_2000;
    localparam logic [31:0] SPI_BASE = 32'h4000_3000;
    localparam logic [31:0] DMA_BASE = 32'h4000_4000;
    localparam logic [31:0] DEVICE_MASK = 32'hFFFF_F000;

    logic [31:0] device_base [NUM_DEVICES];
    logic [31:0] device_mask [NUM_DEVICES];
    tl_h2d_t dma_host_i [NUM_DMA_MASTERS];
    tl_d2h_t dma_host_o [NUM_DMA_MASTERS];
    tl_h2d_t device_host_o [NUM_DEVICES];
    tl_d2h_t device_host_i [NUM_DEVICES];
    tl_h2d_t dma_request;
    tl_d2h_t dma_control_rsp;
    logic system_reset_ni;

    always_comb begin
        device_base[0] = ROM_BASE;
        device_base[1] = RAM_BASE;
        device_base[2] = TCM_BASE;
        device_base[3] = GPIO_BASE;
        device_base[4] = TIMER_BASE;
        device_base[5] = UART_BASE;
        device_base[6] = SPI_BASE;
        device_base[7] = DMA_BASE;
        for (int device = 0; device < NUM_DEVICES; device++)
            device_mask[device] = DEVICE_MASK;

        dma_host_i[0] = dma_request;
        device_host_i[7] = dma_control_rsp;
    end

    auriga_tlul_soc #(
        .NUM_DMA_MASTERS(NUM_DMA_MASTERS),
        .NUM_DEVICES(NUM_DEVICES),
        .ENABLE_DCACHE(1'b0)
    ) u_soc (
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .jtag_tck_i(jtag_tck_i),
        .jtag_tms_i(jtag_tms_i),
        .jtag_tdi_i(jtag_tdi_i),
        .jtag_trst_ni(jtag_trst_ni),
        .jtag_tdo_o(jtag_tdo_o),
        .jtag_tdo_oe_o(jtag_tdo_oe_o),
        .debug_halted_o(debug_halted_o),
        .system_reset_ni_o(system_reset_ni),
        .core_reset_ni_o(core_reset_ni_o),
        .peripheral_reset_ni_o(peripheral_reset_ni_o),
        .peripheral_clock_enable_o(peripheral_clock_enable_o),
        .instruction_access_error_o(instruction_access_error_o),
        .data_access_error_o(data_access_error_o),
        .device_base_i(device_base),
        .device_mask_i(device_mask),
        .dma_host_i(dma_host_i),
        .dma_host_o(dma_host_o),
        .device_host_o(device_host_o),
        .device_host_i(device_host_i)
    );

    tlul_rom #(
        .DEPTH(ROM_WORDS),
        .BASE_ADDR(ROM_BASE),
        .INIT_FILE(BOOT_ROM_INIT_FILE)
    ) u_boot_rom (
        .clk_i(clk_i),
        .arst_ni(system_reset_ni),
        .host_i(device_host_o[0]),
        .device_o(device_host_i[0])
    );

    tlul_ram #(
        .DEPTH(RAM_WORDS),
        .BASE_ADDR(RAM_BASE)
    ) u_main_ram (
        .clk_i(clk_i),
        .arst_ni(system_reset_ni),
        .host_i(device_host_o[1]),
        .device_o(device_host_i[1])
    );

    tlul_tcm #(
        .DEPTH(TCM_WORDS),
        .BASE_ADDR(TCM_BASE)
    ) u_tcm (
        .clk_i(clk_i),
        .arst_ni(system_reset_ni),
        .host_i(device_host_o[2]),
        .device_o(device_host_i[2])
    );

    gpio u_gpio (
        .clk_i(clk_i),
        .arst_ni(peripheral_reset_ni_o),
        .host_i(device_host_o[3]),
        .device_o(device_host_i[3]),
        .gpio_out(gpio_out_o),
        .gpio_altfunc_o(gpio_altfunc_o)
    );

    timer u_timer (
        .clk_i(clk_i),
        .arst_ni(peripheral_reset_ni_o),
        .host_i(device_host_o[4]),
        .device_o(device_host_i[4]),
        .timer_interrupt(timer_irq_o)
    );

    uart_tlul u_uart (
        .clk_i(clk_i),
        .arst_ni(peripheral_reset_ni_o),
        .host_i(device_host_o[5]),
        .device_o(device_host_i[5]),
        .RX(uart_rx_i),
        .TX(uart_tx_o),
        .IRQ_TX(uart_tx_irq_o),
        .IRQ_RX(uart_rx_irq_o)
    );

    spi_engine #(
        .MASTER_MODE(1'b1)
    ) u_spi_master (
        .clk_i(clk_i),
        .arst_ni(peripheral_reset_ni_o),
        .host_i(device_host_o[6]),
        .device_o(device_host_i[6]),
        .IRQ(spi_irq_o),
        .SCLK(spi_sclk_o),
        .MOSI(spi_mosi_o),
        .MISO(spi_miso_i),
        .SS(spi_ss_n_o),
        .SLV_SCLK_I(1'b0),
        .SLV_CS_N_I(1'b1),
        .SLV_MOSI_I(1'b0),
        .SLV_MISO_O()
    );

    tlul_dma u_dma (
        .clk_i(clk_i),
        .arst_ni(system_reset_ni),
        .control_host_i(device_host_o[7]),
        .control_device_o(dma_control_rsp),
        .dma_host_o(dma_request),
        .dma_device_i(dma_host_o[0]),
        .irq_o(dma_irq_o)
    );
endmodule
