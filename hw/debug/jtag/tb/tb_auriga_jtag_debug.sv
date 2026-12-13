// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
`timescale 1ns/1ps

module tb_auriga_jtag_debug;
    localparam logic [4:0] IR_DMI = 5'h11;

    logic clk = 1'b0;
    logic arst_n = 1'b0;
    logic tck = 1'b0;
    logic tms = 1'b1;
    logic tdi = 1'b0;
    logic trst_n = 1'b0;
    logic tdo;
    logic tdo_oe;
    logic inst_req;
    logic [31:0] inst_addr;
    logic [31:0] inst_data;
    logic hart_halted;
    logic [31:0] hart_pc;
    logic halt_req;
    logic resume_req;
    logic [31:0] resume_pc;
    logic gpr_we;
    logic [4:0] gpr_addr;
    logic [31:0] gpr_wdata;
    logic [31:0] gpr_rdata;
    logic data_req;
    logic [31:0] data_addr;
    logic [31:0] data_wdata;
    logic [3:0] data_wstrb;
    logic data_valid;
    logic data_ren;
    logic data_wen;

    always #5 clk = ~clk;

    assign inst_data = (inst_addr == 32'b0) ? 32'h02A0_0293 : 32'h0000_0013;

    core u_core (
        .clk_i(clk),
        .arst_ni(arst_n),
        .debug_halt_req_i(halt_req),
        .debug_resume_i(resume_req),
        .debug_resume_pc_i(resume_pc),
        .debug_fetch_busy_i(1'b0),
        .debug_halted_o(hart_halted),
        .debug_pc_o(hart_pc),
        .debug_gpr_we_i(gpr_we),
        .debug_gpr_addr_i(gpr_addr),
        .debug_gpr_wdata_i(gpr_wdata),
        .debug_gpr_rdata_o(gpr_rdata),
        .irq_external_i(1'b0),
        .irq_timer_i(1'b0),
        .irq_software_i(1'b0),
        .inst_req_o(inst_req),
        .inst_grnt_i(inst_req),
        .inst_addr_o(inst_addr),
        .inst_data_i(inst_data),
        .inst_valid_i(inst_req),
        .data_mem_req_o(data_req),
        .data_mem_grnt_i(1'b1),
        .data_mem_addr_o(data_addr),
        .data_mem_rdata_i(32'b0),
        .data_mem_wdata_o(data_wdata),
        .data_mem_wstrb_o(data_wstrb),
        .data_mem_valid_o(data_valid),
        .data_mem_ren_o(data_ren),
        .data_mem_wen_o(data_wen)
    );

    auriga_jtag_debug dut (
        .clk_i(clk),
        .arst_ni(arst_n),
        .jtag_tck_i(tck),
        .jtag_tms_i(tms),
        .jtag_tdi_i(tdi),
        .jtag_trst_ni(trst_n),
        .jtag_tdo_o(tdo),
        .jtag_tdo_oe_o(tdo_oe),
        .hart_halted_i(hart_halted),
        .hart_pc_i(hart_pc),
        .hart_halt_req_o(halt_req),
        .hart_resume_o(resume_req),
        .hart_resume_pc_o(resume_pc),
        .hart_gpr_we_o(gpr_we),
        .hart_gpr_addr_o(gpr_addr),
        .hart_gpr_wdata_o(gpr_wdata),
        .hart_gpr_rdata_i(gpr_rdata)
    );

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

    // Records the first instruction-fetch address after the hart leaves the halted
    // state (the fetch PC is loaded with the resume address on that same edge).
    logic [31:0] resume_fetch_pc = '0;
    logic        resume_fetch_seen = 1'b0;
    always @(negedge hart_halted) begin
        #1;
        resume_fetch_pc = inst_addr;
        resume_fetch_seen = 1'b1;
    end

    logic [31:0] read_value;
    initial begin
        repeat (4) @(posedge clk);
        @(negedge clk);
        arst_n = 1'b1;
        trst_n = 1'b1;
        jtag_reset();
        select_dmi();

        write_dmi(7'h20, 32'h8000_0001);
        wait (hart_halted);

        write_dmi(7'h17, 32'h0022_1005);
        read_dmi(7'h10, read_value);
        if (read_value !== 32'h0000_002A)
            $fatal(1, "Abstract x5 read returned %08h", read_value);

        write_dmi(7'h10, 32'h1234_5678);
        write_dmi(7'h17, 32'h0023_1006);
        repeat (3) @(posedge clk);
        write_dmi(7'h17, 32'h0022_1006);
        read_dmi(7'h10, read_value);
        if (read_value !== 32'h1234_5678)
            $fatal(1, "Abstract x6 write failed: %08h", read_value);

        write_dmi(7'h17, 32'h0022_07B0);
        read_dmi(7'h10, read_value);
        if (read_value !== 32'h4000_00C3)
            $fatal(1, "Abstract dcsr read returned %08h", read_value);

        write_dmi(7'h17, 32'h0022_07B1);
        read_dmi(7'h10, read_value);
        if (read_value !== hart_pc)
            $fatal(1, "Abstract dpc read returned %08h", read_value);

        write_dmi(7'h10, 32'h0000_0300);
        write_dmi(7'h17, 32'h0023_07B1);
        write_dmi(7'h20, 32'h4000_0001);
        wait (!hart_halted);
        if (resume_pc != 32'h0000_0300)
            $fatal(1, "Resume PC was %08h instead of %08h",
                   resume_pc, 32'h0000_0300);
        // write_dmi waits several clocks after the resume, so the core has already
        // fetched further by now; check the address of the first fetch after resume.
        if (!resume_fetch_seen || resume_fetch_pc != 32'h0000_0300)
            $fatal(1, "Core resumed at %08h instead of %08h",
                   resume_fetch_pc, 32'h0000_0300);

        $display("AURIGA_JTAG_DEBUG_PASS");
        $finish;
    end

    initial begin
        #1000000;
        $fatal(1, "JTAG debug test timed out");
    end
endmodule
