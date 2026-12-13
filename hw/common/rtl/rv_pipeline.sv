// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
// *****************************************************************************
// Module: rv_pipeline
// Description:
//     Configurable-depth elastic pipeline using ready/valid flow control.
//     Each stage stores one item. Data advances only when its destination
//     stage can accept it; downstream backpressure propagates to ready_o.
//
// Parameters:
//     DATA_WIDTH - Width of each payload.
//     STAGES     - Number of registered storage stages (at least 1).
//
// Handshake:
//     A transfer occurs on a rising clock edge when valid and ready are both
//     high. Reset asynchronously clears all valid bits and stored payloads.
// *****************************************************************************
module rv_pipeline #(
    parameter int unsigned DATA_WIDTH = 32,
    parameter int unsigned STAGES = 2
) (
    input  logic                  clk_i,
    input  logic                  arst_ni,
    input  logic                  valid_i,
    output logic                  ready_o,
    input  logic [DATA_WIDTH-1:0] data_i,
    output logic                  valid_o,
    input  logic                  ready_i,
    output logic [DATA_WIDTH-1:0] data_o
);

    logic [STAGES-1:0] valid_q;
    logic [DATA_WIDTH-1:0] data_q [STAGES-1:0];
    logic [STAGES:0] stage_ready;

    initial begin
        if (DATA_WIDTH == 0)
            $error("rv_pipeline: DATA_WIDTH must be nonzero");
        if (STAGES == 0)
            $error("rv_pipeline: STAGES must be at least one");
    end

    always_comb begin
        stage_ready[STAGES] = ready_i;
        for (int stage = STAGES - 1; stage >= 0; stage--)
            stage_ready[stage] = !valid_q[stage] || stage_ready[stage+1];
    end

    assign ready_o = stage_ready[0];
    assign valid_o = valid_q[STAGES-1];
    assign data_o = data_q[STAGES-1];

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            valid_q <= '0;
            for (int stage = 0; stage < STAGES; stage++)
                data_q[stage] <= '0;
        end else begin
            for (int stage = 0; stage < STAGES; stage++) begin
                if (stage_ready[stage]) begin
                    if (stage == 0) begin
                        valid_q[stage] <= valid_i;
                        if (valid_i)
                            data_q[stage] <= data_i;
                    end else begin
                        valid_q[stage] <= valid_q[stage-1];
                        if (valid_q[stage-1])
                            data_q[stage] <= data_q[stage-1];
                    end
                end
            end
        end
    end

endmodule : rv_pipeline
