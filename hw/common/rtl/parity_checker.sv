// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
// *****************************************************************************
// Module: parity_checker
// Description:
//     Combinational parity generator and checker. parity_o is the parity bit
//     expected for data_i; error_o flags when the received parity_i differs.
//
// Parameters:
//     DATA_WIDTH - Number of data bits.
//     ODD_PARITY - 0 selects even parity; 1 selects odd parity.
// *****************************************************************************
module parity_checker #(
    parameter int unsigned DATA_WIDTH = 8,
    parameter bit ODD_PARITY = 1'b0
) (
    input  logic [DATA_WIDTH-1:0] data_i,
    input  logic                  parity_i,
    output logic                  parity_o,
    output logic                  error_o
);

    initial begin
        if (DATA_WIDTH == 0)
            $error("parity_checker: DATA_WIDTH must be nonzero");
    end

    assign parity_o = ^data_i ^ ODD_PARITY;
    assign error_o = parity_i != parity_o;

endmodule : parity_checker
