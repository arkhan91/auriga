// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
module gpio (
    input  logic              clk_i,
    input  logic              arst_ni,
    input  tlul_pkg::tl_h2d_t host_i,
    output tlul_pkg::tl_d2h_t device_o,
    output logic [31:0]       gpio_out,
    output logic              gpio_altfunc_o
);
    import tlul_pkg::*;

    logic [31:0] gpio_reg_q;
    logic gpio_altfunc_q;
    logic d_valid_q;
    tl_d_chan_t d_q;
    logic request_supported;

    assign device_o.a_ready = !d_valid_q;
    assign device_o.d_valid = d_valid_q;
    assign device_o.d = d_q;
    assign gpio_out = gpio_reg_q;
    assign gpio_altfunc_o = gpio_altfunc_q;

    always_comb begin
        request_supported = (host_i.a.opcode == TL_A_GET) ||
                            (host_i.a.opcode == TL_A_PUT_FULL) ||
                            (host_i.a.opcode == TL_A_PUT_PARTIAL);
        request_supported = request_supported &&
                            ((host_i.a.address[7:0] == 8'h00) ||
                             (host_i.a.address[7:0] == 8'h04));
    end

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            gpio_reg_q <= '0;
            gpio_altfunc_q <= 1'b1;
            d_valid_q <= 1'b0;
            d_q <= '0;
        end else begin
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
                              (host_i.a.size != 2'd2) ||
                              (host_i.a.address[1:0] != 2'b00);
                if (host_i.a.opcode == TL_A_GET) begin
                    if (host_i.a.address[7:0] == 8'h00)
                        d_q.data <= gpio_reg_q;
                    else if (host_i.a.address[7:0] == 8'h04)
                        d_q.data <= {31'b0, gpio_altfunc_q};
                end

                if (request_supported && host_i.a.opcode != TL_A_GET &&
                    host_i.a.size == 2'd2 && host_i.a.address[1:0] == 2'b00 &&
                    !host_i.a.corrupt) begin
                    if (host_i.a.address[7:0] == 8'h00) begin
                        for (int lane = 0; lane < 4; lane++) begin
                            if (host_i.a.mask[lane])
                                gpio_reg_q[lane*8 +: 8] <= host_i.a.data[lane*8 +: 8];
                        end
                    end else if (host_i.a.address[7:0] == 8'h04 &&
                                 host_i.a.mask[0]) begin
                        gpio_altfunc_q <= host_i.a.data[0];
                    end
                end
            end
        end
    end
endmodule
