// SPDX-License-Identifier: MIT
// Copyright (c) 2026 arkhan91
//
// ASIC top level: the Sky130 pad ring around the technology-independent
// auriga_chip. This file adds the physical layer and nothing else: pad cells,
// power and ground pads, and the connection of each chip pad index (see
// auriga_chip_pkg) to its pad cell. All logic lives in hw/auriga.
//
// With AURIGA_USE_SKY130_IO defined (the ASIC flow) the Sky130 EF I/O macros are
// instantiated. Without it, simple behavioral tri-state models stand in for the
// pads so the same top can be simulated.
module auriga_asic_wrapper #(
    parameter string BOOT_ROM_INIT_FILE = ""
) (
    inout  wire [23:0] gpio_pad_io,
    inout  wire        flash_sck_pad_io,
    inout  wire        flash_mosi_pad_io,
    inout  wire        flash_miso_pad_io,
    inout  wire        flash_cs_n_pad_io,
    inout  wire        clk_pad_io,
    inout  wire        reset_n_pad_io,
    inout  wire        vdda_pad_io,
    inout  wire        vssa_pad_io,
    inout  wire        vccd_pad_io,
    inout  wire        vssd_pad_io,
    inout  wire        vddio_pad_io,
    inout  wire        vssio_pad_io
);
    import auriga_chip_pkg::*;

    // The pin list above is literal so pin-order and constraint tooling can read
    // it; keep it in step with the chip's pad list.
    initial begin
        if (NUM_GPIO_PADS != 24 || NUM_PADS != 30)
            $fatal(1, "auriga_asic_wrapper pins do not match auriga_chip_pkg");
    end

    logic [NUM_PADS-1:0] pad_in;
    logic [NUM_PADS-1:0] pad_out;
    logic [NUM_PADS-1:0] pad_oe_n;

    auriga_chip #(
        .BOOT_ROM_INIT_FILE(BOOT_ROM_INIT_FILE)
    ) u_chip (
        .pad_in_i(pad_in),
        .pad_out_o(pad_out),
        .pad_oe_ni_o(pad_oe_n)
    );

`ifdef AURIGA_USE_SKY130_IO
    wire VPWR;
    wire VGND;
    wire vdda;
    wire vssa;
    wire vddio;
    wire vssio;
    // Keep the two Sky130 analog buses distinct. Shorting them changes the
    // pad-ring netlist and is not required for the digital Auriga chip.
    wire pad_analog_a;
    wire pad_analog_b;

`define AURIGA_SKY130_IO_PAD(NAME, PADNET, INDEX) \
    sky130_ef_io__gpiov2_pad_wrapped NAME ( \
        .OUT(pad_out[INDEX]), \
        .OE_N(pad_oe_n[INDEX]), \
        .HLD_H_N(1'b1), \
        .ENABLE_H(1'b0), \
        .ENABLE_INP_H(1'b0), \
        .ENABLE_VDDA_H(1'b0), \
        .ENABLE_VSWITCH_H(1'b0), \
        .ENABLE_VDDIO(1'b1), \
        .INP_DIS(1'b0), \
        .IB_MODE_SEL(1'b0), \
        .VTRIP_SEL(1'b0), \
        .SLOW(1'b0), \
        .HLD_OVR(1'b0), \
        .ANALOG_EN(1'b0), \
        .ANALOG_SEL(1'b0), \
        .ANALOG_POL(1'b0), \
        .DM(3'b110), \
        .PAD(PADNET), \
        .PAD_A_NOESD_H(), \
        .PAD_A_ESD_0_H(), \
        .PAD_A_ESD_1_H(), \
        .AMUXBUS_A(pad_analog_a), \
        .AMUXBUS_B(pad_analog_b), \
        .VDDIO(vddio), \
        .VDDIO_Q(vddio), \
        .VDDA(vdda), \
        .VCCD(VPWR), \
        .VSWITCH(vddio), \
        .VCCHIB(VPWR), \
        .VSSA(vssa), \
        .VSSD(VGND), \
        .VSSIO_Q(vssio), \
        .VSSIO(vssio), \
        .IN(pad_in[INDEX]), \
        .IN_H(), \
        .TIE_HI_ESD(), \
        .TIE_LO_ESD() \
    );

    `AURIGA_SKY130_IO_PAD(u_gpio_pad_00, gpio_pad_io[0], 0)
    `AURIGA_SKY130_IO_PAD(u_gpio_pad_01, gpio_pad_io[1], 1)
    `AURIGA_SKY130_IO_PAD(u_gpio_pad_02, gpio_pad_io[2], 2)
    `AURIGA_SKY130_IO_PAD(u_gpio_pad_03, gpio_pad_io[3], 3)
    `AURIGA_SKY130_IO_PAD(u_gpio_pad_04, gpio_pad_io[4], 4)
    `AURIGA_SKY130_IO_PAD(u_gpio_pad_05, gpio_pad_io[5], 5)
    `AURIGA_SKY130_IO_PAD(u_gpio_pad_06, gpio_pad_io[6], 6)
    `AURIGA_SKY130_IO_PAD(u_gpio_pad_07, gpio_pad_io[7], 7)
    `AURIGA_SKY130_IO_PAD(u_gpio_pad_08, gpio_pad_io[8], 8)
    `AURIGA_SKY130_IO_PAD(u_gpio_pad_09, gpio_pad_io[9], 9)
    `AURIGA_SKY130_IO_PAD(u_gpio_pad_10, gpio_pad_io[10], 10)
    `AURIGA_SKY130_IO_PAD(u_gpio_pad_11, gpio_pad_io[11], 11)
    `AURIGA_SKY130_IO_PAD(u_gpio_pad_12, gpio_pad_io[12], 12)
    `AURIGA_SKY130_IO_PAD(u_gpio_pad_13, gpio_pad_io[13], 13)
    `AURIGA_SKY130_IO_PAD(u_gpio_pad_14, gpio_pad_io[14], 14)
    `AURIGA_SKY130_IO_PAD(u_gpio_pad_15, gpio_pad_io[15], 15)
    `AURIGA_SKY130_IO_PAD(u_gpio_pad_16, gpio_pad_io[16], 16)
    `AURIGA_SKY130_IO_PAD(u_gpio_pad_17, gpio_pad_io[17], 17)
    `AURIGA_SKY130_IO_PAD(u_gpio_pad_18, gpio_pad_io[18], 18)
    `AURIGA_SKY130_IO_PAD(u_gpio_pad_19, gpio_pad_io[19], 19)
    `AURIGA_SKY130_IO_PAD(u_gpio_pad_20, gpio_pad_io[20], 20)
    `AURIGA_SKY130_IO_PAD(u_gpio_pad_21, gpio_pad_io[21], 21)
    `AURIGA_SKY130_IO_PAD(u_gpio_pad_22, gpio_pad_io[22], 22)
    `AURIGA_SKY130_IO_PAD(u_gpio_pad_23, gpio_pad_io[23], 23)

    `AURIGA_SKY130_IO_PAD(u_flash_sck_pad, flash_sck_pad_io, PAD_FLASH_SCK)
    `AURIGA_SKY130_IO_PAD(u_flash_mosi_pad, flash_mosi_pad_io, PAD_FLASH_MOSI)
    `AURIGA_SKY130_IO_PAD(u_flash_miso_pad, flash_miso_pad_io, PAD_FLASH_MISO)
    `AURIGA_SKY130_IO_PAD(u_flash_cs_n_pad, flash_cs_n_pad_io, PAD_FLASH_CS_N)
    `AURIGA_SKY130_IO_PAD(u_clk_pad, clk_pad_io, PAD_CLK)
    `AURIGA_SKY130_IO_PAD(u_reset_n_pad, reset_n_pad_io, PAD_RESET_N)

`undef AURIGA_SKY130_IO_PAD

    sky130_ef_io__vdda_hvc_clamped_pad u_vdda_pad (
        .VDDA_PAD(vdda_pad_io),
        .AMUXBUS_A(pad_analog_a),
        .AMUXBUS_B(pad_analog_b),
        .VDDIO(vddio),
        .VDDIO_Q(vddio),
        .VDDA(vdda),
        .VSWITCH(vddio),
        .VCCHIB(VPWR),
        .VSSA(vssa),
        .VCCD(VPWR),
        .VSSD(VGND),
        .VSSIO(vssio),
        .VSSIO_Q(vssio)
    );
    sky130_ef_io__vssa_hvc_clamped_pad u_vssa_pad (
        .VSSA_PAD(vssa_pad_io),
        .AMUXBUS_A(pad_analog_a),
        .AMUXBUS_B(pad_analog_b),
        .VDDIO(vddio),
        .VDDIO_Q(vddio),
        .VDDA(vdda),
        .VSWITCH(vddio),
        .VCCHIB(VPWR),
        .VSSA(vssa),
        .VCCD(VPWR),
        .VSSD(VGND),
        .VSSIO(vssio),
        .VSSIO_Q(vssio)
    );
    sky130_ef_io__vccd_lvc_clamped_pad u_vccd_pad (
        .VCCD_PAD(vccd_pad_io),
        .AMUXBUS_A(pad_analog_a),
        .AMUXBUS_B(pad_analog_b),
        .VDDIO(vddio),
        .VDDIO_Q(vddio),
        .VDDA(vdda),
        .VCCD(VPWR),
        .VSWITCH(vddio),
        .VCCHIB(VPWR),
        .VSSA(vssa),
        .VSSD(VGND),
        .VSSIO(vssio),
        .VSSIO_Q(vssio)
    );
    sky130_ef_io__vssd_lvc_clamped_pad u_vssd_pad (
        .VSSD_PAD(vssd_pad_io),
        .AMUXBUS_A(pad_analog_a),
        .AMUXBUS_B(pad_analog_b),
        .VDDIO(vddio),
        .VDDIO_Q(vddio),
        .VDDA(vdda),
        .VCCD(VPWR),
        .VSWITCH(vddio),
        .VCCHIB(VPWR),
        .VSSA(vssa),
        .VSSD(VGND),
        .VSSIO(vssio),
        .VSSIO_Q(vssio)
    );
    sky130_ef_io__vddio_hvc_clamped_pad u_vddio_pad (
        .VDDIO_PAD(vddio_pad_io),
        .AMUXBUS_A(pad_analog_a),
        .AMUXBUS_B(pad_analog_b),
        .VDDIO(vddio),
        .VDDIO_Q(vddio),
        .VDDA(vdda),
        .VSWITCH(vddio),
        .VCCHIB(VPWR),
        .VSSA(vssa),
        .VCCD(VPWR),
        .VSSD(VGND),
        .VSSIO(vssio),
        .VSSIO_Q(vssio)
    );
    sky130_ef_io__vssio_hvc_clamped_pad u_vssio_pad (
        .VSSIO_PAD(vssio_pad_io),
        .AMUXBUS_A(pad_analog_a),
        .AMUXBUS_B(pad_analog_b),
        .VDDIO(vddio),
        .VDDIO_Q(vddio),
        .VDDA(vdda),
        .VSWITCH(vddio),
        .VCCHIB(VPWR),
        .VSSA(vssa),
        .VCCD(VPWR),
        .VSSD(VGND),
        .VSSIO(vssio),
        .VSSIO_Q(vssio)
    );
`else
    // Behavioral pad models for simulation: tri-state drivers and level sensing.
    for (genvar pin = 0; pin < NUM_GPIO_PADS; pin++) begin : gen_gpio_pad_model
        assign gpio_pad_io[pin] = pad_oe_n[pin] ? 1'bz : pad_out[pin];
        assign pad_in[pin] = gpio_pad_io[pin];
    end

    assign flash_sck_pad_io = pad_oe_n[PAD_FLASH_SCK] ? 1'bz : pad_out[PAD_FLASH_SCK];
    assign flash_mosi_pad_io = pad_oe_n[PAD_FLASH_MOSI] ? 1'bz : pad_out[PAD_FLASH_MOSI];
    assign flash_miso_pad_io = pad_oe_n[PAD_FLASH_MISO] ? 1'bz : pad_out[PAD_FLASH_MISO];
    assign flash_cs_n_pad_io = pad_oe_n[PAD_FLASH_CS_N] ? 1'bz : pad_out[PAD_FLASH_CS_N];
    assign clk_pad_io = pad_oe_n[PAD_CLK] ? 1'bz : pad_out[PAD_CLK];
    assign reset_n_pad_io = pad_oe_n[PAD_RESET_N] ? 1'bz : pad_out[PAD_RESET_N];
    assign pad_in[PAD_FLASH_SCK] = flash_sck_pad_io;
    assign pad_in[PAD_FLASH_MOSI] = flash_mosi_pad_io;
    assign pad_in[PAD_FLASH_MISO] = flash_miso_pad_io;
    assign pad_in[PAD_FLASH_CS_N] = flash_cs_n_pad_io;
    assign pad_in[PAD_CLK] = clk_pad_io;
    assign pad_in[PAD_RESET_N] = reset_n_pad_io;
`endif
endmodule : auriga_asic_wrapper
