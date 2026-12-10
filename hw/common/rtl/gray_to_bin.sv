// SPDX-License-Identifier: MIT
// Copyright (c) 2026 arkhan91
// Gray to Binary Converter
// Converts a Gray-coded input to its Binary equivalent
// **************************************************************************************
// Module: gray_to_bin
// Description:
//     This module converts a Gray-coded input vector to its Binary equivalent.
//     A Gray code is a binary numeral system where two successive values differ 
//     in only one bit. This module uses the XOR operation to calculate each bit 
//     of the Binary equivalent from the Gray-coded input.
//
// Parameter:
//     WIDTH - Specifies the width of the input and output vectors. Default is 4.
//
// Ports:
//     gray_data_i [INPUT]  - The input vector in Gray code format.
//     bin_data_o  [OUTPUT] - The output vector in Binary format.
//
// Functionality:
//     The Binary equivalent is calculated as follows:
//     - The most significant bit (MSB) of the Binary output is the same as the MSB of the Gray input.
//     - Each subsequent bit of the Binary output is the XOR of the previous Binary bit and the corresponding Gray bit.
//     - This process is performed using a generate loop for all bits of the input vector.
//
// Usage Example:
//     gray_to_bin #(.WIDTH(4)) u_gray_to_bin (
//         .gray_data_i(gray_input),
//         .bin_data_o(binary_output)
//     );
//
// Notes:
//     - Ensure the input Gray code follows the correct format for accurate conversion.
//     - This module is fully parameterized to support varying vector widths.
//
// **************************************************************************************

module gray_to_bin #(
    parameter int unsigned WIDTH = 4 // Width of the input/output data
)(
    input  logic [WIDTH-1:0] gray_data_i, // Gray-coded input
    output logic [WIDTH-1:0] bin_data_o   // Binary output
);

    // Generate loop for Gray-to-Binary conversion
    generate
        genvar i;
        for (i = 0; i < WIDTH; i++) begin : gen_gray_to_bin
            // Each binary bit is the XOR of all higher-order Gray bits
            assign bin_data_o[i] = ^gray_data_i[WIDTH-1:i];
        end
    endgenerate

endmodule
