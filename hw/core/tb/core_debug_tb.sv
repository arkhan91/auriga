// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
`timescale 1ns/1ps

// Directed debug/pipeline regression for the Auriga core.
//
// The program is a long run of `addi x1, x1, 1`. Because every instruction is
// identical, an instruction that is issued twice (or lost) shows up as a mismatch
// between x1 and the number of instructions fetched (pc / 4). The test halts the
// core at many different moments, optionally behind instruction wait states that
// behave like tlul_core_bridge (grant held until the PC moves, debug_fetch_busy_i
// while a fetch is outstanding), then resumes, patches a register, redirects the PC
// and checks again.
//
//   +iwait=<n>   maximum extra wait states per instruction fetch (default 0)
//   +rounds=<n>  number of halt/resume rounds (default 24)
module core_debug_tb;
    localparam int unsigned MEM_WORDS = 1024;
    localparam logic [31:0] ADDI_X1  = 32'h00108093; // addi x1, x1, 1
    localparam logic [31:0] ADDI_X2  = 32'h05500113; // addi x2, x0, 0x55
    localparam logic [31:0] REDIRECT = 32'h0000_0C00;
    localparam logic [31:0] LOOP     = 32'h0000_0E00;
    localparam logic [31:0] ADDI_X4  = 32'h00120213; // addi x4, x4, 1
    localparam logic [31:0] JAL_X5   = 32'hFFDFF2EF; // jal x5, -4
    localparam logic [31:0] EBRK     = 32'h0000_0F00;
    localparam logic [31:0] ADDI_X8  = 32'h00140413; // addi x8, x8, 1
    localparam logic [31:0] EBREAK   = 32'h0010_0073;

    logic clk = 1'b0;
    logic arst_n = 1'b0;
    always #5 clk = ~clk;

    logic        halt_req = 1'b0;
    logic        resume = 1'b0;
    logic [31:0] resume_pc = '0;
    logic        halted;
    logic [31:0] pc;
    logic        gpr_we = 1'b0;
    logic [4:0]  gpr_addr = '0;
    logic [31:0] gpr_wdata = '0;
    logic [31:0] gpr_rdata;
    logic        step = 1'b0;
    logic        ebreakm = 1'b0;
    logic        csr_req = 1'b0;
    logic        csr_we = 1'b0;
    logic [11:0] csr_addr = '0;
    logic [31:0] csr_wdata = '0;
    logic [31:0] csr_rdata;
    logic        csr_exists;

    logic        inst_req, inst_grnt, inst_valid;
    logic [31:0] inst_addr, inst_data;
    logic        data_req;

    logic [31:0] imem [MEM_WORDS];
    int unsigned iwait_max;
    int unsigned rounds;

    // Bridge-like instruction port (see tb_core_isa.sv).
    logic        i_busy_q, i_ready_q;
    logic [31:0] i_addr_q;
    int unsigned i_cnt_q;
    logic [31:0] rng_q;
    logic        fetch_busy;

    assign fetch_busy = i_busy_q || i_ready_q;

    function automatic logic [31:0] xorshift(input logic [31:0] state);
        logic [31:0] x;
        x = state;
        x = x ^ (x << 13);
        x = x ^ (x >> 17);
        x = x ^ (x << 5);
        return x;
    endfunction

    always_comb begin
        if (iwait_max == 0)
            inst_grnt = inst_req;
        else
            inst_grnt = i_ready_q && (inst_addr == i_addr_q);
        inst_valid = inst_grnt;
        inst_data = (inst_addr[31:12] == 20'b0) ? imem[inst_addr[11:2]] : 32'h0000_0013;
    end

    always_ff @(posedge clk or negedge arst_n) begin
        if (!arst_n) begin
            i_busy_q <= 1'b0;
            i_ready_q <= 1'b0;
            i_addr_q <= '0;
            i_cnt_q <= 0;
            rng_q <= 32'h2545f491;
        end else begin
            rng_q <= xorshift(rng_q);
            if (iwait_max != 0) begin
                if (i_ready_q && inst_addr != i_addr_q)
                    i_ready_q <= 1'b0;
                if (i_busy_q) begin
                    if (i_cnt_q == 0) begin
                        i_busy_q <= 1'b0;
                        if (inst_addr == i_addr_q)
                            i_ready_q <= 1'b1;
                    end else begin
                        i_cnt_q <= i_cnt_q - 1;
                    end
                end else if (!i_ready_q && inst_req) begin
                    i_busy_q <= 1'b1;
                    i_addr_q <= inst_addr;
                    i_cnt_q <= int'(rng_q % (iwait_max + 1));
                end
            end
        end
    end

    core u_core (
        .clk_i(clk),
        .arst_ni(arst_n),
        .debug_halt_req_i(halt_req),
        .debug_resume_i(resume),
        .debug_resume_pc_i(resume_pc),
        .debug_step_i(step),
        .debug_ebreakm_i(ebreakm),
        .debug_fetch_busy_i(iwait_max != 0 ? fetch_busy : 1'b0),
        .debug_halted_o(halted),
        .debug_pc_o(pc),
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
        .inst_grnt_i(inst_grnt),
        .inst_addr_o(inst_addr),
        .inst_data_i(inst_data),
        .inst_valid_i(inst_valid),
        .data_mem_req_o(data_req),
        .data_mem_grnt_i(1'b1),
        .data_mem_addr_o(),
        .data_mem_rdata_i(32'b0),
        .data_mem_wdata_o(),
        .data_mem_wstrb_o(),
        .data_mem_valid_o(),
        .data_mem_ren_o(),
        .data_mem_wen_o()
    );

    task automatic read_gpr(input logic [4:0] index, output logic [31:0] value);
        gpr_addr = index;
        #1;
        value = gpr_rdata;
    endtask

    task automatic halt_core(input string label);
        int unsigned waited;
        @(negedge clk);
        halt_req = 1'b1;
        waited = 0;
        while (!halted && waited < 200) begin
            @(negedge clk);
            waited++;
        end
        if (!halted)
            $fatal(1, "%s: core did not halt within 200 cycles (pc=%08x)", label, pc);
        halt_req = 1'b0;
        @(negedge clk);
    endtask

    task automatic resume_core(input logic [31:0] new_pc);
        resume_pc = new_pc;
        resume = 1'b1;
        @(negedge clk);
        resume = 1'b0;
    endtask

    logic [31:0] x1_value;
    logic [31:0] gpr_value;
    logic [31:0] x4_prev;
    logic [31:0] step_pc;
    logic [31:0] mcause_before;
    logic [31:0] x8_before;
    logic        csr_ok;
    int unsigned run_cycles;

    // Waits for the hart to halt again after a single-step resume.
    task automatic wait_halted(input string label);
        int unsigned waited;
        waited = 0;
        @(negedge clk);
        while (!halted && waited < 200) begin
            @(negedge clk);
            waited++;
        end
        if (!halted)
            $fatal(1, "%s: core did not halt within 200 cycles (pc=%08x)", label, pc);
    endtask

    task automatic csr_read_dbg(input logic [11:0] address, output logic [31:0] value,
                                output logic exists);
        csr_addr = address;
        csr_we = 1'b0;
        csr_req = 1'b1;
        #1;
        value = csr_rdata;
        exists = csr_exists;
        csr_req = 1'b0;
    endtask

    task automatic csr_write_dbg(input logic [11:0] address, input logic [31:0] value);
        @(negedge clk);
        csr_addr = address;
        csr_wdata = value;
        csr_we = 1'b1;
        csr_req = 1'b1;
        @(negedge clk);
        csr_req = 1'b0;
        csr_we = 1'b0;
    endtask

    initial begin
        if (!$value$plusargs("iwait=%d", iwait_max))
            iwait_max = 0;
        if (!$value$plusargs("rounds=%d", rounds))
            rounds = 24;
        for (int i = 0; i < MEM_WORDS; i++)
            imem[i] = ADDI_X1;
        imem[REDIRECT[11:2]] = ADDI_X2;
        for (int i = int'(REDIRECT[11:2]) + 1; i < MEM_WORDS; i++)
            imem[i] = 32'h0000_0013;
        imem[LOOP[11:2]]     = ADDI_X4;
        imem[LOOP[11:2] + 1] = JAL_X5;
        imem[EBRK[11:2]]     = ADDI_X8;
        imem[EBRK[11:2] + 1] = EBREAK;
        imem[EBRK[11:2] + 2] = ADDI_X8;

        repeat (3) @(negedge clk);
        arst_n = 1'b1;

        // Phase 1: halt at many different moments; nothing may be issued twice or lost.
        for (int round = 0; round < int'(rounds); round++) begin
            run_cycles = 3 + (round * 7) % 29;
            repeat (run_cycles) @(negedge clk);
            halt_core($sformatf("round %0d", round));
            read_gpr(5'd1, x1_value);
            if (pc[1:0] != 2'b00)
                $fatal(1, "round %0d: unaligned pc %08x", round, pc);
            if (x1_value != (pc >> 2))
                $fatal(1, "round %0d: x1=%0d but pc=%08x (%0d instructions fetched)",
                       round, x1_value, pc, pc >> 2);
            // Resume exactly where we stopped (what a debugger does with dpc).
            resume_core(pc);
        end

        // Phase 2: a register written while halted survives the resume.
        halt_core("phase 2 halt");
        gpr_addr = 5'd7;
        gpr_wdata = 32'h1234_5678;
        gpr_we = 1'b1;
        @(negedge clk);
        gpr_we = 1'b0;
        read_gpr(5'd7, gpr_value);
        if (gpr_value != 32'h1234_5678)
            $fatal(1, "debug GPR write to x7 failed: %08x", gpr_value);
        read_gpr(5'd0, gpr_value);
        if (gpr_value != 32'b0)
            $fatal(1, "x0 is not zero");
        resume_core(pc);
        repeat (12) @(negedge clk);
        halt_core("phase 2 re-halt");
        read_gpr(5'd7, gpr_value);
        if (gpr_value != 32'h1234_5678)
            $fatal(1, "x7 changed across resume: %08x", gpr_value);

        // Phase 3: redirect the PC while halted.
        resume_core(REDIRECT);
        repeat (20) @(negedge clk);
        halt_core("phase 3 halt");
        read_gpr(5'd2, gpr_value);
        if (gpr_value != 32'h55)
            $fatal(1, "redirected program did not execute: x2=%08x", gpr_value);
        if (pc <= REDIRECT)
            $fatal(1, "pc did not advance after the redirect: %08x", pc);

        // Phase 4: halt while a jump is in flight. The loop is `addi x4; jal x5, loop`.
        // At every halt the PC must be the next unexecuted loop instruction and the
        // link register must hold the address after the jal.
        resume_core(LOOP);
        for (int round = 0; round < int'(rounds); round++) begin
            repeat (3 + (round * 5) % 17) @(negedge clk);
            halt_core($sformatf("loop round %0d", round));
            read_gpr(5'd4, gpr_value);
            if (round > 0 && gpr_value < x4_prev)
                $fatal(1, "loop round %0d: x4 went backwards (%0d < %0d)", round, gpr_value, x4_prev);
            x4_prev = gpr_value;
            if (pc != LOOP && pc != LOOP + 4)
                $fatal(1, "loop round %0d: pc %08x left the loop", round, pc);
            read_gpr(5'd5, gpr_value);
            if (x4_prev > 1 && gpr_value != LOOP + 8)
                $fatal(1, "loop round %0d: link x5=%08x, expected %08x", round, gpr_value, LOOP + 8);
            resume_core(pc);
        end
        if (x4_prev < 4)
            $fatal(1, "loop made no progress: x4=%0d", x4_prev);

        // Phase 5: single-step. Every step executes exactly one instruction. The loop is
        // `addi x4; jal x5, loop`, so the pc alternates between LOOP+4 and LOOP, x4 grows by one
        // per addi step and x5 holds the link address after each jal step.
        halt_core("phase 5 halt");
        step = 1'b1;
        resume_core(LOOP);
        wait_halted("step into loop");
        if (pc != LOOP + 4)
            $fatal(1, "step of the first addi ended at pc=%08x", pc);
        read_gpr(5'd4, x4_prev);
        for (int round = 0; round < int'(rounds); round++) begin
            resume_core(pc);
            wait_halted($sformatf("jal step %0d", round));
            read_gpr(5'd5, gpr_value);
            if (pc != LOOP || gpr_value != LOOP + 8)
                $fatal(1, "jal step %0d: pc=%08x x5=%08x", round, pc, gpr_value);
            resume_core(pc);
            wait_halted($sformatf("addi step %0d", round));
            read_gpr(5'd4, gpr_value);
            if (pc != LOOP + 4 || gpr_value != x4_prev + 1)
                $fatal(1, "addi step %0d: pc=%08x x4=%0d (was %0d)", round, pc, gpr_value, x4_prev);
            x4_prev = gpr_value;
        end
        // Sequential code: one step moves pc by 4 and x1 by 1.
        resume_core(32'h0000_0000);
        wait_halted("sequential step start");
        for (int round = 0; round < 8; round++) begin
            read_gpr(5'd1, x1_value);
            step_pc = pc;
            resume_core(pc);
            wait_halted($sformatf("sequential step %0d", round));
            read_gpr(5'd1, gpr_value);
            if (pc != step_pc + 4 || gpr_value != x1_value + 1)
                $fatal(1, "sequential step %0d: pc=%08x (was %08x) x1=%0d (was %0d)",
                       round, pc, step_pc, gpr_value, x1_value);
        end
        step = 1'b0;
        step_pc = pc;
        resume_core(pc);
        repeat (20) @(negedge clk);
        halt_core("phase 5 free-run halt");
        if (pc <= step_pc + 8)
            $fatal(1, "free run after stepping did not advance: pc=%08x", pc);

        // Phase 6: CSR access while halted.
        csr_write_dbg(12'h340, 32'hA5A5_5A5A);
        csr_read_dbg(12'h340, gpr_value, csr_ok);
        if (!csr_ok || gpr_value != 32'hA5A5_5A5A)
            $fatal(1, "mscratch via debug: ok=%0d value=%08x", csr_ok, gpr_value);
        csr_read_dbg(12'hF14, gpr_value, csr_ok);
        if (!csr_ok || gpr_value != 32'h0)
            $fatal(1, "mhartid via debug: ok=%0d value=%08x", csr_ok, gpr_value);
        csr_read_dbg(12'h7FF, gpr_value, csr_ok);
        if (csr_ok)
            $fatal(1, "nonexistent CSR 0x7FF reported as present");
        resume_core(pc);
        repeat (12) @(negedge clk);
        halt_core("phase 6 re-halt");
        csr_read_dbg(12'h340, gpr_value, csr_ok);
        if (!csr_ok || gpr_value != 32'hA5A5_5A5A)
            $fatal(1, "mscratch changed across resume: %08x", gpr_value);

        // Phase 7: ebreak-to-debug. With ebreakm the core halts at the EBREAK without taking
        // a trap; without it the EBREAK traps (mcause 3, mepc at the EBREAK).
        csr_read_dbg(12'h342, mcause_before, csr_ok);
        ebreakm = 1'b1;
        read_gpr(5'd8, x8_before);
        resume_core(EBRK);
        wait_halted("ebreak halt");
        if (pc != EBRK + 4)
            $fatal(1, "ebreakm halt: pc=%08x instead of %08x", pc, EBRK + 4);
        read_gpr(5'd8, gpr_value);
        if (gpr_value != x8_before + 1)
            $fatal(1, "ebreakm halt: x8=%0d (was %0d)", gpr_value, x8_before);
        csr_read_dbg(12'h342, gpr_value, csr_ok);
        if (gpr_value != mcause_before)
            $fatal(1, "ebreakm halt took a trap: mcause=%08x", gpr_value);
        resume_core(EBRK + 8);
        repeat (12) @(negedge clk);
        halt_core("after ebreak");
        read_gpr(5'd8, gpr_value);
        if (gpr_value != x8_before + 2)
            $fatal(1, "code after the ebreak did not run once: x8=%0d (was %0d)", gpr_value, x8_before);
        ebreakm = 1'b0;
        resume_core(EBRK);
        repeat (12) @(negedge clk);
        halt_core("trapping ebreak");
        csr_read_dbg(12'h342, gpr_value, csr_ok);
        if (gpr_value != 32'd3)
            $fatal(1, "ebreak without ebreakm: mcause=%08x", gpr_value);
        csr_read_dbg(12'h341, gpr_value, csr_ok);
        if (gpr_value != EBRK + 4)
            $fatal(1, "ebreak without ebreakm: mepc=%08x", gpr_value);

        $display("CORE_DEBUG_PASS iwait=%0d rounds=%0d", iwait_max, rounds);
        $finish;
    end

    initial begin
        #5000000;
        $fatal(1, "core_debug_tb timed out");
    end
endmodule
