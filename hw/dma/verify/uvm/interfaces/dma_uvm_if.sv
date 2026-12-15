// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Pins of tlul_dma: clock, reset, the TileLink-UL control port, the DMA host
// port and the interrupt. Components drive requests on the falling clock edge
// and sample on the rising edge, so they always see the values the DUT sees.
interface dma_uvm_if;
    import tlul_pkg::*;

    logic    clk_i   = 1'b0;
    logic    arst_ni = 1'b0;
    tl_h2d_t control_host;     // register access requests into the DMA
    tl_d2h_t control_device;   // register access responses from the DMA
    tl_h2d_t dma_host;         // memory requests issued by the DMA
    tl_d2h_t dma_device;       // memory responses driven by the testbench
    logic    irq;

    // Advances on the falling edge so every sampler of a rising edge reads the
    // same value; events from different monitors can be ordered by it.
    longint unsigned cycle = 0;
    always @(negedge clk_i) cycle <= cycle + 1;
endinterface
