// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
`timescale 1ns/1ps

// JTAG debug regression: TAP + Debug Module + core, with a small TileLink memory on the
// system bus access port. Everything goes through the JTAG pins and standard DMI
// addresses, as a debugger such as OpenOCD would drive it.
module tb_auriga_jtag_debug;
    import tlul_pkg::*;

    localparam logic [31:0] EBREAK_ADDR = 32'h0000_0040;
    localparam logic [31:0] RAM_BASE    = 32'h2000_0000;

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
    logic step_req;
    logic ebreakm;
    logic gpr_we;
    logic [4:0] gpr_addr;
    logic [31:0] gpr_wdata;
    logic [31:0] gpr_rdata;
    logic csr_req;
    logic csr_we;
    logic [11:0] csr_addr;
    logic [31:0] csr_wdata;
    logic [31:0] csr_rdata;
    logic csr_exists;
    logic data_req;
    logic [31:0] data_addr;
    logic [31:0] data_wdata;
    logic [3:0] data_wstrb;
    logic data_valid;
    logic data_ren;
    logic data_wen;

    tl_h2d_t sba_h2d;
    tl_d2h_t sba_d2h;

    always #5 clk = ~clk;

    always_comb begin
        if (inst_addr == 32'b0)
            inst_data = 32'h02A0_0293;                // addi x5, x0, 42
        else if (inst_addr == EBREAK_ADDR)
            inst_data = 32'h0010_0073;                // ebreak
        else
            inst_data = 32'h0000_0013;                // nop
    end

    core u_core (
        .clk_i(clk),
        .arst_ni(arst_n),
        .debug_halt_req_i(halt_req),
        .debug_resume_i(resume_req),
        .debug_resume_pc_i(resume_pc),
        .debug_step_i(step_req),
        .debug_ebreakm_i(ebreakm),
        .debug_fetch_busy_i(1'b0),
        .debug_halted_o(hart_halted),
        .debug_pc_o(hart_pc),
        .debug_gpr_we_i(gpr_we),
        .debug_gpr_addr_i(gpr_addr),
        .debug_gpr_wdata_i(gpr_wdata),
        .debug_gpr_rdata_o(gpr_rdata),
        .debug_csr_req_i(csr_req),
        .debug_csr_we_i(csr_we),
        .debug_csr_addr_i(csr_addr),
        .debug_csr_wdata_i(csr_wdata),
        .debug_csr_rdata_o(csr_rdata),
        .debug_csr_exists_o(csr_exists),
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
        .hart_step_o(step_req),
        .hart_ebreakm_o(ebreakm),
        .hart_gpr_we_o(gpr_we),
        .hart_gpr_addr_o(gpr_addr),
        .hart_gpr_wdata_o(gpr_wdata),
        .hart_gpr_rdata_i(gpr_rdata),
        .hart_csr_req_o(csr_req),
        .hart_csr_we_o(csr_we),
        .hart_csr_addr_o(csr_addr),
        .hart_csr_wdata_o(csr_wdata),
        .hart_csr_rdata_i(csr_rdata),
        .hart_csr_exists_i(csr_exists),
        .sba_tl_o(sba_h2d),
        .sba_tl_i(sba_d2h)
    );

    // ------------------------------------------------------------------
    // TileLink RAM on the system bus: 64 words at RAM_BASE, any other address is
    // denied. `sba_latency` extra cycles delay each response.
    // ------------------------------------------------------------------
    logic [31:0] sba_ram [64];
    int unsigned sba_latency = 4;
    logic        rsp_pending_q;
    int unsigned rsp_delay_q;
    tl_d_chan_t  rsp_q;

    assign sba_d2h.a_ready = !rsp_pending_q;
    assign sba_d2h.d_valid = rsp_pending_q && rsp_delay_q == 0;
    assign sba_d2h.d = rsp_q;

    always_ff @(posedge clk or negedge arst_n) begin
        if (!arst_n) begin
            rsp_pending_q <= 1'b0;
            rsp_delay_q <= 0;
            rsp_q <= '0;
        end else if (sba_h2d.a_valid && sba_d2h.a_ready) begin
            rsp_pending_q <= 1'b1;
            rsp_delay_q <= sba_latency;
            rsp_q <= '0;
            rsp_q.source <= sba_h2d.a.source;
            rsp_q.size <= sba_h2d.a.size;
            if (sba_h2d.a.address[31:8] != RAM_BASE[31:8]) begin
                rsp_q.opcode <= (sba_h2d.a.opcode == TL_A_GET) ? TL_D_ACCESS_ACK_DATA : TL_D_ACCESS_ACK;
                rsp_q.denied <= 1'b1;
            end else if (sba_h2d.a.opcode == TL_A_GET) begin
                rsp_q.opcode <= TL_D_ACCESS_ACK_DATA;
                rsp_q.data <= sba_ram[sba_h2d.a.address[7:2]];
            end else begin
                rsp_q.opcode <= TL_D_ACCESS_ACK;
                for (int lane = 0; lane < 4; lane++)
                    if (sba_h2d.a.mask[lane])
                        sba_ram[sba_h2d.a.address[7:2]][lane*8 +: 8] <= sba_h2d.a.data[lane*8 +: 8];
            end
        end else if (rsp_pending_q) begin
            if (rsp_delay_q != 0)
                rsp_delay_q <= rsp_delay_q - 1;
            else if (sba_h2d.d_ready)
                rsp_pending_q <= 1'b0;
        end
    end

    // ------------------------------------------------------------------
    // JTAG / DMI driver (shared with the SoC-level debug test)
    // ------------------------------------------------------------------
`include "jtag_dmi_driver.svh"

    // The hart's debug-halt entries, to tell "still halted from before" from "halted again".
    int unsigned halt_events = 0;
    always @(posedge hart_halted) halt_events++;

    // Records the first instruction-fetch address after the hart leaves the halted
    // state (the fetch PC is loaded with the resume address on that same edge).
    logic [31:0] resume_fetch_pc = '0;
    logic        resume_fetch_seen = 1'b0;
    always @(negedge hart_halted) begin
        #1;
        resume_fetch_pc = inst_addr;
        resume_fetch_seen = 1'b1;
    end

    task automatic wait_next_halt(input int unsigned events_before, input string what);
        int unsigned guard;
        begin
            guard = 0;
            while ((halt_events == events_before || !hart_halted) && guard < 2000) begin
                @(posedge clk);
                guard++;
            end
            if (halt_events == events_before || !hart_halted)
                $fatal(1, "%s: hart did not halt again", what);
            repeat (4) @(posedge clk);
        end
    endtask

    logic [31:0] read_value;
    logic [31:0] saved_pc;
    int unsigned events_before;

    initial begin
        for (int i = 0; i < 64; i++)
            sba_ram[i] = 32'hC0DE_0000 + i;

        repeat (4) @(posedge clk);
        @(negedge clk);
        arst_n = 1'b1;
        trst_n = 1'b1;
        jtag_reset();
        select_dmi();

        // ---- Debug Module basics --------------------------------------
        expect_dmi(DMI_DMSTATUS, 32'h0000_0C82, "dmstatus before dmactive (running)");
        write_dmi(DMI_DMCONTROL, 32'h0000_0001);
        expect_dmi(DMI_DMCONTROL, 32'h0000_0001, "dmcontrol");
        expect_dmi(DMI_ABSTRACTCS, 32'h0000_0001, "abstractcs (1 data register, no progbuf)");
        expect_dmi(7'h20, 32'h0, "unimplemented register reads zero");
        write_dmi(7'h20, 32'hFFFF_FFFF);
        expect_dmi(DMI_HALTSUM0, 32'h0, "haltsum0 while running");

        write_dmi(DMI_DMCONTROL, 32'h8000_0001);
        wait (hart_halted);
        write_dmi(DMI_DMCONTROL, 32'h0000_0001);
        expect_dmi(DMI_DMSTATUS, 32'h0000_0382, "dmstatus halted");
        expect_dmi(DMI_HALTSUM0, 32'h1, "haltsum0 halted");

        // ---- General registers ----------------------------------------
        read_abstract(16'h1005, read_value);
        if (read_value !== 32'h0000_002A)
            $fatal(1, "Abstract x5 read returned %08h", read_value);

        write_abstract(16'h1006, 32'h1234_5678);
        read_abstract(16'h1006, read_value);
        if (read_value !== 32'h1234_5678)
            $fatal(1, "Abstract x6 write failed: %08h", read_value);

        // ---- dcsr, dpc and CSRs ---------------------------------------
        read_abstract(16'h07B0, read_value);
        if (read_value !== 32'h4000_00C3)
            $fatal(1, "Abstract dcsr read returned %08h", read_value);

        read_abstract(16'h07B1, read_value);
        if (read_value !== hart_pc)
            $fatal(1, "Abstract dpc read returned %08h", read_value);

        write_abstract(16'h0340, 32'hA5A5_5A5A);                 // mscratch
        read_abstract(16'h0340, read_value);
        if (read_value !== 32'hA5A5_5A5A)
            $fatal(1, "Abstract mscratch read returned %08h", read_value);
        read_abstract(16'h0F14, read_value);                     // mhartid
        if (read_value !== 32'h0)
            $fatal(1, "Abstract mhartid read returned %08h", read_value);
        read_abstract(16'h0301, read_value);                     // misa
        if (read_value[31:30] !== 2'b01)
            $fatal(1, "Abstract misa read returned %08h", read_value);
        expect_cmderr(3'd0, "after valid commands");

        write_dmi(DMI_COMMAND, access_reg(1'b0, 16'h07FF));      // CSR that does not exist
        expect_cmderr(3'd2, "nonexistent CSR");
        write_dmi(DMI_DATA0, 32'h1);
        write_dmi(DMI_COMMAND, access_reg(1'b1, 16'h0F14));      // write to read-only CSR
        expect_cmderr(3'd2, "write to read-only CSR");
        write_dmi(DMI_COMMAND, {8'd0, 1'b0, 3'd3, 1'b0, 1'b0, 1'b1, 1'b0, 16'h1005}); // 64-bit
        expect_cmderr(3'd2, "unsupported access size");

        // ---- Single step ----------------------------------------------
        read_abstract(16'h07B1, saved_pc);
        write_abstract(16'h07B0, 32'h0000_0004);                 // dcsr.step = 1
        read_abstract(16'h07B0, read_value);
        if (read_value !== 32'h0000_00C7 + 32'h4000_0000)
            $fatal(1, "dcsr.step not set: %08h", read_value);
        events_before = halt_events;
        write_dmi(DMI_DMCONTROL, 32'h4000_0001);
        wait_next_halt(events_before, "single step");
        read_abstract(16'h07B1, read_value);
        if (read_value !== saved_pc + 4)
            $fatal(1, "step: dpc=%08h expected %08h", read_value, saved_pc + 4);
        read_abstract(16'h07B0, read_value);
        if (read_value !== 32'h4000_0107)
            $fatal(1, "step: dcsr=%08h expected cause 4 (step)", read_value);
        for (int index = 0; index < 3; index++) begin
            read_abstract(16'h07B1, saved_pc);
            events_before = halt_events;
            write_dmi(DMI_DMCONTROL, 32'h4000_0001);
            wait_next_halt(events_before, "repeated step");
            read_abstract(16'h07B1, read_value);
            if (read_value !== saved_pc + 4)
                $fatal(1, "repeated step %0d: dpc=%08h expected %08h", index, read_value, saved_pc + 4);
        end

        // ---- ebreak halts into debug when dcsr.ebreakm is set ------------
        write_abstract(16'h07B0, 32'h0000_8000);                 // ebreakm = 1, step = 0
        write_abstract(16'h07B1, EBREAK_ADDR);
        events_before = halt_events;
        write_dmi(DMI_DMCONTROL, 32'h4000_0001);
        wait_next_halt(events_before, "ebreak");
        read_abstract(16'h07B1, read_value);
        if (read_value !== EBREAK_ADDR)
            $fatal(1, "ebreak: dpc=%08h expected %08h", read_value, EBREAK_ADDR);
        read_abstract(16'h07B0, read_value);
        if (read_value !== 32'h4000_8043)
            $fatal(1, "ebreak: dcsr=%08h expected cause 1 (ebreak)", read_value);
        write_abstract(16'h07B0, 32'h0000_0000);

        // ---- System bus access ----------------------------------------
        expect_dmi(DMI_SBCS, 32'h2004_0407, "sbcs reset value");

        write_dmi(DMI_SBCS, 32'h0004_0000);                      // 32-bit accesses
        write_dmi(DMI_SBADDRESS0, RAM_BASE + 32'h10);
        write_dmi(DMI_SBDATA0, 32'hDEAD_BEEF);
        expect_sberror(3'd0, "SBA word write");
        if (sba_ram[4] !== 32'hDEAD_BEEF)
            $fatal(1, "SBA write landed %08h", sba_ram[4]);

        write_dmi(DMI_SBCS, 32'h0014_0000);                      // read on address
        write_dmi(DMI_SBADDRESS0, RAM_BASE + 32'h10);
        expect_sberror(3'd0, "SBA word read");
        expect_dmi(DMI_SBDATA0, 32'hDEAD_BEEF, "SBA word read data");

        // Auto-increment with read-on-data streams consecutive words.
        write_dmi(DMI_SBCS, 32'h0015_8000);
        write_dmi(DMI_SBADDRESS0, RAM_BASE);
        for (int word = 0; word < 4; word++) begin
            sba_wait();
            expect_dmi(DMI_SBDATA0, 32'hC0DE_0000 + word, "SBA streaming read");
        end
        sba_wait();
        expect_dmi(DMI_SBADDRESS0, RAM_BASE + 32'h14, "SBA address after streaming");
        write_dmi(DMI_SBCS, 32'h0004_0000);

        // Byte and halfword accesses select the right lanes.
        write_dmi(DMI_SBCS, 32'h0000_0000);                      // 8-bit
        write_dmi(DMI_SBADDRESS0, RAM_BASE + 32'h21);
        write_dmi(DMI_SBDATA0, 32'h0000_00AB);
        expect_sberror(3'd0, "SBA byte write");
        if (sba_ram[8] !== 32'hC0DE_AB08)
            $fatal(1, "SBA byte write landed %08h", sba_ram[8]);
        write_dmi(DMI_SBCS, 32'h0012_0000);                      // 16-bit read on address
        write_dmi(DMI_SBADDRESS0, RAM_BASE + 32'h22);
        expect_sberror(3'd0, "SBA halfword read");
        expect_dmi(DMI_SBDATA0, 32'h0000_C0DE, "SBA halfword read data");
        write_dmi(DMI_SBCS, 32'h0002_0000);                      // 16-bit write
        write_dmi(DMI_SBADDRESS0, RAM_BASE + 32'h20);
        write_dmi(DMI_SBDATA0, 32'h0000_1234);
        expect_sberror(3'd0, "SBA halfword write");
        if (sba_ram[8] !== 32'hC0DE_1234)
            $fatal(1, "SBA halfword write landed %08h", sba_ram[8]);

        // Errors: denied address, misalignment, unsupported size, busy.
        write_dmi(DMI_SBCS, 32'h0014_0000);
        write_dmi(DMI_SBADDRESS0, 32'h3000_0000);
        expect_sberror(3'd2, "SBA denied address");
        write_dmi(DMI_SBADDRESS0, RAM_BASE + 32'h2);
        expect_sberror(3'd3, "SBA misaligned word");
        write_dmi(DMI_SBCS, 32'h001C_0000);                      // sbaccess = 6, read on address
        write_dmi(DMI_SBADDRESS0, RAM_BASE);
        expect_sberror(3'd4, "SBA unsupported size");

        sba_latency = 150;   // longer than two DMI scans, so the second write finds the bus busy
        write_dmi(DMI_SBCS, 32'h0004_0000);
        write_dmi(DMI_SBADDRESS0, RAM_BASE + 32'h30);
        write_dmi(DMI_SBDATA0, 32'h1111_1111);
        write_dmi(DMI_SBDATA0, 32'h2222_2222);                   // while the first is in flight
        read_dmi(DMI_SBCS, read_value);
        if (!read_value[22] || !read_value[21])
            $fatal(1, "SBA busy error missing: sbcs=%08h", read_value);
        sba_wait();
        write_dmi(DMI_SBCS, 32'h0004_0000 | 32'h0040_0000);
        expect_dmi(DMI_SBCS, 32'h2004_0407, "sbcs after clearing sbbusyerror");
        if (sba_ram[12] !== 32'h1111_1111)
            $fatal(1, "SBA busy: RAM word is %08h", sba_ram[12]);
        sba_latency = 4;

        // ---- Resume at an address chosen by the debugger ---------------
        write_abstract(16'h07B1, 32'h0000_0300);
        write_dmi(DMI_DMCONTROL, 32'h4000_0001);
        wait (!hart_halted);
        if (resume_pc != 32'h0000_0300)
            $fatal(1, "Resume PC was %08h instead of %08h",
                   resume_pc, 32'h0000_0300);
        // write_dmi waits several clocks after the resume, so the core has already
        // fetched further by now; check the address of the first fetch after resume.
        if (!resume_fetch_seen || resume_fetch_pc != 32'h0000_0300)
            $fatal(1, "Core resumed at %08h instead of %08h",
                   resume_fetch_pc, 32'h0000_0300);
        expect_dmi(DMI_DMSTATUS, 32'h0003_0C82, "dmstatus after resume");

        // System bus access works while the core runs.
        write_dmi(DMI_SBCS, 32'h0014_0000);
        write_dmi(DMI_SBADDRESS0, RAM_BASE + 32'h10);
        expect_sberror(3'd0, "SBA read while running");
        expect_dmi(DMI_SBDATA0, 32'hDEAD_BEEF, "SBA read data while running");

        $display("AURIGA_JTAG_DEBUG_PASS");
        $finish;
    end

    initial begin
        #5000000;
        $fatal(1, "JTAG debug test timed out");
    end
endmodule
