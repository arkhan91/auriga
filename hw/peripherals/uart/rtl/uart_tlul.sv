// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
module uart_tlul (
    input  logic              clk_i,
    input  logic              arst_ni,
    input  tlul_pkg::tl_h2d_t host_i,
    output tlul_pkg::tl_d2h_t device_o,
    input  logic              RX,
    output logic              TX,
    output logic              IRQ_TX,
    output logic              IRQ_RX
);
    import tlul_pkg::*;

    localparam logic [7:0] ADDR_TX      = 8'h00;
    localparam logic [7:0] ADDR_RX      = 8'h04;
    localparam logic [7:0] ADDR_STATUS  = 8'h08;
    localparam logic [7:0] ADDR_CONTROL = 8'h0c;
    localparam logic [7:0] ADDR_BAUD    = 8'h10;

    logic [7:0] tx_data_q;
    logic [7:0] rx_data_q;
    logic [7:0] control_q;
    logic [15:0] baud_div_q;
    logic tx_busy_q;
    logic rx_ready_q;
    logic [3:0] tx_bit_q;
    logic [3:0] rx_bit_q;
    logic [15:0] tx_div_q;
    logic [15:0] rx_div_q;
    logic [7:0] rx_shift_q;
    logic rx_busy_q;
    logic rx_start_sample_q;
    logic tx_start;
    logic rx_clear;
    logic d_valid_q;
    tl_d_chan_t d_q;
    logic a_is_write;
    logic a_known;
    logic a_aligned;

    assign device_o.a_ready = !d_valid_q;
    assign device_o.d_valid = d_valid_q;
    assign device_o.d = d_q;
    assign a_is_write = (host_i.a.opcode == TL_A_PUT_FULL) ||
                        (host_i.a.opcode == TL_A_PUT_PARTIAL);
    assign a_known = (host_i.a.address[7:0] == ADDR_TX) ||
                     (host_i.a.address[7:0] == ADDR_RX) ||
                     (host_i.a.address[7:0] == ADDR_STATUS) ||
                     (host_i.a.address[7:0] == ADDR_CONTROL) ||
                     (host_i.a.address[7:0] == ADDR_BAUD);
    assign a_aligned = (host_i.a.size == 2'd2) &&
                       (host_i.a.address[1:0] == 2'b00);
    assign tx_start = host_i.a_valid && device_o.a_ready &&
                      a_is_write && !host_i.a.corrupt && a_aligned &&
                      host_i.a.mask[0] &&
                      (host_i.a.address[7:0] == ADDR_TX) &&
                      !tx_busy_q;
    assign rx_clear = host_i.a_valid && device_o.a_ready &&
                      host_i.a.opcode == TL_A_GET &&
                      host_i.a.address[7:0] == ADDR_RX;
    assign IRQ_TX = control_q[0] && !tx_busy_q;
    assign IRQ_RX = control_q[1] && rx_ready_q;

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            tx_data_q <= '0;
            control_q <= '0;
            baud_div_q <= 16'd16;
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
                d_q.denied <= !a_known || host_i.a.corrupt || !a_aligned ||
                              !(host_i.a.opcode == TL_A_GET || a_is_write) ||
                              (a_is_write &&
                               (host_i.a.address[7:0] == ADDR_RX ||
                                host_i.a.address[7:0] == ADDR_STATUS)) ||
                              (host_i.a.address[7:0] == ADDR_TX && tx_busy_q);

                if (host_i.a.opcode == TL_A_GET) begin
                    case (host_i.a.address[7:0])
                        ADDR_TX: d_q.data <= {24'b0, tx_data_q};
                        ADDR_RX: d_q.data <= {24'b0, rx_data_q};
                        ADDR_STATUS: d_q.data <= {30'b0, tx_busy_q, rx_ready_q};
                        ADDR_CONTROL: d_q.data <= {24'b0, control_q};
                        ADDR_BAUD: d_q.data <= {16'b0, baud_div_q};
                        default: d_q.data <= '0;
                    endcase
                end

                if (a_is_write && !host_i.a.corrupt && a_aligned &&
                    !(host_i.a.address[7:0] == ADDR_RX ||
                      host_i.a.address[7:0] == ADDR_STATUS) &&
                    !(host_i.a.address[7:0] == ADDR_TX && tx_busy_q)) begin
                    case (host_i.a.address[7:0])
                        ADDR_TX: if (host_i.a.mask[0])
                            tx_data_q <= host_i.a.data[7:0];
                        ADDR_CONTROL: if (host_i.a.mask[0])
                            control_q <= host_i.a.data[7:0];
                        ADDR_BAUD: begin
                            if (host_i.a.mask[0])
                                baud_div_q[7:0] <= host_i.a.data[7:0];
                            if (host_i.a.mask[1])
                                baud_div_q[15:8] <= host_i.a.data[15:8];
                        end
                        default: ;
                    endcase
                end
            end
        end
    end

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            TX <= 1'b1;
            tx_busy_q <= 1'b0;
            tx_bit_q <= '0;
            tx_div_q <= '0;
        end else if (tx_start) begin
            tx_busy_q <= 1'b1;
            tx_bit_q <= '0;
            tx_div_q <= '0;
            TX <= 1'b0;
        end else if (tx_busy_q) begin
            if (tx_div_q >= baud_div_q) begin
                tx_div_q <= '0;
                if (tx_bit_q < 8) begin
                    TX <= tx_data_q[tx_bit_q[2:0]];
                    tx_bit_q <= tx_bit_q + 1'b1;
                end else if (tx_bit_q == 8) begin
                    // Stop bit: the line stays high for one full bit time before the
                    // transmitter reports idle, so a back-to-back start bit is not too early.
                    TX <= 1'b1;
                    tx_bit_q <= tx_bit_q + 1'b1;
                end else begin
                    tx_busy_q <= 1'b0;
                end
            end else begin
                tx_div_q <= tx_div_q + 1'b1;
            end
        end else begin
            TX <= 1'b1;
        end
    end

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            rx_data_q <= '0;
            rx_shift_q <= '0;
            rx_busy_q <= 1'b0;
            rx_start_sample_q <= 1'b0;
            rx_ready_q <= 1'b0;
            rx_bit_q <= '0;
            rx_div_q <= '0;
        end else begin
            if (rx_clear)
                rx_ready_q <= 1'b0;

            if (!rx_busy_q) begin
                if (!RX) begin
                    rx_busy_q <= 1'b1;
                    rx_start_sample_q <= 1'b1;
                    rx_bit_q <= '0;
                    rx_div_q <= baud_div_q >> 1;
                end
            end else if (rx_div_q != 0) begin
                rx_div_q <= rx_div_q - 1'b1;
            end else if (rx_start_sample_q) begin
                if (RX) begin
                    rx_busy_q <= 1'b0;
                    rx_start_sample_q <= 1'b0;
                end else begin
                    rx_start_sample_q <= 1'b0;
                    rx_div_q <= baud_div_q;
                end
            end else if (rx_bit_q < 4'd8) begin
                rx_shift_q[rx_bit_q[2:0]] <= RX;
                rx_bit_q <= rx_bit_q + 1'b1;
                rx_div_q <= baud_div_q;
            end else begin
                if (RX) begin
                    rx_data_q <= rx_shift_q;
                    rx_ready_q <= 1'b1;
                end
                rx_busy_q <= 1'b0;
                rx_start_sample_q <= 1'b0;
            end
        end
    end
endmodule
