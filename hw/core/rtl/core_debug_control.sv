// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
module core_debug_control (
    input  logic        clk_i,
    input  logic        arst_ni,
    input  logic        halt_req_i,
    input  logic        resume_i,
    input  logic        step_i,             // Resume for exactly one instruction
    input  logic        fetch_accept_i,
    input  logic        fetch_busy_i,
    input  logic        instruction_valid_i,
    input  logic        decode_valid_i,
    input  logic        execute_valid_i,
    input  logic        memory_valid_i,
    input  logic        writeback_valid_i,
    input  logic        memory_req_i,
    input  logic        mul_div_busy_i,
    output logic        halted_o,
    output logic        fetch_enable_o,
    output logic        fetch_resume_o,
    output logic        gpr_write_enable_o,
    output logic        stepping_o
);

    typedef enum logic [2:0] {
        DEBUG_RUNNING,
        DEBUG_DRAINING,
        DEBUG_HALTED,
        DEBUG_STEPPING,     // Fetching the single instruction of a step
        DEBUG_STEP_DRAIN    // Letting that instruction complete
    } debug_state_t;

    debug_state_t debug_state_q;
    logic pipeline_empty;

    assign pipeline_empty = !instruction_valid_i &&
                            !decode_valid_i &&
                            !execute_valid_i &&
                            !memory_valid_i &&
                            !writeback_valid_i &&
                            !memory_req_i &&
                            !mul_div_busy_i &&
                            !fetch_busy_i;
    assign halted_o = debug_state_q == DEBUG_HALTED;
    assign fetch_enable_o = debug_state_q == DEBUG_RUNNING || debug_state_q == DEBUG_STEPPING;
    assign stepping_o = debug_state_q == DEBUG_STEPPING || debug_state_q == DEBUG_STEP_DRAIN;
    assign fetch_resume_o = resume_i && halted_o;
    assign gpr_write_enable_o = halted_o;

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            debug_state_q <= DEBUG_RUNNING;
        end else begin
            case (debug_state_q)
                DEBUG_RUNNING: begin
                    if (halt_req_i)
                        debug_state_q <= DEBUG_DRAINING;
                end
                DEBUG_DRAINING: begin
                    if (!halt_req_i)
                        debug_state_q <= DEBUG_RUNNING;
                    else if (pipeline_empty)
                        debug_state_q <= DEBUG_HALTED;
                end
                DEBUG_HALTED: begin
                    if (resume_i)
                        debug_state_q <= step_i ? DEBUG_STEPPING : DEBUG_RUNNING;
                end
                DEBUG_STEPPING: begin
                    if (fetch_accept_i)
                        debug_state_q <= DEBUG_STEP_DRAIN;
                end
                DEBUG_STEP_DRAIN: begin
                    if (pipeline_empty)
                        debug_state_q <= DEBUG_HALTED;
                end
                default: debug_state_q <= DEBUG_RUNNING;
            endcase
        end
    end

endmodule : core_debug_control
