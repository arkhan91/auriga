// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
`timescale 1ns/1ps

// SoC-level RISC-V ISA test bench: the same riscv-tests images as tb_core_isa.sv,
// but the core runs inside auriga_tlul_soc and reaches a 64 KiB tlul_ram through
// tlul_core_bridge and the TileLink fabric. This exercises the real bus protocol
// (request/response latency, one outstanding transaction) rather than an idealised
// memory model.
//
// Plusargs: +firmware=<file> +tohost=<hex> [+maxcyc=<n>]
// Completion protocol: a store to `tohost` of 1 passes; (n << 1) | 1 fails case n.
//
// USE_TCM = 1 moves the program: the 64 KiB memory becomes the core-local ITCM at address 0
// (inside the core complex), so instruction fetches and every load and store of the test
// are served by auriga_core_tcm and never reach the bus. The completion store is then
// watched on the core's data port instead of on the bus.
module tb_soc_isa #(
    parameter int PROFILE  = core_pkg::PROFILE_PERFORMANCE,
    parameter int RV32E_EN = 0,
    parameter bit USE_TCM  = 1'b0
);
    import tlul_pkg::*;

    localparam int unsigned RAM_WORDS = 16384;       // 64 KiB

    logic clk = 1'b0;
    logic arst_n = 1'b0;
    always #5 clk = ~clk;

    logic system_reset_n;
    logic instruction_access_error;
    logic data_access_error;
    logic [31:0] device_base [1];
    logic [31:0] device_mask [1];
    tl_h2d_t dma_host_i [1];
    tl_d2h_t dma_host_o [1];
    tl_h2d_t device_host_o [1];
    tl_d2h_t device_host_i [1];

    string       firmware;
    logic [31:0] tohost_addr;
    int unsigned max_cycles;
    int unsigned cycle_q;

    auriga_tlul_soc #(
        .NUM_DMA_MASTERS(0),
        .NUM_DEVICES(1),
        .NUM_IRQ_SOURCES(1),
        .CORE_PROFILE(PROFILE),
        .CORE_RV32E_EN(RV32E_EN),
        .CORE_ITCM_WORDS(USE_TCM ? RAM_WORDS : 0),
        .CORE_ITCM_BASE(32'h0000_0000)
    ) u_soc (
        .clk_i(clk),
        .arst_ni(arst_n),
        .jtag_tck_i(1'b0),
        .jtag_tms_i(1'b1),
        .jtag_tdi_i(1'b0),
        .jtag_trst_ni(arst_n),
        .jtag_tdo_o(),
        .jtag_tdo_oe_o(),
        .debug_halted_o(),
        .system_reset_ni_o(system_reset_n),
        .core_reset_ni_o(),
        .peripheral_reset_ni_o(),
        .peripheral_clock_enable_o(),
        .instruction_access_error_o(instruction_access_error),
        .data_access_error_o(data_access_error),
        .irq_source_i(1'b0),
        .irq_timer_i(1'b0),
        .irq_external_o(),
        .irq_software_o(),
        .device_base_i(device_base),
        .device_mask_i(device_mask),
        .dma_host_i(dma_host_i),
        .dma_host_o(dma_host_o),
        .device_host_o(device_host_o),
        .device_host_i(device_host_i)
    );

    tlul_ram #(
        .DEPTH(RAM_WORDS),
        .BASE_ADDR(32'h0000_0000)
    ) u_ram (
        .clk_i(clk),
        .arst_ni(system_reset_n),
        .host_i(device_host_o[0]),
        .device_o(device_host_i[0])
    );

    initial begin
        device_base[0] = 32'h0000_0000;
        device_mask[0] = 32'hFFFF_0000;
        dma_host_i[0] = '0;

        if (!$value$plusargs("firmware=%s", firmware))
            $fatal(1, "ISA_ERROR +firmware=<file> is required");
        if (!$value$plusargs("tohost=%h", tohost_addr))
            $fatal(1, "ISA_ERROR +tohost=<hex address> is required");
        if (!$value$plusargs("maxcyc=%d", max_cycles))
            max_cycles = 400000;
        if (!USE_TCM) $readmemh(firmware, u_ram.gen_ram.u_array.mem);

        repeat (5) @(posedge clk);
        @(negedge clk);
        arst_n = 1'b1;
    end

    // The test image goes into the ITCM when it is the program memory
    if (USE_TCM) begin : gen_tcm_image
        initial begin
            #1;
            $readmemh(firmware, u_soc.u_core_complex.gen_itcm.u_itcm.u_array.mem);
        end
    end

    // Completion store: seen on the bus, or on the core's data port when the ITCM holds the test
    logic        done_store;
    logic [31:0] done_address;
    logic [31:0] done_data;
    always_comb begin
        if (USE_TCM) begin
            done_store = u_soc.u_core_complex.data_req && u_soc.u_core_complex.data_write &&
                         u_soc.u_core_complex.data_grant;
            done_address = u_soc.u_core_complex.data_addr;
            done_data = u_soc.u_core_complex.data_wdata;
        end else begin
            done_store = device_host_o[0].a_valid && device_host_i[0].a_ready &&
                         device_host_o[0].a.opcode != TL_A_GET;
            done_address = device_host_o[0].a.address;
            done_data = device_host_o[0].a.data;
        end
    end

    always @(posedge clk) begin
        if (arst_n) begin
            cycle_q <= cycle_q + 1;
            if (USE_TCM && device_host_o[0].a_valid)
                $fatal(1, "ISA_ERROR bus access to %08x while the test runs from the ITCM",
                       device_host_o[0].a.address);
            if (instruction_access_error)
                $fatal(1, "ISA_ERROR instruction access denied at pc %08x",
                       u_soc.u_core_complex.u_core.inst_addr_o);
            if (data_access_error)
                $fatal(1, "ISA_ERROR data access denied at %08x",
                       u_soc.u_core_complex.u_core.data_mem_addr_o);

            if (done_store && {done_address[31:2], 2'b00} == tohost_addr) begin
                if (done_data == 32'd1) begin
                    $display("ISA_PASS cycles=%0d", cycle_q);
                    $finish;
                end else begin
                    $display("ISA_FAIL testnum=%0d tohost=%08x cycles=%0d",
                             done_data >> 1, done_data, cycle_q);
                    $fatal(1, "ISA test case %0d failed", done_data >> 1);
                end
            end
            if (cycle_q >= max_cycles) begin
                $display("ISA_TIMEOUT cycles=%0d fetch_pc=%08x", cycle_q,
                         u_soc.u_core_complex.u_core.inst_addr_o);
                $fatal(1, "ISA test timed out");
            end
        end else begin
            cycle_q <= 0;
        end
    end
endmodule
