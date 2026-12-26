// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
module timer (
    input  logic              clk_i,
    input  logic              arst_ni,
    input  tlul_pkg::tl_h2d_t host_i,
    output tlul_pkg::tl_d2h_t device_o,
    output logic              timer_interrupt,
    output logic              pwm_o
);
    import tlul_pkg::*;

    logic [31:0] timer_count_q;
    logic [31:0] timer_compare_q;
    logic [31:0] pwm_period_q;
    logic [31:0] pwm_phase_q;
    logic timer_enable_q;
    logic pwm_enable_q;
    logic pwm_invert_q;
    logic d_valid_q;
    tl_d_chan_t d_q;
    logic request_supported;
    logic request_aligned;

    assign device_o.a_ready = !d_valid_q;
    assign device_o.d_valid = d_valid_q;
    assign device_o.d = d_q;
    assign timer_interrupt = timer_enable_q && (timer_count_q >= timer_compare_q);
    always_comb pwm_o = pwm_invert_q ?
        !(pwm_enable_q && (pwm_period_q != 0) &&
          (pwm_phase_q < timer_compare_q)) :
        (pwm_enable_q && (pwm_period_q != 0) &&
          (pwm_phase_q < timer_compare_q));

    always_comb begin
        request_supported = (host_i.a.opcode == TL_A_GET) ||
                            (host_i.a.opcode == TL_A_PUT_FULL) ||
                            (host_i.a.opcode == TL_A_PUT_PARTIAL);
        request_aligned = (host_i.a.size == 2'd2) &&
                          (host_i.a.address[1:0] == 2'b00);
    end

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            timer_count_q <= '0;
            timer_compare_q <= '0;
            pwm_period_q <= '0;
            pwm_phase_q <= '0;
            timer_enable_q <= 1'b0;
            pwm_enable_q <= 1'b0;
            pwm_invert_q <= 1'b0;
            d_valid_q <= 1'b0;
            d_q <= '0;
        end else begin
            if (timer_enable_q)
                timer_count_q <= timer_count_q + 1'b1;

            if (pwm_enable_q && pwm_period_q != 0) begin
                if (pwm_phase_q >= pwm_period_q - 1'b1)
                    pwm_phase_q <= '0;
                else
                    pwm_phase_q <= pwm_phase_q + 1'b1;
            end

            if (d_valid_q && host_i.d_ready)
                d_valid_q <= 1'b0;

            if (host_i.a_valid && device_o.a_ready) begin
                d_valid_q <= 1'b1;
                d_q <= '0;
                d_q.opcode <= (host_i.a.opcode == TL_A_GET) ?
                              TL_D_ACCESS_ACK_DATA : TL_D_ACCESS_ACK;
                d_q.size <= host_i.a.size;
                d_q.source <= host_i.a.source;
                d_q.denied <= !request_supported || host_i.a.corrupt ||
                              !request_aligned || (host_i.a.address[7:0] > 8'h0c);
                if (host_i.a.opcode == TL_A_GET && request_aligned) begin
                    case (host_i.a.address[7:0])
                        8'h00: d_q.data <= timer_count_q;
                        8'h04: d_q.data <= timer_compare_q;
                        8'h08: d_q.data <= {29'b0, pwm_invert_q, pwm_enable_q,
                                            timer_enable_q};
                        8'h0c: d_q.data <= pwm_period_q;
                        default: d_q.data <= '0;
                    endcase
                end

                if (host_i.a.opcode != TL_A_GET && request_supported &&
                    !host_i.a.corrupt && request_aligned) begin
                    case (host_i.a.address[7:0])
                        8'h00: begin
                            for (int lane = 0; lane < 4; lane++) begin
                                if (host_i.a.mask[lane])
                                    timer_count_q[lane*8 +: 8] <=
                                        host_i.a.data[lane*8 +: 8];
                            end
                        end
                        8'h04: begin
                            for (int lane = 0; lane < 4; lane++) begin
                                if (host_i.a.mask[lane])
                                    timer_compare_q[lane*8 +: 8] <=
                                        host_i.a.data[lane*8 +: 8];
                            end
                        end
                        8'h08: if (host_i.a.mask[0]) begin
                            timer_enable_q <= host_i.a.data[0];
                            pwm_enable_q <= host_i.a.data[1];
                            pwm_invert_q <= host_i.a.data[2];
                        end
                        8'h0c: begin
                            for (int lane = 0; lane < 4; lane++) begin
                                if (host_i.a.mask[lane])
                                    pwm_period_q[lane*8 +: 8] <=
                                        host_i.a.data[lane*8 +: 8];
                            end
                        end
                        default: ;
                    endcase
                end
            end
        end
    end
endmodule
