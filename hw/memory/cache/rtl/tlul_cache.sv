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
module tlul_cache #(
    parameter int unsigned CACHE_SIZE_BYTES = 256,
    parameter int unsigned LINE_WORDS = 4
) (
    input  logic              clk_i,
    input  logic              arst_ni,
    input  logic              core_req_i,
    input  logic              core_we_i,
    input  logic [31:0]       core_addr_i,
    input  logic [31:0]       core_wdata_i,
    input  logic [3:0]        core_byte_en_i,
    output logic              core_ready_o,
    output logic              core_error_o,
    output logic [31:0]       core_rdata_o,
    output tlul_pkg::tl_h2d_t tl_o,
    input  tlul_pkg::tl_d2h_t tl_i
);
    import tlul_pkg::*;

    localparam int unsigned NumLines =
        CACHE_SIZE_BYTES / (4 * LINE_WORDS);
    localparam int unsigned IndexWidth = $clog2(NumLines);
    localparam int unsigned OffsetWidth = $clog2(LINE_WORDS);
    localparam int unsigned TagWidth = 32 - 2 - IndexWidth - OffsetWidth;
    localparam logic [OffsetWidth-1:0] LastWord =
        OffsetWidth'(LINE_WORDS - 1);

    typedef enum logic [2:0] {
        IDLE,
        ISSUE_FILL,
        WAIT_FILL,
        ISSUE_STORE,
        WAIT_STORE,
        RESPOND
    } state_t;

    state_t state_q;
    logic [31:0] data_q [NumLines][LINE_WORDS];
    logic [TagWidth-1:0] tag_q [NumLines];
    logic valid_q [NumLines];
    logic [31:0] address_q;
    logic [31:0] write_data_q;
    logic [3:0] byte_en_q;
    logic [IndexWidth-1:0] index_q;
    logic [OffsetWidth-1:0] word_q;
    logic [TagWidth-1:0] tag_saved_q;
    logic [OffsetWidth-1:0] fill_word_q;
    logic error_q;
    logic hit;

    initial begin
        if (NumLines < 2 || (NumLines & (NumLines - 1)) != 0)
            $fatal(1, "CACHE_SIZE_BYTES must produce a power-of-two line count >= 2");
        if (LINE_WORDS < 2 || (LINE_WORDS & (LINE_WORDS - 1)) != 0)
            $fatal(1, "LINE_WORDS must be a power of two >= 2");
    end

    always_comb begin
          hit = valid_q[core_addr_i[2 + OffsetWidth + IndexWidth - 1 : 2 + OffsetWidth]] &&
              tag_q[core_addr_i[2 + OffsetWidth + IndexWidth - 1 : 2 + OffsetWidth]] ==
              core_addr_i[31 : 2 + OffsetWidth + IndexWidth];
    end

    always_comb begin
        tl_o = '0;
        tl_o.d_ready = (state_q == WAIT_FILL) || (state_q == WAIT_STORE);
        if (state_q == ISSUE_FILL) begin
            tl_o.a_valid = 1'b1;
            tl_o.a.opcode = TL_A_GET;
            tl_o.a.size = 2'd2;
            tl_o.a.source = 4'd0;
            tl_o.a.address = (address_q & ~(32'hffff_ffff >> (32 - (OffsetWidth + 2)))) +
                             ({{(32-OffsetWidth-2){1'b0}}, fill_word_q, 2'b00});
            tl_o.a.mask = 4'b1111;
        end else if (state_q == ISSUE_STORE) begin
            tl_o.a_valid = 1'b1;
            tl_o.a.opcode = (byte_en_q == 4'b1111) ?
                            TL_A_PUT_FULL : TL_A_PUT_PARTIAL;
            tl_o.a.size = 2'd2;
            tl_o.a.source = 4'd0;
            tl_o.a.address = {address_q[31:2], 2'b00};
            tl_o.a.mask = byte_en_q;
            tl_o.a.data = write_data_q;
        end
    end

    always_comb begin
        core_ready_o = (state_q == RESPOND);
        core_error_o = (state_q == RESPOND) && error_q;
        core_rdata_o = 32'b0;
        if (state_q == RESPOND && !error_q && !core_we_i)
            core_rdata_o = data_q[index_q][word_q];
        else if (state_q == IDLE && core_req_i && !core_we_i && hit)
            core_rdata_o = data_q[
                core_addr_i[2 + OffsetWidth + INDEX_WIDTH - 1 : 2 + OffsetWidth]
            ][core_addr_i[2 + OffsetWidth - 1 : 2]];
        if (state_q == IDLE && core_req_i && !core_we_i && hit)
            core_ready_o = 1'b1;
    end

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            state_q <= IDLE;
            address_q <= '0;
            write_data_q <= '0;
            byte_en_q <= '0;
            index_q <= '0;
            word_q <= '0;
            tag_saved_q <= '0;
            fill_word_q <= '0;
            error_q <= 1'b0;
            for (int line = 0; line < NumLines; line++) begin
                valid_q[line] <= 1'b0;
                tag_q[line] <= '0;
            end
        end else begin
            case (state_q)
                IDLE: begin
                    if (core_req_i && core_we_i) begin
                        address_q <= core_addr_i;
                        write_data_q <= core_wdata_i;
                        byte_en_q <= core_byte_en_i;
                        index_q <= core_addr_i[2 + OffsetWidth + IndexWidth - 1 :
                                               2 + OffsetWidth];
                        word_q <= core_addr_i[2 + OffsetWidth - 1 : 2];
                        state_q <= ISSUE_STORE;
                        error_q <= 1'b0;
                    end else if (core_req_i && !hit) begin
                        address_q <= core_addr_i;
                        index_q <= core_addr_i[2 + OffsetWidth + IndexWidth - 1 :
                                               2 + OffsetWidth];
                        valid_q[core_addr_i[
                            2 + OffsetWidth + IndexWidth - 1 : 2 + OffsetWidth
                        ]] <= 1'b0;
                        word_q <= core_addr_i[2 + OffsetWidth - 1 : 2];
                        tag_saved_q <= core_addr_i[31 :
                                                   2 + OffsetWidth + IndexWidth];
                        fill_word_q <= '0;
                        state_q <= ISSUE_FILL;
                        error_q <= 1'b0;
                    end
                end
                ISSUE_FILL: begin
                    if (tl_i.a_ready)
                        state_q <= WAIT_FILL;
                end
                WAIT_FILL: begin
                    if (tl_i.d_valid) begin
                        if (tl_i.d.denied || tl_i.d.source != 4'd0 ||
                            tl_i.d.opcode != TL_D_ACCESS_ACK_DATA) begin
                            error_q <= 1'b1;
                            valid_q[index_q] <= 1'b0;
                            state_q <= RESPOND;
                        end else begin
                            data_q[index_q][fill_word_q] <= tl_i.d.data;
                            if (fill_word_q == LastWord) begin
                                tag_q[index_q] <= tag_saved_q;
                                valid_q[index_q] <= 1'b1;
                                state_q <= RESPOND;
                            end else begin
                                fill_word_q <= fill_word_q + 1'b1;
                                state_q <= ISSUE_FILL;
                            end
                        end
                    end
                end
                ISSUE_STORE: begin
                    if (tl_i.a_ready)
                        state_q <= WAIT_STORE;
                end
                WAIT_STORE: begin
                    if (tl_i.d_valid) begin
                        error_q <= tl_i.d.denied || tl_i.d.source != 4'd0 ||
                                   tl_i.d.opcode != TL_D_ACCESS_ACK;
                        if (!tl_i.d.denied && tl_i.d.source == 4'd0 &&
                            tl_i.d.opcode == TL_D_ACCESS_ACK &&
                            valid_q[index_q] && tag_q[index_q] == address_q[
                                31 : 2 + OffsetWidth + IndexWidth]) begin
                            for (int lane = 0; lane < 4; lane++) begin
                                if (byte_en_q[lane])
                                    data_q[index_q][word_q][lane*8 +: 8] <=
                                        write_data_q[lane*8 +: 8];
                            end
                        end
                        state_q <= RESPOND;
                    end
                end
                RESPOND: state_q <= IDLE;
                default: state_q <= IDLE;
            endcase
        end
    end
endmodule
