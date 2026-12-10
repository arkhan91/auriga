// SPDX-License-Identifier: MIT
// Copyright (c) 2026 arkhan91
// Static not-taken predictor. A taken branch redirects and flushes fetch/decode.
module BranchPredictionUnit (
    input  logic        clk_i,
    input  logic        arst_ni,
    input  logic [31:0] PC,
    input  logic        exception_i,
    input  logic        Branch,
    input  logic        BranchTaken,
    input  logic [31:0] BranchTarget,
    output logic [31:0] PredictedPC,
    output logic        Flush_IF,
    output logic        Flush_ID
);

    assign PredictedPC = PC + 32'd4;
    assign Flush_IF = Branch && BranchTaken;
    assign Flush_ID = Flush_IF;

endmodule : BranchPredictionUnit
