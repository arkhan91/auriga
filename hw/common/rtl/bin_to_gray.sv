// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
// **************************************************************************************
// Module: bin_to_gray
// Description:
//     This module converts a Binary input vector to its equivalent Gray-coded output.
//     Gray code is a binary numeral system where two successive values differ by only one bit.
//     It is widely used in digital systems to minimize errors during transitions, 
//     particularly in data communication and rotary encoders.
//
// Parameter:
//     WIDTH - Specifies the width of the input and output vectors (default: 4).
//             This parameter allows the module to be used with Binary inputs of varying lengths.
//
// Ports:
//     bin_data_i  [INPUT]  - The input vector in Binary format. The width is defined by the WIDTH parameter.
//     gray_data_o [OUTPUT] - The output vector in Gray code format. The width is the same as the input.
//
// Functionality:
//     The Gray code equivalent is calculated using the formula:
//         gray_data_o = bin_data_i ^ (bin_data_i >> 1);
//     - The most significant bit (MSB) of the Gray output is the same as the MSB of the Binary input.
//     - Each subsequent Gray bit is the XOR of the corresponding Binary bit and the next higher-order Binary bit.
//
// Usage Example:
//     bin_to_gray #(.WIDTH(4)) u_bin_to_gray (
//         .bin_data_i(binary_input),
//         .gray_data_o(gray_output)
//     );
//
// Notes:
//     - This implementation uses a bitwise XOR operation combined with a right shift,
//       resulting in a compact and efficient design.
//     - Ensure that the Binary input vector is properly aligned for accurate conversion.
//     - This module is parameterized, so you can change the WIDTH to adapt it to your specific requirements.
//
// **************************************************************************************

module bin_to_gray #(
    parameter int unsigned WIDTH = 8 // Width of the input/output data
)(
    input  logic [WIDTH-1:0] bin_data_i, // Binary input
    output logic [WIDTH-1:0] gray_data_o // Gray-coded output
);

    // Compute Gray code: Each bit is the XOR of the current Binary bit and the next higher-order Binary bit
    assign gray_data_o = bin_data_i ^ (bin_data_i >> 1);

endmodule