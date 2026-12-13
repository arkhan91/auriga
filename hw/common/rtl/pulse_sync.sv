// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91

module pulse_sync (
    input  logic                wclk_i,
    input  logic                warst_ni,
    input  logic                wpulse_i,
    input  logic                rclk_i,
    input  logic                rarst_ni,
    output logic                pulse_o
);

logic wpulse_q;
logic rpulse_sync;


always_ff @(posedge wclk_i or negedge warst_ni) begin
    if (!warst_ni) begin
        wpulse_q <= '0;
    end else begin
        if(wpulse_i) begin
            wpulse_q <= ~ wpulse_q;
        end
    end     
end


edge_detector  #(
    .LEVELS(2)
) u_edge_detector(
    .clk_i(wclk_i),
    .arst_ni(warst_ni),
    .data_i(wpulse_q),
    .data_o(),
    .pulse_o(pulse_o),
    .falling_edge_o(),
    .rising_edge_o()
);



endmodule : pulse_sync;