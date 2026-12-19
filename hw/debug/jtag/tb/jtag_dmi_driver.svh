// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// JTAG/DMI driver tasks shared by the debug test benches. Include it inside a module
// that declares `clk`, `tck`, `tms`, `tdi` and `tdo` (the JTAG pins and the SoC
// clock). It drives the pins the way a debugger does and uses the standard Debug
// Module 0.13 register addresses.
//
//   write_dmi / read_dmi / expect_dmi     raw DMI access
//   read_abstract / write_abstract        register, CSR, dcsr and dpc access
//   sba_write32 / sba_read32 / sba_wait   system bus access, 32-bit
//   expect_cmderr / expect_sberror        error checks that also clear the error

    localparam logic [4:0] IR_DMI = 5'h11;

    localparam logic [6:0] DMI_DATA0      = 7'h04;
    localparam logic [6:0] DMI_DMCONTROL  = 7'h10;
    localparam logic [6:0] DMI_DMSTATUS   = 7'h11;
    localparam logic [6:0] DMI_ABSTRACTCS = 7'h16;
    localparam logic [6:0] DMI_COMMAND    = 7'h17;
    localparam logic [6:0] DMI_SBCS       = 7'h38;
    localparam logic [6:0] DMI_SBADDRESS0 = 7'h39;
    localparam logic [6:0] DMI_SBDATA0    = 7'h3C;
    localparam logic [6:0] DMI_HALTSUM0   = 7'h40;

    task automatic jtag_cycle(input logic tms_value, input logic tdi_value,
                              output logic tdo_value);
        begin
            tms = tms_value;
            tdi = tdi_value;
            #2;
            tdo_value = tdo;
            tck = 1'b1;
            #3;
            tck = 1'b0;
            #2;
        end
    endtask

    task automatic jtag_reset;
        logic unused_tdo;
        begin
            repeat (6) jtag_cycle(1'b1, 1'b0, unused_tdo);
            jtag_cycle(1'b0, 1'b0, unused_tdo);
        end
    endtask

    task automatic select_dmi;
        logic unused_tdo;
        begin
            jtag_cycle(1'b1, 1'b0, unused_tdo);
            jtag_cycle(1'b1, 1'b0, unused_tdo);
            jtag_cycle(1'b0, 1'b0, unused_tdo);
            jtag_cycle(1'b0, 1'b0, unused_tdo);
            for (int bit_index = 0; bit_index < 5; bit_index++)
                jtag_cycle(bit_index == 4, IR_DMI[bit_index], unused_tdo);
            jtag_cycle(1'b1, 1'b0, unused_tdo);
            jtag_cycle(1'b0, 1'b0, unused_tdo);
        end
    endtask

    task automatic scan_dmi(input logic [40:0] tx,
                            output logic [40:0] rx);
        logic sampled_tdo;
        begin
            rx = '0;
            jtag_cycle(1'b1, 1'b0, sampled_tdo);
            jtag_cycle(1'b0, 1'b0, sampled_tdo);
            jtag_cycle(1'b0, 1'b0, sampled_tdo);
            for (int bit_index = 0; bit_index < 41; bit_index++) begin
                jtag_cycle(bit_index == 40, tx[bit_index], sampled_tdo);
                rx[bit_index] = sampled_tdo;
            end
            jtag_cycle(1'b1, 1'b0, sampled_tdo);
            jtag_cycle(1'b0, 1'b0, sampled_tdo);
        end
    endtask

    task automatic write_dmi(input logic [6:0] address,
                             input logic [31:0] value);
        logic [40:0] ignored_response;
        begin
            scan_dmi({address, value, 2'b10}, ignored_response);
            repeat (12) @(posedge clk);
        end
    endtask

    task automatic read_dmi(input logic [6:0] address,
                            output logic [31:0] value);
        logic [40:0] ignored_response;
        logic [40:0] response;
        begin
            scan_dmi({address, 32'b0, 2'b01}, ignored_response);
            repeat (12) @(posedge clk);
            scan_dmi(41'b0, response);
            if (response[1:0] != 2'b00)
                $fatal(1, "DMI read failed at address %02h (op %b)",
                       address, response[1:0]);
            value = response[33:2];
        end
    endtask

    task automatic expect_dmi(input logic [6:0] address, input logic [31:0] expected,
                              input string what);
        logic [31:0] value;
        begin
            read_dmi(address, value);
            if (value !== expected)
                $fatal(1, "%s: DMI %02h read %08h, expected %08h", what, address, value, expected);
        end
    endtask

    // Abstract register access: command word for a 32-bit transfer.
    function automatic logic [31:0] access_reg(input logic write, input logic [15:0] regno);
        return {8'd0, 1'b0, 3'd2, 1'b0, 1'b0, 1'b1, write, regno};
    endfunction

    task automatic read_abstract(input logic [15:0] regno, output logic [31:0] value);
        write_dmi(DMI_COMMAND, access_reg(1'b0, regno));
        read_dmi(DMI_DATA0, value);
    endtask

    task automatic write_abstract(input logic [15:0] regno, input logic [31:0] value);
        write_dmi(DMI_DATA0, value);
        write_dmi(DMI_COMMAND, access_reg(1'b1, regno));
        repeat (3) @(posedge clk);
    endtask

    task automatic expect_cmderr(input logic [2:0] expected, input string what);
        logic [31:0] value;
        begin
            read_dmi(DMI_ABSTRACTCS, value);
            if (value[10:8] !== expected)
                $fatal(1, "%s: cmderr %0d, expected %0d", what, value[10:8], expected);
            if (expected != 0)
                write_dmi(DMI_ABSTRACTCS, 32'h0000_0700);
        end
    endtask

    task automatic sba_wait;
        logic [31:0] value;
        int unsigned polls;
        begin
            polls = 0;
            do begin
                read_dmi(DMI_SBCS, value);
                polls++;
            end while (value[21] && polls < 100);
            if (value[21])
                $fatal(1, "SBA stayed busy");
        end
    endtask

    task automatic expect_sberror(input logic [2:0] expected, input string what);
        logic [31:0] value;
        begin
            sba_wait();
            read_dmi(DMI_SBCS, value);
            if (value[14:12] !== expected)
                $fatal(1, "%s: sberror %0d, expected %0d", what, value[14:12], expected);
            if (expected != 0)
                write_dmi(DMI_SBCS, {17'b0, 3'b111, 12'b0} | (value & 32'h001F_8000));
        end
    endtask

    // 32-bit system bus write; fails the test on a bus error.
    task automatic sba_write32(input logic [31:0] address, input logic [31:0] value);
        begin
            write_dmi(DMI_SBCS, 32'h0004_0000);
            write_dmi(DMI_SBADDRESS0, address);
            write_dmi(DMI_SBDATA0, value);
            expect_sberror(3'd0, $sformatf("SBA write to %08h", address));
        end
    endtask

    // 32-bit system bus read; fails the test on a bus error.
    task automatic sba_read32(input logic [31:0] address, output logic [31:0] value);
        begin
            write_dmi(DMI_SBCS, 32'h0014_0000);
            write_dmi(DMI_SBADDRESS0, address);
            expect_sberror(3'd0, $sformatf("SBA read of %08h", address));
            read_dmi(DMI_SBDATA0, value);
        end
    endtask
