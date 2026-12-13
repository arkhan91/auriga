// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91

// **************************************************************************************
// Module: gray_to_bin
// Description:
//     Combinational Gray-code to binary converter. For each bit index `i` from
//     `WIDTH-1` down to `0`, binary bit `i` is computed as the reduction XOR of
//     `gray_data_i[WIDTH-1:i]`:
//       bin[WIDTH-1] = gray[WIDTH-1]
//       bin[i]       = bin[i+1] ^ gray[i] = ^gray[WIDTH-1:i]
//
// Parameters:
//     WIDTH - Vector width in bits (must be >= 1; default: 4).
//
// Ports:
//     gray_data_i [INPUT]  - Gray-coded input vector.
//     bin_data_o  [OUTPUT] - Converted binary output vector.
//
// Notes:
//     - Purely combinational; no clock or reset is used.
//     - For wide vectors, the reduction XOR tree adds combinational delay across
//       lower bit indices.
// **************************************************************************************

module gray_to_bin #(
    parameter int unsigned WIDTH = 4
) (
    input  logic [WIDTH-1:0] gray_data_i,
    output logic [WIDTH-1:0] bin_data_o
);

    initial begin : p_param_check
        if (WIDTH < 1) begin
            $fatal(1, "gray_to_bin: WIDTH must be >= 1 (got %0d)", WIDTH);
        end
    end

    for (genvar i = 0; i < WIDTH; i++) begin : gen_gray_to_bin
        assign bin_data_o[i] = ^gray_data_i[WIDTH-1:i];
    end

endmodule : gray_to_bin