// SPDX-License-Identifier: MIT
// Copyright (c) 2026 arkhan91
`timescale 1ns/1ps

module tb_auriga_asic_wrapper;
    localparam logic [23:0] EXPECTED_GPIO = 24'h00005A;

    logic clk = 1'b0;
    logic reset_n = 1'b0;
    tri1 [23:0] gpio_pad;
    tri flash_sck_pad;
    tri flash_mosi_pad;
    tri flash_miso_pad;
    tri flash_cs_n_pad;
    tri clk_pad;
    tri reset_n_pad;
    tri vdda_pad;
    tri vssa_pad;
    tri vccd_pad;
    tri vssd_pad;
    tri vddio_pad;
    tri vssio_pad;
    string firmware_file;

    assign clk_pad = clk;
    assign reset_n_pad = reset_n;
    assign gpio_pad[0] = u_dut.u_chip.gpio_altfunc ? 1'b0 : 1'bz;
    assign gpio_pad[1] = u_dut.u_chip.gpio_altfunc ? 1'b0 : 1'bz;
    assign gpio_pad[2] = u_dut.u_chip.gpio_altfunc ? 1'b1 : 1'bz;
    assign gpio_pad[3] = u_dut.u_chip.gpio_altfunc ? 1'b1 : 1'bz;
    assign flash_miso_pad = 1'b0;

    always #5 clk = ~clk;

    auriga_asic_wrapper u_dut (
        .gpio_pad_io(gpio_pad),
        .flash_sck_pad_io(flash_sck_pad),
        .flash_mosi_pad_io(flash_mosi_pad),
        .flash_miso_pad_io(flash_miso_pad),
        .flash_cs_n_pad_io(flash_cs_n_pad),
        .clk_pad_io(clk_pad),
        .reset_n_pad_io(reset_n_pad),
        .vdda_pad_io(vdda_pad),
        .vssa_pad_io(vssa_pad),
        .vccd_pad_io(vccd_pad),
        .vssd_pad_io(vssd_pad),
        .vddio_pad_io(vddio_pad),
        .vssio_pad_io(vssio_pad)
    );

    initial begin
        if (!$value$plusargs("firmware=%s", firmware_file))
            $fatal(1, "Pass +firmware=<path-to-soc_smoke.mem>");
        $readmemh(firmware_file,
                  u_dut.u_chip.u_soc.u_memory.u_boot_rom.u_rom.gen_rom.u_array.mem);

        repeat (5) @(posedge clk);
        #1;
        if (!u_dut.u_chip.gpio_altfunc ||
            u_dut.u_chip.jtag_tck !== 1'b0 ||
            u_dut.u_chip.jtag_tms !== 1'b0 ||
            u_dut.u_chip.jtag_tdi !== 1'b1 ||
            u_dut.u_chip.jtag_trst_n !== 1'b1)
            $fatal(1, "JTAG alternate-function GPIO pad routing failed");
        if (gpio_pad[6] !== 1'b1 || u_dut.pad_oe_n[6] !== 1'b0)
            $fatal(1, "UART TX alternate-function GPIO pad routing failed");
        @(negedge clk);
        reset_n = 1'b1;
    end

    always @(posedge clk) begin
        if (reset_n && gpio_pad === EXPECTED_GPIO) begin
            $display("AURIGA_ASIC_WRAPPER_SMOKE_PASS");
            $finish;
        end
        if (reset_n && u_dut.u_chip.u_soc.instruction_access_error_o)
            $fatal(1, "ASIC wrapper firmware instruction access was denied at PC %08h (GPIO=%08h, mux=%b, data_error=%b)",
                   u_dut.u_chip.u_soc.u_platform.u_core_complex.inst_addr,
                   u_dut.u_chip.gpio_out,
                   u_dut.u_chip.gpio_altfunc,
                   u_dut.u_chip.u_soc.data_access_error_o);
    end

    initial begin
        #2000000;
        $fatal(1, "Auriga ASIC wrapper smoke timed out: gpio=%h", gpio_pad);
    end
endmodule
