// SPDX-License-Identifier: MIT
// Copyright (c) 2026 arkhan91
// *****************************************************************************
// Module: lfsr
// Description:
//     Fibonacci linear-feedback shift register. At each enabled clock edge,
//     shifts the state left and inserts the XOR of state bits selected by
//     POLYNOMIAL. data_o exposes the low DATA_WIDTH bits of the current state.
//
// Parameters:
//     LFSR_WIDTH - State width, at least 2 bits.
//     DATA_WIDTH - Number of low state bits exposed at data_o.
//     POLYNOMIAL - Feedback tap mask; bit 0 selects state bit 0.
//     SEED       - Nonzero state loaded by asynchronous active-low reset.
//
// Notes:
//     A nonzero seed is required to avoid the all-zero lock state. Select taps
//     appropriate for LFSR_WIDTH; not every polynomial produces a maximal
//     sequence. en_i low holds the current state.
// *****************************************************************************
module lfsr #(
    parameter int unsigned LFSR_WIDTH = 32,
    parameter int unsigned DATA_WIDTH = 8,
    parameter logic [LFSR_WIDTH-1:0] POLYNOMIAL = 32'h04C1_1DB7,
    parameter logic [LFSR_WIDTH-1:0] SEED = 32'hDEAD_BEEF
) (
    input  logic                  clk_i,
    input  logic                  arst_ni,
    input  logic                  en_i,
    output logic [DATA_WIDTH-1:0] data_o
);

    logic [LFSR_WIDTH-1:0] state_q;
    logic feedback;

    initial begin
        if (LFSR_WIDTH < 2)
            $error("lfsr: LFSR_WIDTH must be at least 2");
        if (DATA_WIDTH == 0 || DATA_WIDTH > LFSR_WIDTH)
            $error("lfsr: DATA_WIDTH must be between 1 and LFSR_WIDTH");
        if (POLYNOMIAL == '0)
            $error("lfsr: POLYNOMIAL must have at least one tap");
        if (SEED == '0)
            $error("lfsr: SEED must be nonzero for a maximal-length LFSR");
    end

    assign feedback = ^(state_q & POLYNOMIAL);
    assign data_o = state_q[DATA_WIDTH-1:0];

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni)
            state_q <= SEED;
        else if (en_i)
            state_q <= {state_q[LFSR_WIDTH-2:0], feedback};
    end

endmodule : lfsr
