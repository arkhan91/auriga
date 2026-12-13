// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91

// *****************************************************************************
// Module: lfsr
// Description:
//     Fibonacci linear-feedback shift register. On each enabled clock edge
//     (`en_i` high), shifts `state_q` left and shifts in the XOR of state bits
//     selected by `POLYNOMIAL`. `data_o` exposes the lower `DATA_WIDTH` bits
//     of the current state.
//
// Parameters:
//     LFSR_WIDTH - State register width in bits (must be >= 2; default: 32).
//     DATA_WIDTH - Output width in bits (must be in [1, LFSR_WIDTH]; default: 8).
//     POLYNOMIAL - Feedback tap mask; bit 0 corresponds to `state_q[0]`.
//     SEED       - Nonzero initial state loaded on asynchronous active-low reset.
//
// Notes:
//     - A nonzero `SEED` is required to avoid the all-zero lock-up state.
//     - Choose `POLYNOMIAL` taps appropriate for `LFSR_WIDTH` if maximal-length
//       sequences are desired.
//     - When `en_i` is low, `state_q` holds its current value.
// *****************************************************************************

module lfsr #(
    parameter int unsigned           LFSR_WIDTH = 32,
    parameter int unsigned           DATA_WIDTH = 8,
    parameter logic [LFSR_WIDTH-1:0] POLYNOMIAL = 32'h04C1_1DB7,
    parameter logic [LFSR_WIDTH-1:0] SEED       = 32'hDEAD_BEEF
) (
    input  logic                  clk_i,
    input  logic                  arst_ni,
    input  logic                  en_i,
    output logic [DATA_WIDTH-1:0] data_o
);

    initial begin : p_param_check
        if (LFSR_WIDTH < 2) begin
            $fatal(1, "lfsr: LFSR_WIDTH must be >= 2 (got %0d)", LFSR_WIDTH);
        end
        if (DATA_WIDTH == 0 || DATA_WIDTH > LFSR_WIDTH) begin
            $fatal(1, "lfsr: DATA_WIDTH must be in [1..%0d] (got %0d)", LFSR_WIDTH, DATA_WIDTH);
        end
        if (POLYNOMIAL == '0) begin
            $fatal(1, "lfsr: POLYNOMIAL must be nonzero");
        end
        if (SEED == '0) begin
            $fatal(1, "lfsr: SEED must be nonzero to avoid lock-up");
        end
    end

    logic [LFSR_WIDTH-1:0] state_q;
    logic                  feedback_bit;

    assign feedback_bit = ^(state_q & POLYNOMIAL);
    assign data_o       = state_q[DATA_WIDTH-1:0];

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            state_q <= SEED;
        end else if (en_i) begin
            state_q <= {state_q[LFSR_WIDTH-2:0], feedback_bit};
        end
    end

endmodule : lfsr