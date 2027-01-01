// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// System controller: TileLink-UL register block for clock and reset control,
// reset cause, SoC identification, software interrupt, and scratch storage.
// Clock gating lives in auriga_clock_ctrl and reset sequencing in auriga_reset_ctrl;
// both are instantiated here and run on the always-on clock clk_i.
//
// Register map (32-bit, word-aligned; register offsets are the source of truth
// for hw/auriga/data/auriga_soc.json and the generated C header):
//
//   0x00 STATUS      RO    [0] system reset released     [1] core soft reset active
//                          [2] peripheral reset active   [3] peripheral clock enable
//                          [4] core halted by debug      [5] software interrupt pending
//                          [6] core asleep in WFI
//   0x04 RESET_CTRL  RW    [0] write 1: soft-reset the core after this write's response
//                              (reads 0)
//                          [1] hold all peripheral domains in reset
//   0x08 CLOCK_CTRL  RW    [0] clock enable of all peripheral domains (resets to 1)
//   0x0C RESET_CAUSE W1C   [0] external reset since last cleared (set by reset)
//                          [1] software core reset since last cleared
//   0x10 SOC_ID      RO    0x41555247 ("AURG")
//   0x14 SOC_VERSION RO    parameter SOC_VERSION
//   0x18 SOC_CONFIG  RO    [7:0] interrupt sources, [11:8] hosts, [15:12] device slots,
//                          [19:16] DMA hosts
//   0x1C SW_IRQ      RW    [0] drives the core's machine software interrupt
//   0x20 SCRATCH0    RW    scratch, survives a core soft reset
//   0x24 SCRATCH1    RW    scratch, survives a core soft reset
//   0x28-0x30, 0x100 and up
//                          debug monitor registers (see auriga_debug_monitor): denied
//                          sticky flags, per-host and per-device link monitors, and the
//                          retirement history. They are reached through debug_reg_*.
//   Domain registers: bit 0 is the core domain, bit d+1 is device domain d.
//   0x40 CLOCK_EN      RW  domain clock enable (resets to all ones). The core and the
//                          automatic domains are gated by hardware and read 1.
//   0x44 RESET_HOLD    RW  hold a domain in reset. The core and the automatic domains
//                          cannot be held and read 0.
//   0x48 DOMAIN_STATUS RO  [15:0] clock running, [31:16] reset asserted
//
// A domain that is disabled or in reset is isolated from the bus (domain_isolate_o):
// accesses to it are denied.
//
// Writes to read-only registers and accesses to unmapped offsets are denied.
// RESET_CAUSE and the scratch registers are reset only by the external reset, so
// firmware can tell a software reset from a power-on reset after the core restarts.
module auriga_syscon #(
    parameter logic [31:0] SOC_VERSION = 32'h0001_0000,
    parameter int unsigned NUM_IRQ_SOURCES = 8,
    parameter int unsigned NUM_HOSTS = 3,
    parameter int unsigned NUM_DEVICES = 10,
    parameter int unsigned NUM_DMA_MASTERS = 1,
    parameter int unsigned SOFT_RESET_CYCLES = 2,
    // Device clock/reset domains, besides the core's (1 to 15).
    parameter int unsigned NUM_CLOCK_DOMAINS = 1,
    // Domains gated by their bus activity alone (no software control).
    parameter logic [NUM_CLOCK_DOMAINS-1:0] AUTO_DOMAIN_MASK = '0,
    // Domains that CLOCK_CTRL and RESET_CTRL.PERIPHERAL_RESET_HOLD also control.
    parameter logic [NUM_CLOCK_DOMAINS-1:0] PERIPHERAL_DOMAIN_MASK = '0,
    parameter bit ENABLE_CLOCK_GATING = 1'b1
) (
    input  logic              clk_i,
    input  logic              arst_ni,
    input  tlul_pkg::tl_h2d_t host_i,
    output tlul_pkg::tl_d2h_t device_o,
    input  logic              debug_halted_i,
    output logic              system_reset_ni_o,
    output logic              core_reset_ni_o,
    output logic              peripheral_reset_ni_o,
    output logic              peripheral_clock_enable_o,
    output logic              software_irq_o,
    // Core domain
    input  logic              core_sleep_i,      // asleep in WFI with its pipeline drained
    input  logic              core_busy_i,       // a core-domain bus request is outstanding
    output logic              core_clk_o,
    output logic              core_isolate_o,    // a core reset is requested or active
    // Device domains
    input  logic [NUM_CLOCK_DOMAINS-1:0] domain_busy_i,    // bus request outstanding
    input  logic [NUM_CLOCK_DOMAINS-1:0] domain_active_i,  // busy or request presented
    output logic [NUM_CLOCK_DOMAINS-1:0] domain_clk_o,
    output logic [NUM_CLOCK_DOMAINS-1:0] domain_reset_no,
    output logic [NUM_CLOCK_DOMAINS-1:0] domain_isolate_o,
    // Register window of auriga_debug_monitor (see its header for the offsets)
    output logic [11:0]       debug_reg_addr_o,
    output logic              debug_reg_we_o,
    output logic [31:0]       debug_reg_wdata_o,
    input  logic [31:0]       debug_reg_rdata_i,
    input  logic              debug_reg_error_i
);
    localparam logic [11:0] OFF_STATUS      = 12'h000;
    localparam logic [11:0] OFF_RESET_CTRL  = 12'h004;
    localparam logic [11:0] OFF_CLOCK_CTRL  = 12'h008;
    localparam logic [11:0] OFF_RESET_CAUSE = 12'h00C;
    localparam logic [11:0] OFF_SOC_ID      = 12'h010;
    localparam logic [11:0] OFF_SOC_VERSION = 12'h014;
    localparam logic [11:0] OFF_SOC_CONFIG  = 12'h018;
    localparam logic [11:0] OFF_SW_IRQ      = 12'h01C;
    localparam logic [11:0] OFF_SCRATCH0    = 12'h020;
    localparam logic [11:0] OFF_SCRATCH1    = 12'h024;
    localparam logic [11:0] OFF_CLOCK_EN      = 12'h040;
    localparam logic [11:0] OFF_RESET_HOLD    = 12'h044;
    localparam logic [11:0] OFF_DOMAIN_STATUS = 12'h048;
    // Debug registers live in auriga_debug_monitor and are reached through the
    // debug_reg_* port: 0x028-0x030 and everything from 0x100.
    localparam logic [11:0] DEBUG_WINDOW_LOW_FIRST = 12'h028;
    localparam logic [11:0] DEBUG_WINDOW_LOW_LAST  = 12'h030;
    localparam logic [11:0] DEBUG_WINDOW_HIGH_FIRST = 12'h100;

    localparam logic [31:0] SOC_ID = 32'h4155_5247;

    initial begin
        if (NUM_IRQ_SOURCES > 255 || NUM_HOSTS > 15 || NUM_DEVICES > 15 ||
            NUM_DMA_MASTERS > 15)
            $fatal(1, "auriga_syscon SOC_CONFIG fields overflow");
        if (NUM_CLOCK_DOMAINS < 1 || NUM_CLOCK_DOMAINS > 15)
            $fatal(1, "auriga_syscon supports 1 to 15 device clock domains");
    end

    logic        reg_we;
    logic        reg_re;
    logic [11:0] reg_addr;
    logic [31:0] reg_wdata;
    logic [3:0]  reg_be;
    logic [31:0] reg_rdata;
    logic        reg_error;
    logic        write_ok;
    logic        debug_select;

    logic        core_reset_pending_q;
    logic        core_reset_request;
    logic        peripheral_reset_hold_q;
    logic        peripheral_clock_enable_q;
    logic        cause_external_q;
    logic        cause_software_q;
    logic        software_irq_q;
    logic [31:0] scratch_q [2];
    logic        core_reset_active;
    logic        peripheral_reset_active;
    logic        response_accepted;

    logic [NUM_CLOCK_DOMAINS-1:0] clock_enable_q;
    logic [NUM_CLOCK_DOMAINS-1:0] reset_hold_q;
    logic [NUM_CLOCK_DOMAINS-1:0] domain_hold;
    logic [NUM_CLOCK_DOMAINS-1:0] domain_enable;
    logic [NUM_CLOCK_DOMAINS-1:0] domain_running;
    logic                         core_running;

    tlul_reg_adapter #(
        .ADDR_WIDTH(12)
    ) u_adapter (
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .host_i(host_i),
        .device_o(device_o),
        .reg_we_o(reg_we),
        .reg_re_o(reg_re),
        .reg_addr_o(reg_addr),
        .reg_wdata_o(reg_wdata),
        .reg_be_o(reg_be),
        .reg_rdata_i(reg_rdata),
        .reg_error_i(reg_error)
    );

    auriga_reset_ctrl #(
        .SOFT_RESET_CYCLES(SOFT_RESET_CYCLES),
        .NUM_DOMAINS(NUM_CLOCK_DOMAINS)
    ) u_reset_ctrl (
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .core_reset_request_i(core_reset_request),
        .core_busy_i(core_busy_i),
        .peripheral_reset_hold_i(peripheral_reset_hold_q),
        .domain_hold_i(domain_hold),
        .domain_busy_i(domain_busy_i),
        .system_reset_ni_o(system_reset_ni_o),
        .core_reset_ni_o(core_reset_ni_o),
        .peripheral_reset_ni_o(peripheral_reset_ni_o),
        .domain_reset_no(domain_reset_no),
        .core_reset_active_o(core_reset_active),
        .peripheral_reset_active_o(peripheral_reset_active)
    );

    // Software control of each domain: its own enable and hold, and for a peripheral
    // domain also CLOCK_CTRL and the all-peripherals hold.
    assign domain_hold = ~AUTO_DOMAIN_MASK &
        (reset_hold_q | (PERIPHERAL_DOMAIN_MASK & {NUM_CLOCK_DOMAINS{peripheral_reset_hold_q}}));
    assign domain_enable = AUTO_DOMAIN_MASK |
        (clock_enable_q & ~domain_hold &
         ~(PERIPHERAL_DOMAIN_MASK & {NUM_CLOCK_DOMAINS{!peripheral_clock_enable_q}}));
    assign domain_isolate_o = ~domain_enable | ~domain_reset_no;
    assign core_isolate_o = core_reset_pending_q || core_reset_active;

    auriga_clock_ctrl #(
        .NUM_DOMAINS(NUM_CLOCK_DOMAINS),
        .AUTO_MASK(AUTO_DOMAIN_MASK),
        .ENABLE_GATING(ENABLE_CLOCK_GATING)
    ) u_clock_ctrl (
        .clk_i(clk_i),
        .test_en_i(1'b0),
        .core_sleep_i(core_sleep_i),
        .core_reset_ni_i(core_reset_ni_o),
        .sw_enable_i(domain_enable),
        .active_i(domain_active_i),
        .reset_ni_i(domain_reset_no),
        .core_clk_o(core_clk_o),
        .clk_o(domain_clk_o),
        .core_running_o(core_running),
        .running_o(domain_running)
    );

    assign peripheral_clock_enable_o = system_reset_ni_o &&
                                       peripheral_clock_enable_q &&
                                       !peripheral_reset_hold_q;
    assign software_irq_o = software_irq_q;
    assign response_accepted = device_o.d_valid && host_i.d_ready;

    // A core reset requested by a write starts only after that write's response
    // has been accepted, so the response is never lost with the requester.
    assign core_reset_request = core_reset_pending_q && response_accepted;

    always_comb begin
        reg_rdata = 32'b0;
        reg_error = 1'b0;
        case (reg_addr)
            OFF_STATUS: begin
                reg_rdata[0] = system_reset_ni_o;
                reg_rdata[1] = core_reset_active || core_reset_pending_q;
                reg_rdata[2] = peripheral_reset_active;
                reg_rdata[3] = peripheral_clock_enable_q;
                reg_rdata[4] = debug_halted_i;
                reg_rdata[5] = software_irq_q;
                reg_rdata[6] = core_sleep_i;
                reg_error = reg_we;
            end
            OFF_RESET_CTRL: reg_rdata[1] = peripheral_reset_hold_q;
            OFF_CLOCK_CTRL: reg_rdata[0] = peripheral_clock_enable_q;
            OFF_RESET_CAUSE: begin
                reg_rdata[0] = cause_external_q;
                reg_rdata[1] = cause_software_q;
            end
            OFF_SOC_ID: begin
                reg_rdata = SOC_ID;
                reg_error = reg_we;
            end
            OFF_SOC_VERSION: begin
                reg_rdata = SOC_VERSION;
                reg_error = reg_we;
            end
            OFF_SOC_CONFIG: begin
                reg_rdata[7:0] = 8'(NUM_IRQ_SOURCES);
                reg_rdata[11:8] = 4'(NUM_HOSTS);
                reg_rdata[15:12] = 4'(NUM_DEVICES);
                reg_rdata[19:16] = 4'(NUM_DMA_MASTERS);
                reg_error = reg_we;
            end
            OFF_SW_IRQ: reg_rdata[0] = software_irq_q;
            OFF_SCRATCH0: reg_rdata = scratch_q[0];
            OFF_SCRATCH1: reg_rdata = scratch_q[1];
            OFF_CLOCK_EN:
                reg_rdata[NUM_CLOCK_DOMAINS:0] = {clock_enable_q | AUTO_DOMAIN_MASK, 1'b1};
            OFF_RESET_HOLD:
                reg_rdata[NUM_CLOCK_DOMAINS:0] = {reset_hold_q & ~AUTO_DOMAIN_MASK, 1'b0};
            OFF_DOMAIN_STATUS: begin
                reg_rdata[NUM_CLOCK_DOMAINS:0] = {domain_running, core_running};
                reg_rdata[16 +: NUM_CLOCK_DOMAINS + 1] = ~{domain_reset_no, core_reset_ni_o};
                reg_error = reg_we;
            end
            default: begin
                if (debug_select) begin
                    reg_rdata = debug_reg_rdata_i;
                    reg_error = debug_reg_error_i;
                end else begin
                    reg_error = 1'b1;
                end
            end
        endcase
    end

    assign debug_select = (reg_addr >= DEBUG_WINDOW_LOW_FIRST && reg_addr <= DEBUG_WINDOW_LOW_LAST) ||
                          reg_addr >= DEBUG_WINDOW_HIGH_FIRST;
    assign debug_reg_addr_o = reg_addr;
    assign debug_reg_we_o = reg_we && debug_select;
    assign debug_reg_wdata_o = reg_wdata;

    assign write_ok = reg_we && !reg_error;

    // Reset cause and scratch registers survive a core soft reset: they are
    // reset only by the external reset.
    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            core_reset_pending_q <= 1'b0;
            peripheral_reset_hold_q <= 1'b0;
            peripheral_clock_enable_q <= 1'b1;
            cause_external_q <= 1'b1;
            cause_software_q <= 1'b0;
            software_irq_q <= 1'b0;
            scratch_q[0] <= '0;
            scratch_q[1] <= '0;
            clock_enable_q <= '1;
            reset_hold_q <= '0;
        end else begin
            if (core_reset_request) begin
                core_reset_pending_q <= 1'b0;
                cause_software_q <= 1'b1;
            end

            if (write_ok && reg_be[0]) begin
                case (reg_addr)
                    OFF_RESET_CTRL: begin
                        if (reg_wdata[0])
                            core_reset_pending_q <= 1'b1;
                        peripheral_reset_hold_q <= reg_wdata[1];
                    end
                    OFF_CLOCK_CTRL: peripheral_clock_enable_q <= reg_wdata[0];
                    OFF_RESET_CAUSE: begin
                        if (reg_wdata[0])
                            cause_external_q <= 1'b0;
                        if (reg_wdata[1] && !core_reset_request)
                            cause_software_q <= 1'b0;
                    end
                    OFF_SW_IRQ: software_irq_q <= reg_wdata[0];
                    default: ;
                endcase
            end

            if (write_ok) begin
                // Domain d is register bit d+1.
                for (int d = 0; d < NUM_CLOCK_DOMAINS; d++) begin
                    if (reg_be[(d + 1) / 8]) begin
                        if (reg_addr == OFF_CLOCK_EN)
                            clock_enable_q[d] <= reg_wdata[d + 1];
                        if (reg_addr == OFF_RESET_HOLD)
                            reset_hold_q[d] <= reg_wdata[d + 1];
                    end
                end
                for (int lane = 0; lane < 4; lane++) begin
                    if (reg_be[lane]) begin
                        if (reg_addr == OFF_SCRATCH0)
                            scratch_q[0][lane*8 +: 8] <= reg_wdata[lane*8 +: 8];
                        if (reg_addr == OFF_SCRATCH1)
                            scratch_q[1][lane*8 +: 8] <= reg_wdata[lane*8 +: 8];
                    end
                end
            end
        end
    end
endmodule : auriga_syscon
