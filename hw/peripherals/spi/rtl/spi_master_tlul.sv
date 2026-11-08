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
module spi_master_tlul (
    input  logic              clk_i,
    input  logic              arst_ni,
    input  tlul_pkg::tl_h2d_t host_i,
    output tlul_pkg::tl_d2h_t device_o,
    output logic              IRQ,
    output logic              SCLK,
    output logic              MOSI,
    input  logic              MISO,
    output logic              SS
);
    import tlul_pkg::*;

    localparam logic [7:0] ADDR_CMD     = 8'h00;
    localparam logic [7:0] ADDR_TX      = 8'h04;
    localparam logic [7:0] ADDR_RX      = 8'h08;
    localparam logic [7:0] ADDR_STATUS  = 8'h0c;
    localparam logic [7:0] ADDR_CONTROL = 8'h10;
    localparam logic [7:0] ADDR_BAUD    = 8'h14;

    logic [7:0] tx_data_q;
    logic [7:0] rx_data_q;
    logic [7:0] control_q;
    logic [15:0] baud_div_q;
    logic [2:0] bit_q;
    logic [15:0] baud_count_q;
    logic busy_q;
    logic done_q;
    logic start_spi;
    logic d_valid_q;
    tl_d_chan_t d_q;
    logic a_known;
    logic a_is_write;
    logic a_aligned;

    assign device_o.a_ready = !d_valid_q;
    assign device_o.d_valid = d_valid_q;
    assign device_o.d = d_q;
    assign a_is_write = (host_i.a.opcode == TL_A_PUT_FULL) ||
                        (host_i.a.opcode == TL_A_PUT_PARTIAL);
    assign a_known = (host_i.a.address[7:0] == ADDR_CMD) ||
                     (host_i.a.address[7:0] == ADDR_TX) ||
                     (host_i.a.address[7:0] == ADDR_RX) ||
                     (host_i.a.address[7:0] == ADDR_STATUS) ||
                     (host_i.a.address[7:0] == ADDR_CONTROL) ||
                     (host_i.a.address[7:0] == ADDR_BAUD);
    assign a_aligned = (host_i.a.size == 2'd2) &&
                       (host_i.a.address[1:0] == 2'b00);
    assign start_spi = host_i.a_valid && device_o.a_ready &&
                       a_is_write && !host_i.a.corrupt && a_aligned &&
                       (host_i.a.address[7:0] == ADDR_CMD) &&
                       host_i.a.data[0] && !busy_q;
    assign IRQ = control_q[0] && done_q;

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
                              (busy_q && host_i.a.address[7:0] == ADDR_CMD) ||
                              (a_is_write &&
                               (host_i.a.address[7:0] == ADDR_RX ||
                                host_i.a.address[7:0] == ADDR_STATUS));

                if (host_i.a.opcode == TL_A_GET) begin
                    case (host_i.a.address[7:0])
                        ADDR_CMD: d_q.data <= '0;
                        ADDR_TX: d_q.data <= {24'b0, tx_data_q};
                        ADDR_RX: d_q.data <= {24'b0, rx_data_q};
                        ADDR_STATUS: d_q.data <= {30'b0, busy_q, done_q};
                        ADDR_CONTROL: d_q.data <= {24'b0, control_q};
                        ADDR_BAUD: d_q.data <= {16'b0, baud_div_q};
                        default: d_q.data <= '0;
                    endcase
                end

                if (a_is_write && !host_i.a.corrupt && a_aligned &&
                    !(busy_q && host_i.a.address[7:0] == ADDR_CMD) &&
                    !(host_i.a.address[7:0] == ADDR_RX ||
                      host_i.a.address[7:0] == ADDR_STATUS)) begin
                    case (host_i.a.address[7:0])
                        ADDR_TX: if (host_i.a.mask[0])
                            tx_data_q <= host_i.a.data[7:0];
                        ADDR_CMD: ;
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
            SCLK <= 1'b0;
            MOSI <= 1'b0;
            SS <= 1'b1;
            busy_q <= 1'b0;
            done_q <= 1'b0;
            bit_q <= '0;
            baud_count_q <= '0;
            rx_data_q <= '0;
        end else if (start_spi) begin
            SCLK <= 1'b0;
            SS <= 1'b0;
            MOSI <= tx_data_q[7];
            busy_q <= 1'b1;
            done_q <= 1'b0;
            bit_q <= '0;
            baud_count_q <= '0;
            rx_data_q <= '0;
        end else if (busy_q) begin
            if (baud_count_q >= baud_div_q) begin
                baud_count_q <= '0;
                SCLK <= ~SCLK;
                if (!SCLK) begin
                    rx_data_q[7-bit_q] <= MISO;
                end else if (bit_q == 3'd7) begin
                    busy_q <= 1'b0;
                    SS <= 1'b1;
                    done_q <= 1'b1;
                end else begin
                    bit_q <= bit_q + 1'b1;
                    MOSI <= tx_data_q[6-bit_q];
                end
            end else begin
                baud_count_q <= baud_count_q + 1'b1;
            end
        end
    end
endmodule
