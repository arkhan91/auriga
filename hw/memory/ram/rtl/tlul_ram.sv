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
    logic [IndexWidth-1:0] request_index;
    logic request_fire;
    logic [3:0] expected_mask;
    logic request_in_range;
    logic request_aligned;
    logic request_supported;
    logic request_bad;

`ifdef ASIC_SKY130_SRAM
    localparam bit UseSky130Sram = (DEPTH == 1024) && !READ_ONLY;
`else
    localparam bit UseSky130Sram = 1'b0;
`endif

    assign device_o.a_ready = !d_valid_q;
    assign device_o.d_valid = d_valid_q;
    assign request_fire = host_i.a_valid && device_o.a_ready;

    always_comb begin
        request_word = 32'b0;
        request_index = IndexWidth'((host_i.a.address - BASE_ADDR) >> 2);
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

        // The behavioral array is intentionally absent from the ASIC SRAM
        // implementation. Avoid reading its undriven placeholder in that
        // configuration; requests are served by the selected SRAM macro.
        if (request_in_range && !UseSky130Sram)
            request_word = mem[request_index];
    end

    generate
        if (UseSky130Sram) begin : gen_asic_sram
            localparam int unsigned MacroBanks = 4;
            logic [31:0] macro_data [MacroBanks];
            logic [1:0] response_bank_q;
            logic [31:0] response_data;

            always_comb begin
                response_data = 32'b0;
                for (int bank = 0; bank < MacroBanks; bank++) begin
                    if (response_bank_q == bank[1:0])
                        response_data = macro_data[bank];
                end

                device_o.d = d_q;
                if (d_q.opcode == TL_D_ACCESS_ACK_DATA && !d_q.denied)
                    device_o.d.data = response_data;
            end

            for (genvar bank = 0; bank < MacroBanks; bank++) begin : gen_bank
                logic bank_selected;

                assign bank_selected = request_index[9:8] == bank;

                sram_1rw1r_32_256_8_sky130 u_macro (
                    .clk0(clk_i),
                    .csb0(!(request_fire && !request_bad && bank_selected)),
                    .web0(host_i.a.opcode == TL_A_GET),
                    .wmask0(host_i.a.mask),
                    .addr0(request_index[7:0]),
                    .din0(host_i.a.data),
                    .dout0(macro_data[bank]),
                    .clk1(1'b0),
                    .csb1(1'b1),
                    .addr1(8'b0),
                    .dout1()
                );
            end

            always_ff @(posedge clk_i or negedge arst_ni) begin
                if (!arst_ni) begin
                    d_valid_q <= 1'b0;
                    d_q <= '0;
                    response_bank_q <= 2'b0;
                end else begin
                    if (d_valid_q && host_i.d_ready)
                        d_valid_q <= 1'b0;

                    if (request_fire) begin
                        d_valid_q <= 1'b1;
                        d_q <= '0;
                        d_q.opcode <= (host_i.a.opcode == TL_A_GET) ?
                                      TL_D_ACCESS_ACK_DATA : TL_D_ACCESS_ACK;
                        d_q.size <= host_i.a.size;
                        d_q.source <= host_i.a.source;
                        d_q.denied <= request_bad;
                        response_bank_q <= request_index[9:8];
                    end
                end
            end

            initial begin
                if (INIT_FILE != "")
                    $fatal(1, "ASIC SKY130 SRAM does not support initialized contents");
            end
        end else begin : gen_behavioral
            assign device_o.d = d_q;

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

                    if (request_fire) begin
                        d_valid_q <= 1'b1;
                        d_q <= '0;
                        d_q.opcode <= (host_i.a.opcode == TL_A_GET) ?
                                      TL_D_ACCESS_ACK_DATA : TL_D_ACCESS_ACK;
                        d_q.size <= host_i.a.size;
                        d_q.source <= host_i.a.source;
                        d_q.denied <= request_bad;
                        if (!request_bad && host_i.a.opcode == TL_A_GET)
                            d_q.data <= request_word;
                    end
                end
            end

            if (!READ_ONLY) begin : gen_memory_write
                always_ff @(posedge clk_i) begin
                    if (arst_ni && request_fire && !request_bad &&
                        host_i.a.opcode != TL_A_GET) begin
                        for (int lane = 0; lane < 4; lane++) begin
                            if (host_i.a.mask[lane])
                                mem[request_index][lane*8 +: 8] <=
                                    host_i.a.data[lane*8 +: 8];
                        end
                    end
                end
            end
        end
    endgenerate
endmodule
