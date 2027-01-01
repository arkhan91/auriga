// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Clock controller: derives one gated clock per clock domain from the root clock. All
// clocks come from clk_i and are edge aligned, so signals between the domains and the
// always-on logic (on clk_i itself) need no synchronizers.
//
//   core domain         stopped while the core sleeps in WFI; runs during a core reset
//   software domains    run while software enables them, and until every bus request
//                       already issued to or by the domain has completed
//   automatic domains   (AUTO_MASK) run only while they have bus work, and in reset
//
// The controller only gates. Whether a request may enter a stopped domain is decided
// by the bus isolation cells (auriga_tlul_isolate) in front of the domain.
module auriga_clock_ctrl #(
    parameter int unsigned NUM_DOMAINS = 1,          // device domains, besides the core's
    parameter logic [NUM_DOMAINS-1:0] AUTO_MASK = '0,
    parameter bit ENABLE_GATING = 1'b1               // 0: every clock is clk_i
) (
    input  logic                   clk_i,
    input  logic                   test_en_i,
    input  logic                   core_sleep_i,
    input  logic                   core_reset_ni_i,
    input  logic [NUM_DOMAINS-1:0] sw_enable_i,      // enabled and not held in reset by software
    input  logic [NUM_DOMAINS-1:0] active_i,         // a bus request is presented or outstanding
    input  logic [NUM_DOMAINS-1:0] reset_ni_i,
    output logic                   core_clk_o,
    output logic [NUM_DOMAINS-1:0] clk_o,
    output logic                   core_running_o,
    output logic [NUM_DOMAINS-1:0] running_o
);
    logic                   core_enable;
    logic [NUM_DOMAINS-1:0] enable;

    assign core_enable = !core_sleep_i || !core_reset_ni_i;

    always_comb begin
        for (int d = 0; d < NUM_DOMAINS; d++) begin
            enable[d] = active_i[d] ||
                        (AUTO_MASK[d] ? !reset_ni_i[d] : sw_enable_i[d]);
        end
    end

    assign core_running_o = !ENABLE_GATING || core_enable;
    assign running_o = ENABLE_GATING ? enable : '1;

    if (ENABLE_GATING) begin : gen_gated
        auriga_clock_gate u_core_gate (
            .clk_i(clk_i),
            .en_i(core_enable),
            .test_en_i(test_en_i),
            .clk_o(core_clk_o)
        );

        for (genvar d = 0; d < NUM_DOMAINS; d++) begin : gen_domain
            auriga_clock_gate u_gate (
                .clk_i(clk_i),
                .en_i(enable[d]),
                .test_en_i(test_en_i),
                .clk_o(clk_o[d])
            );
        end
    end else begin : gen_ungated
        assign core_clk_o = clk_i;
        assign clk_o = {NUM_DOMAINS{clk_i}};
    end
endmodule : auriga_clock_ctrl
