// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91

/***************************************************************************************
File name     : core_branch_predictor.sv
Project       : Auriga
Language      : SystemVerilog
Description   : Dynamic branch predictor of the Auriga core: a direct-mapped branch
                target buffer with a 2-bit saturating counter per entry.
                - The lookup is combinational on the fetch address, so a correctly
                  predicted taken branch or jump costs no extra cycle.
                - An entry is allocated when a branch or jump is first taken. Jumps
                  start strongly taken, conditional branches weakly taken.
                - An entry that predicted a taken transfer for an instruction that is
                  not a branch or jump (the code was overwritten) is removed.
                Predictions are only hints: the execute stage checks every one, so the
                table contents never affect what the program computes.
***************************************************************************************/

import core_pkg::*;

module core_branch_predictor #(
    parameter int unsigned ENTRIES = 16          // Power of two, 2..BTB_MAX_ENTRIES
) (
    input  logic            clk_i,
    input  logic            arst_ni,
    input  logic [31:0]     pc_i,                // Address being fetched
    output prediction_t     prediction_o,
    input  branch_resolve_t resolve_i            // Resolved in execute, one cycle per instruction
);

    localparam int unsigned IndexWidth = $clog2(ENTRIES);
    localparam int unsigned TagWidth   = 30 - IndexWidth;

    // Only the valid bits are reset, so the arrays can map to distributed RAM.
    logic [ENTRIES-1:0]  valid_q;
    logic [TagWidth-1:0] tag_q     [ENTRIES];
    logic [29:0]         target_q  [ENTRIES];    // Word address
    logic [1:0]          counter_q [ENTRIES];    // 00 strongly not taken .. 11 strongly taken

    logic [IndexWidth-1:0] lookup_index, update_index;
    logic [TagWidth-1:0]   lookup_tag, update_tag;
    logic                  update_hit;
    logic                  allocate;
    logic                  invalidate;
    logic [1:0]            counter_d;

    assign lookup_index = pc_i[IndexWidth+1:2];
    assign lookup_tag   = pc_i[31:IndexWidth+2];

    // A jump to itself is never predicted. A memory port may keep answering with the
    // word it returned while the address is unchanged (tlul_core_bridge does), so fetch
    // must move on between two words, or a core spinning on `j .` would never see the
    // code a loader writes there.
    assign prediction_o.taken  = valid_q[lookup_index] && tag_q[lookup_index] == lookup_tag &&
                                 counter_q[lookup_index][1] &&
                                 target_q[lookup_index] != pc_i[31:2];
    assign prediction_o.target = {target_q[lookup_index], 2'b00};

    assign update_index = resolve_i.pc[IndexWidth+1:2];
    assign update_tag   = resolve_i.pc[31:IndexWidth+2];
    assign update_hit   = valid_q[update_index] && tag_q[update_index] == update_tag;

    assign allocate   = resolve_i.valid && resolve_i.branch && resolve_i.taken;
    assign invalidate = resolve_i.valid && !resolve_i.branch && update_hit;

    always_comb begin
        counter_d = counter_q[update_index];
        if (resolve_i.jump)
            counter_d = 2'b11;
        else if (resolve_i.taken) begin
            if (!update_hit)
                counter_d = 2'b10;
            else if (counter_d != 2'b11)
                counter_d = counter_d + 2'b01;
        end else if (counter_d != 2'b00)
            counter_d = counter_d - 2'b01;
    end

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni)
            valid_q <= '0;
        else if (allocate)
            valid_q[update_index] <= 1'b1;
        else if (invalidate)
            valid_q[update_index] <= 1'b0;
    end

    always_ff @(posedge clk_i) begin
        if (allocate) begin
            tag_q[update_index]    <= update_tag;
            target_q[update_index] <= resolve_i.target[31:2];
        end
        if (allocate || (resolve_i.valid && resolve_i.branch && update_hit))
            counter_q[update_index] <= counter_d;
    end

endmodule : core_branch_predictor
