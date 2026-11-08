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
module tlul_dma #(
    parameter logic [3:0] SOURCE_ID = 4'd2
) (
    input  logic              clk_i,
    input  logic              arst_ni,
    input  tlul_pkg::tl_h2d_t control_host_i,
    output tlul_pkg::tl_d2h_t control_device_o,
    output tlul_pkg::tl_h2d_t dma_host_o,
    input  tlul_pkg::tl_d2h_t dma_device_i,
    output logic              irq_o
);
    import tlul_pkg::*;

    localparam logic [7:0] ADDRSRC    = 8'h00;
    localparam logic [7:0] ADDRDST    = 8'h04;
    localparam logic [7:0] ADDRLENGTH = 8'h08;
    localparam logic [7:0] ADDRCTRL   = 8'h0c;
    localparam logic [7:0] ADDRSTATUS = 8'h10;

    typedef enum logic [2:0] {
        DMA_IDLE,
        DMA_READ_REQUEST,
        DMA_READ_RESPONSE,
        DMA_WRITE_REQUEST,
        DMA_WRITE_RESPONSE
    } dma_state_e;

    dma_state_e state_q;
    logic [31:0] src_q;
    logic [31:0] dst_q;
    logic [31:0] length_q;
    logic [31:0] src_addr_q;
    logic [31:0] dst_addr_q;
    logic [31:0] words_remaining_q;
    logic [31:0] read_data_q;
    logic irq_enable_q;
    logic busy_q;
    logic done_q;
    logic error_q;
    logic control_d_valid_q;
    tl_d_chan_t control_d_q;

    logic control_opcode_supported;
    logic control_is_write;
    logic control_address_known;
    logic control_request_aligned;
    logic control_request_denied;
    logic control_write_blocked;
    logic control_start;
    logic control_start_valid;
    logic [32:0] src_end;
    logic [32:0] dst_end;
    logic dma_response_valid;

    assign control_device_o.a_ready = !control_d_valid_q;
    assign control_device_o.d_valid = control_d_valid_q;
    assign control_device_o.d = control_d_q;
    assign control_is_write = (control_host_i.a.opcode == TL_A_PUT_FULL) ||
                              (control_host_i.a.opcode == TL_A_PUT_PARTIAL);
    assign control_opcode_supported = (control_host_i.a.opcode == TL_A_GET) ||
                                      control_is_write;
    assign control_address_known =
        (control_host_i.a.address[7:0] == ADDRSRC) ||
        (control_host_i.a.address[7:0] == ADDRDST) ||
        (control_host_i.a.address[7:0] == ADDRLENGTH) ||
        (control_host_i.a.address[7:0] == ADDRCTRL) ||
        (control_host_i.a.address[7:0] == ADDRSTATUS);
    assign control_request_aligned = (control_host_i.a.size == 2'd2) &&
                                     (control_host_i.a.address[1:0] == 2'b00);
    assign control_write_blocked = busy_q &&
        (control_host_i.a.address[7:0] != ADDRSTATUS);
    assign control_request_denied = !control_opcode_supported ||
        !control_address_known || !control_request_aligned ||
        control_host_i.a.corrupt ||
        (control_is_write && (control_host_i.a.mask == 4'b0000)) ||
        ((control_host_i.a.opcode == TL_A_PUT_FULL) &&
         (control_host_i.a.mask != 4'b1111)) ||
        ((control_host_i.a.opcode == TL_A_GET) &&
         (control_host_i.a.mask != 4'b1111)) ||
        control_write_blocked;
    assign control_start = control_host_i.a_valid &&
        control_device_o.a_ready && control_is_write &&
        (control_host_i.a.address[7:0] == ADDRCTRL) &&
        control_host_i.a.mask[0] && control_host_i.a.data[0] &&
        !control_request_denied;
    assign src_end = {1'b0, src_q} + {1'b0, length_q};
    assign dst_end = {1'b0, dst_q} + {1'b0, length_q};
    assign control_start_valid = (length_q != 0) &&
        (length_q[1:0] == 2'b00) && (src_q[1:0] == 2'b00) &&
        (dst_q[1:0] == 2'b00) &&
        (src_end <= 33'h1_0000_0000) &&
        (dst_end <= 33'h1_0000_0000);

    assign dma_host_o = '{
        a_valid: (state_q == DMA_READ_REQUEST) ||
                 (state_q == DMA_WRITE_REQUEST),
        a: '{
            opcode: (state_q == DMA_READ_REQUEST) ? TL_A_GET : TL_A_PUT_FULL,
            param: '0,
            size: 2'd2,
            source: SOURCE_ID,
            address: (state_q == DMA_READ_REQUEST) ? src_addr_q : dst_addr_q,
            mask: 4'b1111,
            data: read_data_q,
            corrupt: 1'b0
        },
        d_ready: (state_q == DMA_READ_RESPONSE) ||
                 (state_q == DMA_WRITE_RESPONSE)
    };

    assign dma_response_valid = dma_device_i.d_valid &&
                                dma_host_o.d_ready;
    assign irq_o = irq_enable_q && (done_q || error_q);

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            src_q <= '0;
            dst_q <= '0;
            length_q <= '0;
            src_addr_q <= '0;
            dst_addr_q <= '0;
            words_remaining_q <= '0;
            read_data_q <= '0;
            irq_enable_q <= 1'b0;
            busy_q <= 1'b0;
            done_q <= 1'b0;
            error_q <= 1'b0;
            state_q <= DMA_IDLE;
            control_d_valid_q <= 1'b0;
            control_d_q <= '0;
        end else begin
            if (control_d_valid_q && control_host_i.d_ready)
                control_d_valid_q <= 1'b0;

            if (control_host_i.a_valid && control_device_o.a_ready) begin
                control_d_valid_q <= 1'b1;
                control_d_q <= '0;
                control_d_q.opcode <= (control_host_i.a.opcode == TL_A_GET) ?
                                      TL_D_ACCESS_ACK_DATA : TL_D_ACCESS_ACK;
                control_d_q.size <= control_host_i.a.size;
                control_d_q.source <= control_host_i.a.source;
                control_d_q.denied <= control_request_denied;

                if (control_host_i.a.opcode == TL_A_GET) begin
                    case (control_host_i.a.address[7:0])
                        ADDRSRC: control_d_q.data <= src_q;
                        ADDRDST: control_d_q.data <= dst_q;
                        ADDRLENGTH: control_d_q.data <= length_q;
                        ADDRCTRL: control_d_q.data <= {30'b0, irq_enable_q, 1'b0};
                        ADDRSTATUS: control_d_q.data <= {29'b0, error_q, done_q, busy_q};
                        default: control_d_q.data <= '0;
                    endcase
                end

                if (control_is_write && !control_request_denied) begin
                    case (control_host_i.a.address[7:0])
                        ADDRSRC: begin
                            for (int lane = 0; lane < 4; lane++)
                                if (control_host_i.a.mask[lane])
                                    src_q[lane*8 +: 8] <=
                                        control_host_i.a.data[lane*8 +: 8];
                        end
                        ADDRDST: begin
                            for (int lane = 0; lane < 4; lane++)
                                if (control_host_i.a.mask[lane])
                                    dst_q[lane*8 +: 8] <=
                                        control_host_i.a.data[lane*8 +: 8];
                        end
                        ADDRLENGTH: begin
                            for (int lane = 0; lane < 4; lane++)
                                if (control_host_i.a.mask[lane])
                                    length_q[lane*8 +: 8] <=
                                        control_host_i.a.data[lane*8 +: 8];
                        end
                        ADDRCTRL: if (control_host_i.a.mask[0])
                            irq_enable_q <= control_host_i.a.data[1];
                        ADDRSTATUS: if (control_host_i.a.mask[0]) begin
                            if (control_host_i.a.data[1])
                                done_q <= 1'b0;
                            if (control_host_i.a.data[2])
                                error_q <= 1'b0;
                        end
                        default: ;
                    endcase
                end
            end

            if (control_start) begin
                done_q <= 1'b0;
                if (control_start_valid) begin
                    busy_q <= 1'b1;
                    error_q <= 1'b0;
                    src_addr_q <= src_q;
                    dst_addr_q <= dst_q;
                    words_remaining_q <= length_q >> 2;
                    state_q <= DMA_READ_REQUEST;
                end else begin
                    busy_q <= 1'b0;
                    error_q <= 1'b1;
                    state_q <= DMA_IDLE;
                end
            end

            case (state_q)
                DMA_READ_REQUEST: if (dma_device_i.a_ready)
                    state_q <= DMA_READ_RESPONSE;

                DMA_READ_RESPONSE: if (dma_response_valid) begin
                    if (dma_device_i.d.source != SOURCE_ID ||
                        dma_device_i.d.opcode != TL_D_ACCESS_ACK_DATA ||
                        dma_device_i.d.size != 2'd2 ||
                        dma_device_i.d.denied || dma_device_i.d.corrupt) begin
                        state_q <= DMA_IDLE;
                        busy_q <= 1'b0;
                        error_q <= 1'b1;
                    end else begin
                        read_data_q <= dma_device_i.d.data;
                        state_q <= DMA_WRITE_REQUEST;
                    end
                end

                DMA_WRITE_REQUEST: if (dma_device_i.a_ready)
                    state_q <= DMA_WRITE_RESPONSE;

                DMA_WRITE_RESPONSE: if (dma_response_valid) begin
                    if (dma_device_i.d.source != SOURCE_ID ||
                        dma_device_i.d.opcode != TL_D_ACCESS_ACK ||
                        dma_device_i.d.size != 2'd2 ||
                        dma_device_i.d.denied || dma_device_i.d.corrupt) begin
                        state_q <= DMA_IDLE;
                        busy_q <= 1'b0;
                        error_q <= 1'b1;
                    end else if (words_remaining_q == 1) begin
                        state_q <= DMA_IDLE;
                        busy_q <= 1'b0;
                        done_q <= 1'b1;
                        words_remaining_q <= '0;
                    end else begin
                        src_addr_q <= src_addr_q + 32'd4;
                        dst_addr_q <= dst_addr_q + 32'd4;
                        words_remaining_q <= words_remaining_q - 1'b1;
                        state_q <= DMA_READ_REQUEST;
                    end
                end

                default: ;
            endcase
        end
    end
endmodule : tlul_dma
