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
module tlul_ram #(
    parameter int unsigned DEPTH = 1024,
    parameter logic [31:0] BASE_ADDR = 32'h0000_0000,
    parameter bit READ_ONLY = 1'b0,
    parameter string INIT_FILE = ""
) (
    input  logic              clk_i,
    input  logic              arst_ni,
    input  tlul_pkg::tl_h2d_t host_i,
    output tlul_pkg::tl_d2h_t device_o
);
    import tlul_pkg::*;

    localparam int unsigned IndexWidth = $clog2(DEPTH);
    localparam logic [31:0] EndAddr = BASE_ADDR + DEPTH * 4;

    logic [31:0] mem [DEPTH];
    logic d_valid_q;
    tl_d_chan_t d_q;
    logic [31:0] request_word;
    logic [3:0] expected_mask;
    logic request_in_range;
    logic request_aligned;
    logic request_supported;
    logic request_bad;

    assign device_o.a_ready = !d_valid_q;
    assign device_o.d_valid = d_valid_q;
    assign device_o.d = d_q;

    always_comb begin
        request_word = 32'b0;
        expected_mask = 4'b0000;
        request_in_range = (host_i.a.address - BASE_ADDR) < DEPTH * 4;
        request_aligned = 1'b1;
        request_supported = 1'b1;

        case (host_i.a.size)
            2'd0: begin
                expected_mask = 4'b0001 << host_i.a.address[1:0];
            end
            2'd1: begin
                expected_mask = 4'b0011 << {host_i.a.address[1], 1'b0};
                request_aligned = !host_i.a.address[0];
            end
            2'd2: begin
                expected_mask = 4'b1111;
                request_aligned = (host_i.a.address[1:0] == 2'b00);
            end
            default: request_supported = 1'b0;
        endcase

        request_bad = host_i.a.corrupt || !request_in_range ||
                      !request_aligned || !request_supported;
        if (host_i.a.opcode == TL_A_GET) begin
            request_bad = request_bad || (host_i.a.mask != expected_mask);
        end else if (host_i.a.opcode == TL_A_PUT_FULL) begin
            request_bad = request_bad || (host_i.a.mask != expected_mask);
        end else if (host_i.a.opcode == TL_A_PUT_PARTIAL) begin
            request_bad = request_bad || (host_i.a.mask == 4'b0000) ||
                          ((host_i.a.mask & ~expected_mask) != 4'b0000);
        end else begin
            request_bad = 1'b1;
        end
        if (READ_ONLY && host_i.a.opcode != TL_A_GET)
            request_bad = 1'b1;

        if (request_in_range)
            request_word = mem[(host_i.a.address - BASE_ADDR) >> 2];
    end

    initial begin
        if (DEPTH < 2)
            $fatal(1, "tlul_ram DEPTH must be at least 2");
        if (INIT_FILE != "")
            $readmemh(INIT_FILE, mem);
    end

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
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
                d_q.denied <= request_bad;
                if (!request_bad && host_i.a.opcode == TL_A_GET)
                    d_q.data <= request_word;

                if (!request_bad && host_i.a.opcode != TL_A_GET) begin
                    for (int lane = 0; lane < 4; lane++) begin
                        if (host_i.a.mask[lane])
                            mem[(host_i.a.address - BASE_ADDR) >> 2][lane*8 +: 8] <=
                                host_i.a.data[lane*8 +: 8];
                    end
                end
            end
        end
    end
endmodule
