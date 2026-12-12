// SPDX-License-Identifier: MIT
// Copyright (c) 2026 arkhan91
`timescale 1ns/1ps

// Self-checking RISC-V ISA test bench for the Auriga core.
//
// A single 256 KiB memory sits behind both core ports. The image is a text file
// of 32-bit words (one per line) loaded with $readmemh. The test ends when the
// program stores to the `tohost` word:
//   tohost == 1               -> every test case passed
//   tohost == (n << 1) | 1    -> test case n failed
//
// Plusargs
//   +firmware=<file>   word-per-line hex image (required)
//   +tohost=<hex>      byte address of `tohost` (required)
//   +maxcyc=<n>        timeout in clock cycles (default 200000)
//   +iwait=<n>         maximum extra wait states per instruction fetch
//   +dwait=<n>         maximum extra wait states per data access
//   +seed=<n>          seed for the wait-state generators
//   +vcd               dump waveforms (requires a --trace build)
//
// With iwait/dwait = 0 the memory answers in the same cycle. With a non-zero
// value each request waits a random 0..n extra cycles and the grant is then
// held until the core consumes it, mirroring tlul_core_bridge.
module tb_core_isa;
    localparam int unsigned MEM_WORDS = 65536;

    logic clk = 1'b0;
    logic arst_n = 1'b0;
    always #5 clk = ~clk;

    logic        inst_req, inst_grnt, inst_valid;
    logic [31:0] inst_addr, inst_data;
    logic        data_req, data_grnt, data_valid, data_ren, data_wen;
    logic [31:0] data_addr, data_rdata, data_wdata;
    logic [3:0]  data_wstrb;

    logic [31:0] mem [MEM_WORDS];

    string       firmware;
    logic [31:0] tohost_addr;
    int unsigned max_cycles;
    int unsigned iwait_max;
    int unsigned dwait_max;
    int unsigned cycle_q;

    logic        tohost_seen_q;
    logic [31:0] tohost_value_q;

    // ------------------------------------------------------------------
    // Interrupt model. Programs control three interrupt lines (external, timer,
    // software) by storing into a 64-byte window at IRQ_BASE; the stores are
    // also written to memory. For line n (0 external, 1 timer, 2 software):
    //   IRQ_BASE + 8n     store d: raise the line after d clock cycles
    //   IRQ_BASE + 8n + 4 store any value: lower the line (acknowledge)
    // ------------------------------------------------------------------
    localparam logic [31:0] IRQ_BASE = 32'h0003_FF00;
    logic [2:0]  irq_level_q;
    logic [2:0]  irq_arm_q;
    int unsigned irq_delay_q [3];
    logic        irq_cmd_toggle_q;
    logic        irq_cmd_seen_q;
    logic [1:0]  irq_cmd_line_q;
    logic        irq_cmd_clear_q;
    logic [31:0] irq_cmd_delay_q;

    function automatic logic [31:0] xorshift(input logic [31:0] state);
        logic [31:0] x;
        x = state;
        x = x ^ (x << 13);
        x = x ^ (x >> 17);
        x = x ^ (x << 5);
        return x;
    endfunction

    core u_core (
        .clk_i(clk),
        .arst_ni(arst_n),
        .debug_halt_req_i(1'b0),
        .debug_resume_i(1'b0),
        .debug_resume_pc_i(32'b0),
        .debug_fetch_busy_i(1'b0),
        .debug_halted_o(),
        .debug_pc_o(),
        .debug_gpr_we_i(1'b0),
        .debug_gpr_addr_i(5'b0),
        .debug_gpr_wdata_i(32'b0),
        .debug_gpr_rdata_o(),
        .irq_external_i(irq_level_q[0]),
        .irq_timer_i(irq_level_q[1]),
        .irq_software_i(irq_level_q[2]),
        .inst_req_o(inst_req),
        .inst_grnt_i(inst_grnt),
        .inst_addr_o(inst_addr),
        .inst_data_i(inst_data),
        .inst_valid_i(inst_valid),
        .data_mem_req_o(data_req),
        .data_mem_grnt_i(data_grnt),
        .data_mem_addr_o(data_addr),
        .data_mem_rdata_i(data_rdata),
        .data_mem_wdata_o(data_wdata),
        .data_mem_wstrb_o(data_wstrb),
        .data_mem_valid_o(data_valid),
        .data_mem_ren_o(data_ren),
        .data_mem_wen_o(data_wen)
    );

    // ------------------------------------------------------------------
    // Instruction port
    // ------------------------------------------------------------------
    logic        i_busy_q;
    logic        i_ready_q;
    logic [31:0] i_addr_q;
    int unsigned i_cnt_q;
    logic [31:0] i_rng_q;
    int unsigned seed;

    always_comb begin
        if (iwait_max == 0)
            inst_grnt = inst_req;
        else
            inst_grnt = i_ready_q && (inst_addr == i_addr_q);
        inst_valid = inst_grnt;
        inst_data = (inst_addr[31:18] == 14'b0) ? mem[inst_addr[17:2]] : 32'b0;
    end

    always_ff @(posedge clk or negedge arst_n) begin
        if (!arst_n) begin
            i_busy_q <= 1'b0;
            i_ready_q <= 1'b0;
            i_addr_q <= '0;
            i_cnt_q <= 0;
        end else if (iwait_max != 0) begin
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
                i_cnt_q <= int'(i_rng_q % (iwait_max + 1));
            end
        end
    end

    // The generator advances every cycle so back-to-back requests differ.
    always_ff @(posedge clk or negedge arst_n) begin
        if (!arst_n)
            i_rng_q <= (32'h1badf00d ^ seed) | 32'h1;
        else
            i_rng_q <= xorshift(i_rng_q);
    end

    // ------------------------------------------------------------------
    // Data port
    // ------------------------------------------------------------------
    logic        d_busy_q;
    logic        d_ready_q;
    logic [31:0] d_addr_q;
    logic [31:0] d_rdata_q;
    int unsigned d_cnt_q;
    logic [31:0] d_rng_q;
    logic        d_consume;

    assign d_consume = data_req && data_grnt && !u_core.pipeline_stall;

    always_comb begin
        if (dwait_max == 0) begin
            data_grnt = 1'b1;
            data_rdata = (data_addr[31:18] == 14'b0) ? mem[data_addr[17:2]] : 32'b0;
        end else begin
            data_grnt = d_ready_q && data_req && (data_addr == d_addr_q);
            data_rdata = d_rdata_q;
        end
    end

    task automatic apply_store();
        logic [31:0] word;
        if (data_addr[31:18] == 14'b0) begin
            word = mem[data_addr[17:2]];
            for (int lane = 0; lane < 4; lane++) begin
                if (data_wstrb[lane])
                    word[lane * 8 +: 8] = data_wdata[lane * 8 +: 8];
            end
            mem[data_addr[17:2]] <= word;
            if (data_addr[31:6] == IRQ_BASE[31:6] && data_addr[4:3] != 2'b11) begin
                irq_cmd_toggle_q <= ~irq_cmd_toggle_q;
                irq_cmd_line_q <= data_addr[4:3];
                irq_cmd_clear_q <= data_addr[2];
                irq_cmd_delay_q <= data_wdata;
            end
            if ({data_addr[31:2], 2'b00} == tohost_addr) begin
                tohost_seen_q <= 1'b1;
                tohost_value_q <= word;
            end
        end
    endtask

    always_ff @(posedge clk or negedge arst_n) begin
        if (!arst_n) begin
            d_busy_q <= 1'b0;
            d_ready_q <= 1'b0;
            d_addr_q <= '0;
            d_rdata_q <= '0;
            d_cnt_q <= 0;
            tohost_seen_q <= 1'b0;
            tohost_value_q <= '0;
            irq_cmd_toggle_q <= 1'b0;
            irq_cmd_line_q <= '0;
            irq_cmd_clear_q <= 1'b0;
            irq_cmd_delay_q <= '0;
        end else if (dwait_max == 0) begin
            if (data_req && data_valid && data_wen)
                apply_store();
        end else begin
            if (d_consume)
                d_ready_q <= 1'b0;
            if (d_busy_q) begin
                if (d_cnt_q == 0) begin
                    d_busy_q <= 1'b0;
                    if (data_req && data_addr == d_addr_q) begin
                        d_rdata_q <= (data_addr[31:18] == 14'b0) ?
                                     mem[data_addr[17:2]] : 32'b0;
                        if (data_wen)
                            apply_store();
                        d_ready_q <= 1'b1;
                    end
                end else begin
                    d_cnt_q <= d_cnt_q - 1;
                end
            end else if (!d_ready_q && data_req) begin
                d_busy_q <= 1'b1;
                d_addr_q <= data_addr;
                d_cnt_q <= int'(d_rng_q % (dwait_max + 1));
            end
        end
    end

    always_ff @(posedge clk or negedge arst_n) begin
        if (!arst_n)
            d_rng_q <= (32'hc0ffee11 ^ (seed * 32'h9e3779b1)) | 32'h1;
        else
            d_rng_q <= xorshift(d_rng_q);
    end

    always_ff @(posedge clk or negedge arst_n) begin
        if (!arst_n) begin
            irq_level_q <= '0;
            irq_arm_q <= '0;
            irq_cmd_seen_q <= 1'b0;
            for (int line = 0; line < 3; line++)
                irq_delay_q[line] <= 0;
        end else begin
            irq_cmd_seen_q <= irq_cmd_toggle_q;
            for (int line = 0; line < 3; line++) begin
                if (irq_cmd_seen_q != irq_cmd_toggle_q && int'(irq_cmd_line_q) == line) begin
                    if (irq_cmd_clear_q) begin
                        irq_level_q[line] <= 1'b0;
                        irq_arm_q[line] <= 1'b0;
                    end else begin
                        irq_arm_q[line] <= 1'b1;
                        irq_delay_q[line] <= int'(irq_cmd_delay_q);
                    end
                end else if (irq_arm_q[line]) begin
                    if (irq_delay_q[line] == 0) begin
                        irq_level_q[line] <= 1'b1;
                        irq_arm_q[line] <= 1'b0;
                    end else begin
                        irq_delay_q[line] <= irq_delay_q[line] - 1;
                    end
                end
            end
        end
    end

    // ------------------------------------------------------------------
    // Optional per-cycle pipeline trace (+itrace) for debugging failures.
    // ------------------------------------------------------------------
    logic trace_en = 1'b0;
    always @(posedge clk) begin
        if (trace_en && arst_n)
            $display("T %4d pc=%08x ifv=%b if=%08x stall=%b brd=%b | dec=%b exe=%b mem=%b | wb v=%b we=%b x%0d=%08x | req=%b/%b a=%08x",
                     cycle_q, u_core.pc_fetch, u_core.instruction_valid,
                     u_core.instruction, u_core.pipeline_stall,
                     u_core.branch_redirect, u_core.core_ctrl_dec.valid,
                     u_core.core_ctrl_exe.valid, u_core.core_ctrl_mem.valid,
                     u_core.core_ctrl_wb.valid, u_core.core_ctrl_wb.reg_write_en,
                     u_core.core_ctrl_wb.operand_ctrl.rd_addr, u_core.alu_result_wb,
                     data_req, data_grnt, data_addr);
    end

    // ------------------------------------------------------------------
    // Control
    // ------------------------------------------------------------------
    initial begin
        trace_en = $test$plusargs("itrace");
        for (int unsigned i = 0; i < MEM_WORDS; i++)
            mem[i] = '0;
        if (!$value$plusargs("firmware=%s", firmware))
            $fatal(1, "ISA_ERROR +firmware=<file> is required");
        if (!$value$plusargs("tohost=%h", tohost_addr))
            $fatal(1, "ISA_ERROR +tohost=<hex address> is required");
        if (!$value$plusargs("maxcyc=%d", max_cycles))
            max_cycles = 200000;
        if (!$value$plusargs("iwait=%d", iwait_max))
            iwait_max = 0;
        if (!$value$plusargs("dwait=%d", dwait_max))
            dwait_max = 0;
        if (!$value$plusargs("seed=%d", seed))
            seed = 0;
        $readmemh(firmware, mem);
        if ($test$plusargs("vcd")) begin
            $dumpfile("isa.vcd");
            $dumpvars(0, tb_core_isa);
        end

        repeat (3) @(posedge clk);
        arst_n = 1'b1;

        cycle_q = 0;
        forever begin
            @(posedge clk);
            cycle_q++;
            if (tohost_seen_q) begin
                if (tohost_value_q == 32'd1) begin
                    $display("ISA_PASS cycles=%0d", cycle_q);
                    $finish;
                end else begin
                    $display("ISA_FAIL testnum=%0d tohost=%08x cycles=%0d",
                             tohost_value_q >> 1, tohost_value_q, cycle_q);
                    $fatal(1, "ISA test case %0d failed", tohost_value_q >> 1);
                end
            end
            if (cycle_q >= max_cycles) begin
                $display("ISA_TIMEOUT cycles=%0d fetch_pc=%08x", cycle_q, inst_addr);
                $fatal(1, "ISA test timed out");
            end
        end
    end
endmodule
