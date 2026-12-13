// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
// *****************************************************************************
// Module: crc
// Description:
//     Combinational, MSB-first CRC update for one data word. crc_i is the
//     current CRC state and crc_o is the next state after data_i is consumed.
//     The polynomial parameter omits its x^CRC_WIDTH coefficient.
//
// Parameters:
//     CRC_WIDTH  - CRC state width.
//     DATA_WIDTH - Number of input bits processed per update.
//     POLYNOMIAL - CRC polynomial lower coefficients (MSB-first convention).
//
// Notes:
//     Initialization, final XOR, byte order, and any bit reflection are the
//     caller's responsibility. Chaining crc_o to crc_i processes a stream.
// *****************************************************************************
module crc #(
    parameter int unsigned CRC_WIDTH = 32,
    parameter int unsigned DATA_WIDTH = 8,
    parameter logic [CRC_WIDTH-1:0] POLYNOMIAL = 32'h04C1_1DB7
) (
    input  logic [CRC_WIDTH-1:0] crc_i,
    input  logic [DATA_WIDTH-1:0] data_i,
    output logic [CRC_WIDTH-1:0] crc_o
);

    logic [CRC_WIDTH-1:0] crc_next;
    logic feedback;

    initial begin
        if (CRC_WIDTH < 2 || DATA_WIDTH == 0)
            $error("crc: CRC_WIDTH must be at least 2 and DATA_WIDTH must be nonzero");
        if (POLYNOMIAL == '0)
            $error("crc: POLYNOMIAL must be nonzero");
    end

    always_comb begin
        crc_next = crc_i;
        for (int bit_index = DATA_WIDTH - 1; bit_index >= 0; bit_index--) begin
            feedback = crc_next[CRC_WIDTH-1] ^ data_i[bit_index];
            crc_next = crc_next << 1;
            if (feedback)
                crc_next = crc_next ^ POLYNOMIAL;
        end
    end

    assign crc_o = crc_next;

endmodule : crc
