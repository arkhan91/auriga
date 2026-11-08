/*
MIT License

Copyright (c) 2020 arkhan91

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/
module riscv_debug_tap #(
    parameter logic [31:0] IDCODE = 32'h10E3_1913
) (
    input  logic        tck_i,
    input  logic        tms_i,
    input  logic        tdi_i,
    input  logic        trst_ni,
    output logic        tdo_o,
    output logic        tdo_oe_o,
    input  logic        clk_i,
    input  logic        arst_ni,
    output logic        dmi_req_o,
    output logic [6:0]  dmi_addr_o,
    output logic [1:0]  dmi_op_o,
    output logic [31:0] dmi_data_o,
    input  logic        dmi_resp_valid_i,
    input  logic [1:0]  dmi_resp_op_i,
    input  logic [31:0] dmi_resp_data_i
);
    localparam logic [4:0] IR_IDCODE = 5'h01;
    localparam logic [4:0] IR_DTMCS  = 5'h10;
    localparam logic [4:0] IR_DMI    = 5'h11;
    localparam logic [4:0] IR_BYPASS = 5'h1F;

    typedef enum logic [3:0] {
        TEST_LOGIC_RESET = 4'd0,
        RUN_TEST_IDLE    = 4'd1,
        SELECT_DR_SCAN   = 4'd2,
        CAPTURE_DR       = 4'd3,
        SHIFT_DR         = 4'd4,
        EXIT1_DR         = 4'd5,
        PAUSE_DR         = 4'd6,
        EXIT2_DR         = 4'd7,
        UPDATE_DR        = 4'd8,
        SELECT_IR_SCAN   = 4'd9,
        CAPTURE_IR       = 4'd10,
        SHIFT_IR         = 4'd11,
        EXIT1_IR         = 4'd12,
        PAUSE_IR         = 4'd13,
        EXIT2_IR         = 4'd14,
        UPDATE_IR        = 4'd15
    } tap_state_t;

    tap_state_t state_q, state_d;
    logic [4:0] instruction_q, instruction_shift_q;
    logic [40:0] dmi_shift_q;
    logic [31:0] dtmcs_shift_q;
    logic bypass_q;
    logic [1:0] dmi_error_q;
    logic [31:0] dmi_response_data_tck_q;
    logic [1:0] dmi_response_op_tck_q;
    logic [6:0] dmi_response_addr_tck_q;

    logic dmi_req_toggle_q;
    logic [6:0] dmi_addr_tck_q;
    logic [1:0] dmi_op_tck_q;
    logic [31:0] dmi_data_tck_q;
    logic dmi_response_toggle_clk_q;
    logic dmi_response_toggle_sync1_q, dmi_response_toggle_sync2_q;
    logic dmi_response_toggle_seen_q;
    logic dmi_req_toggle_sync1_q, dmi_req_toggle_sync2_q;
    logic dmi_req_toggle_seen_q;
    logic [31:0] dmi_response_data_clk_q;
    logic [1:0] dmi_response_op_clk_q;
    logic [6:0] dmi_response_addr_clk_q;
    logic tap_reset_ni;

    assign tap_reset_ni = arst_ni && trst_ni;

    always_comb begin
        state_d = state_q;
        case (state_q)
            TEST_LOGIC_RESET: state_d = tms_i ? TEST_LOGIC_RESET : RUN_TEST_IDLE;
            RUN_TEST_IDLE:    state_d = tms_i ? SELECT_DR_SCAN : RUN_TEST_IDLE;
            SELECT_DR_SCAN:   state_d = tms_i ? SELECT_IR_SCAN : CAPTURE_DR;
            CAPTURE_DR:       state_d = tms_i ? EXIT1_DR : SHIFT_DR;
            SHIFT_DR:         state_d = tms_i ? EXIT1_DR : SHIFT_DR;
            EXIT1_DR:         state_d = tms_i ? UPDATE_DR : PAUSE_DR;
            PAUSE_DR:         state_d = tms_i ? EXIT2_DR : PAUSE_DR;
            EXIT2_DR:         state_d = tms_i ? UPDATE_DR : SHIFT_DR;
            UPDATE_DR:        state_d = tms_i ? SELECT_DR_SCAN : RUN_TEST_IDLE;
            SELECT_IR_SCAN:   state_d = tms_i ? TEST_LOGIC_RESET : CAPTURE_IR;
            CAPTURE_IR:       state_d = tms_i ? EXIT1_IR : SHIFT_IR;
            SHIFT_IR:         state_d = tms_i ? EXIT1_IR : SHIFT_IR;
            EXIT1_IR:         state_d = tms_i ? UPDATE_IR : PAUSE_IR;
            PAUSE_IR:         state_d = tms_i ? EXIT2_IR : PAUSE_IR;
            EXIT2_IR:         state_d = tms_i ? UPDATE_IR : SHIFT_IR;
            UPDATE_IR:        state_d = tms_i ? SELECT_DR_SCAN : RUN_TEST_IDLE;
            default:          state_d = TEST_LOGIC_RESET;
        endcase
    end

    always_ff @(posedge tck_i or negedge tap_reset_ni) begin
        if (!tap_reset_ni) begin
            state_q <= TEST_LOGIC_RESET;
            instruction_q <= IR_IDCODE;
            instruction_shift_q <= '0;
            dmi_shift_q <= '0;
            dtmcs_shift_q <= '0;
            bypass_q <= 1'b0;
            dmi_error_q <= 2'b00;
            dmi_response_data_tck_q <= '0;
            dmi_response_op_tck_q <= 2'b00;
            dmi_response_addr_tck_q <= '0;
            dmi_addr_tck_q <= '0;
            dmi_op_tck_q <= 2'b00;
            dmi_data_tck_q <= '0;
        end else begin
            state_q <= state_d;

            if (dmi_response_toggle_sync2_q != dmi_response_toggle_seen_q) begin
                dmi_response_data_tck_q <= dmi_response_data_clk_q;
                dmi_response_op_tck_q <= dmi_response_op_clk_q;
                dmi_response_addr_tck_q <= dmi_response_addr_clk_q;
                if (dmi_response_op_clk_q != 2'b00)
                    dmi_error_q <= dmi_response_op_clk_q;
            end

            case (state_q)
                TEST_LOGIC_RESET: begin
                    instruction_q <= IR_IDCODE;
                    dmi_error_q <= 2'b00;
                end
                CAPTURE_IR: instruction_shift_q <= 5'b00001;
                SHIFT_IR: instruction_shift_q <= {tdi_i, instruction_shift_q[4:1]};
                UPDATE_IR: instruction_q <= instruction_shift_q;
                CAPTURE_DR: begin
                    case (instruction_q)
                        IR_IDCODE: dmi_shift_q <= {9'b0, IDCODE};
                        IR_DTMCS: begin
                            dtmcs_shift_q <= {14'b0, 3'b000, 3'b111,
                                              dmi_error_q, 6'd7, 4'd1};
                        end
                        IR_DMI: begin
                            if (dmi_response_toggle_sync2_q != dmi_response_toggle_seen_q)
                                dmi_shift_q <= {
                                    dmi_response_addr_clk_q, dmi_response_data_clk_q,
                                    dmi_response_op_clk_q
                                };
                            else
                                dmi_shift_q <= {
                                    dmi_response_addr_tck_q, dmi_response_data_tck_q,
                                    dmi_response_op_tck_q
                                };
                        end
                        IR_BYPASS: bypass_q <= 1'b0;
                        default: bypass_q <= 1'b0;
                    endcase
                end
                SHIFT_DR: begin
                    case (instruction_q)
                        IR_DTMCS: dtmcs_shift_q <= {tdi_i, dtmcs_shift_q[31:1]};
                        IR_BYPASS: bypass_q <= tdi_i;
                        IR_IDCODE, IR_DMI: dmi_shift_q <= {tdi_i, dmi_shift_q[40:1]};
                        default: bypass_q <= tdi_i;
                    endcase
                end
                UPDATE_DR: begin
                    case (instruction_q)
                        IR_DTMCS: begin
                            if (dtmcs_shift_q[16]) begin
                                dmi_error_q <= 2'b00;
                                dmi_response_op_tck_q <= 2'b00;
                            end
                        end

                        IR_DMI: begin
                            if (dmi_shift_q[1:0] != 2'b00) begin
                                if (dmi_req_toggle_q != dmi_response_toggle_sync2_q) begin
                                    dmi_error_q <= 2'b11;
                                    dmi_response_addr_tck_q <= dmi_shift_q[40:34];
                                    dmi_response_data_tck_q <= '0;
                                    dmi_response_op_tck_q <= 2'b11;
                                end else if (dmi_error_q != 2'b00) begin
                                    dmi_error_q <= dmi_error_q;
                                end else begin
                                    dmi_addr_tck_q <= dmi_shift_q[40:34];
                                    dmi_data_tck_q <= dmi_shift_q[33:2];
                                    dmi_op_tck_q <= dmi_shift_q[1:0];
                                    dmi_req_toggle_q <= ~dmi_req_toggle_q;
                                end
                            end
                        end
                        default: begin
                        end
                    endcase
                end
                default: begin
                end
            endcase
        end
    end

    always_ff @(posedge tck_i or negedge arst_ni) begin
        if (!arst_ni) begin
            dmi_response_toggle_sync1_q <= 1'b0;
            dmi_response_toggle_sync2_q <= 1'b0;
            dmi_response_toggle_seen_q <= 1'b0;
        end else if (trst_ni) begin
            dmi_response_toggle_sync1_q <= dmi_response_toggle_clk_q;
            dmi_response_toggle_sync2_q <= dmi_response_toggle_sync1_q;
            if (dmi_response_toggle_sync2_q != dmi_response_toggle_seen_q)
                dmi_response_toggle_seen_q <= dmi_response_toggle_sync2_q;
        end
    end

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            dmi_req_toggle_sync1_q <= 1'b0;
            dmi_req_toggle_sync2_q <= 1'b0;
            dmi_req_toggle_seen_q <= 1'b0;
            dmi_response_toggle_clk_q <= 1'b0;
            dmi_req_o <= 1'b0;
            dmi_response_data_clk_q <= '0;
            dmi_response_op_clk_q <= 2'b00;
            dmi_response_addr_clk_q <= '0;
            dmi_addr_o <= '0;
            dmi_op_o <= 2'b00;
            dmi_data_o <= '0;
        end else begin
            dmi_req_o <= 1'b0;
            dmi_req_toggle_sync1_q <= dmi_req_toggle_q;
            dmi_req_toggle_sync2_q <= dmi_req_toggle_sync1_q;

            if (dmi_req_toggle_sync2_q != dmi_req_toggle_seen_q) begin
                dmi_req_toggle_seen_q <= dmi_req_toggle_sync2_q;
                dmi_addr_o <= dmi_addr_tck_q;
                dmi_op_o <= dmi_op_tck_q;
                dmi_data_o <= dmi_data_tck_q;
                dmi_req_o <= 1'b1;
            end

            if (dmi_resp_valid_i) begin
                dmi_response_data_clk_q <= dmi_resp_data_i;
                dmi_response_op_clk_q <= dmi_resp_op_i;
                dmi_response_addr_clk_q <= dmi_addr_o;
                dmi_response_toggle_clk_q <= ~dmi_response_toggle_clk_q;
            end
        end
    end

    always_comb begin
        case (instruction_q)
            IR_IDCODE: begin
                tdo_o = dmi_shift_q[0];
                tdo_oe_o = state_q == SHIFT_DR;
            end
            IR_DTMCS: begin
                tdo_o = dtmcs_shift_q[0];
                tdo_oe_o = state_q == SHIFT_DR;
            end
            IR_DMI: begin
                tdo_o = dmi_shift_q[0];
                tdo_oe_o = state_q == SHIFT_DR;
            end
            IR_BYPASS: begin
                tdo_o = bypass_q;
                tdo_oe_o = state_q == SHIFT_DR;
            end
            default: begin
                tdo_o = bypass_q;
                tdo_oe_o = state_q == SHIFT_DR;
            end
        endcase
        if (state_q == SHIFT_IR) begin
            tdo_o = instruction_shift_q[0];
            tdo_oe_o = 1'b1;
        end
    end
endmodule
