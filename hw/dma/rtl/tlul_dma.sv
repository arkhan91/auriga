// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// TileLink-UL memory-to-memory DMA with one control device port and one host
// port. See hw/dma/doc/TLUL_DMA_SPEC.md for the register map and behavior.
//
// Each 32-bit word is moved with a Get followed by a PutFullData; there is at
// most one request in flight. Either side may keep a fixed address (for example
// a peripheral data register). A transfer can be aborted; it stops after the
// word being moved.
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

    localparam logic [7:0] OFF_SRC       = 8'h00;
    localparam logic [7:0] OFF_DST       = 8'h04;
    localparam logic [7:0] OFF_LENGTH    = 8'h08;
    localparam logic [7:0] OFF_CTRL      = 8'h0C;
    localparam logic [7:0] OFF_STATUS    = 8'h10;
    localparam logic [7:0] OFF_REMAINING = 8'h14;

    typedef enum logic [2:0] {
        DMA_IDLE,
        DMA_READ_REQUEST,
        DMA_READ_RESPONSE,
        DMA_WRITE_REQUEST,
        DMA_WRITE_RESPONSE
    } dma_state_e;

    // STATUS.error_code
    typedef enum logic [3:0] {
        DMA_ERR_NONE     = 4'd0,
        DMA_ERR_CONFIG   = 4'd1,  // misaligned, empty, or out-of-range transfer
        DMA_ERR_READ     = 4'd2,  // denied or corrupt response to a Get
        DMA_ERR_WRITE    = 4'd3,  // denied or corrupt response to a Put
        DMA_ERR_PROTOCOL = 4'd4   // response with the wrong opcode, size or source
    } dma_error_e;

    dma_state_e  state_q;
    dma_error_e  error_code_q;
    logic [31:0] src_q;
    logic [31:0] dst_q;
    logic [31:0] length_q;
    logic [31:0] src_addr_q;
    logic [31:0] dst_addr_q;
    logic [31:0] words_remaining_q;
    logic [31:0] read_data_q;
    logic        irq_enable_q;
    logic        src_fixed_q;
    logic        dst_fixed_q;
    logic        busy_q;
    logic        done_q;
    logic        error_q;
    logic        aborted_q;
    logic        abort_pending_q;

    logic        reg_we;
    logic        reg_re;
    logic [7:0]  reg_addr;
    logic [31:0] reg_wdata;
    logic [3:0]  reg_be;
    logic [31:0] reg_rdata;
    logic        reg_error;
    logic        write_ok;

    logic        start;
    logic        start_valid;
    logic        start_src_fixed;
    logic        start_dst_fixed;
    logic [32:0] src_end;
    logic [32:0] dst_end;
    logic        dma_response_valid;
    logic        response_error;
    logic        response_protocol_error;

    tlul_reg_adapter #(
        .ADDR_WIDTH(8)
    ) u_control (
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .host_i(control_host_i),
        .device_o(control_device_o),
        .reg_we_o(reg_we),
        .reg_re_o(reg_re),
        .reg_addr_o(reg_addr),
        .reg_wdata_o(reg_wdata),
        .reg_be_o(reg_be),
        .reg_rdata_i(reg_rdata),
        .reg_error_i(reg_error)
    );

    // While a transfer runs only STATUS (write-1-to-clear) and the abort bit of
    // CTRL may be written; everything else is read-only.
    always_comb begin
        reg_rdata = 32'b0;
        reg_error = 1'b0;
        case (reg_addr)
            OFF_SRC: begin
                reg_rdata = src_q;
                reg_error = reg_we && busy_q;
            end
            OFF_DST: begin
                reg_rdata = dst_q;
                reg_error = reg_we && busy_q;
            end
            OFF_LENGTH: begin
                reg_rdata = length_q;
                reg_error = reg_we && busy_q;
            end
            OFF_CTRL: begin
                reg_rdata[1] = irq_enable_q;
                reg_rdata[2] = src_fixed_q;
                reg_rdata[3] = dst_fixed_q;
                reg_error = reg_we && busy_q && !(reg_be[0] && reg_wdata[4]);
            end
            OFF_STATUS: begin
                reg_rdata[0] = busy_q;
                reg_rdata[1] = done_q;
                reg_rdata[2] = error_q;
                reg_rdata[3] = aborted_q;
                reg_rdata[11:8] = error_code_q;
            end
            OFF_REMAINING: begin
                reg_rdata = words_remaining_q;
                reg_error = reg_we;
            end
            default: reg_error = 1'b1;
        endcase
    end

    assign write_ok = reg_we && !reg_error;
    assign start = write_ok && (reg_addr == OFF_CTRL) && !busy_q &&
                   reg_be[0] && reg_wdata[0];
    assign start_src_fixed = reg_wdata[2];
    assign start_dst_fixed = reg_wdata[3];

    assign src_end = {1'b0, src_q} + {1'b0, length_q};
    assign dst_end = {1'b0, dst_q} + {1'b0, length_q};
    assign start_valid = (length_q != 0) && (length_q[1:0] == 2'b00) &&
        (src_q[1:0] == 2'b00) && (dst_q[1:0] == 2'b00) &&
        (start_src_fixed || src_end <= 33'h1_0000_0000) &&
        (start_dst_fixed || dst_end <= 33'h1_0000_0000);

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

    assign dma_response_valid = dma_device_i.d_valid && dma_host_o.d_ready;
    assign response_error = dma_device_i.d.denied || dma_device_i.d.corrupt;
    assign response_protocol_error =
        dma_device_i.d.source != SOURCE_ID ||
        dma_device_i.d.size != 2'd2 ||
        dma_device_i.d.opcode != ((state_q == DMA_READ_RESPONSE) ?
                                  TL_D_ACCESS_ACK_DATA : TL_D_ACCESS_ACK);

    assign irq_o = irq_enable_q && (done_q || error_q || aborted_q);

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
            src_fixed_q <= 1'b0;
            dst_fixed_q <= 1'b0;
            busy_q <= 1'b0;
            done_q <= 1'b0;
            error_q <= 1'b0;
            aborted_q <= 1'b0;
            abort_pending_q <= 1'b0;
            error_code_q <= DMA_ERR_NONE;
            state_q <= DMA_IDLE;
        end else begin
            if (write_ok) begin
                case (reg_addr)
                    OFF_SRC: begin
                        for (int lane = 0; lane < 4; lane++)
                            if (reg_be[lane])
                                src_q[lane*8 +: 8] <= reg_wdata[lane*8 +: 8];
                    end
                    OFF_DST: begin
                        for (int lane = 0; lane < 4; lane++)
                            if (reg_be[lane])
                                dst_q[lane*8 +: 8] <= reg_wdata[lane*8 +: 8];
                    end
                    OFF_LENGTH: begin
                        for (int lane = 0; lane < 4; lane++)
                            if (reg_be[lane])
                                length_q[lane*8 +: 8] <= reg_wdata[lane*8 +: 8];
                    end
                    OFF_CTRL: if (reg_be[0]) begin
                        if (busy_q) begin
                            abort_pending_q <= 1'b1;
                        end else begin
                            irq_enable_q <= reg_wdata[1];
                            src_fixed_q <= reg_wdata[2];
                            dst_fixed_q <= reg_wdata[3];
                        end
                    end
                    OFF_STATUS: if (reg_be[0]) begin
                        if (reg_wdata[1])
                            done_q <= 1'b0;
                        if (reg_wdata[2]) begin
                            error_q <= 1'b0;
                            error_code_q <= DMA_ERR_NONE;
                        end
                        if (reg_wdata[3])
                            aborted_q <= 1'b0;
                    end
                    default: ;
                endcase
            end

            if (start) begin
                done_q <= 1'b0;
                aborted_q <= 1'b0;
                abort_pending_q <= 1'b0;
                if (start_valid) begin
                    busy_q <= 1'b1;
                    error_q <= 1'b0;
                    error_code_q <= DMA_ERR_NONE;
                    src_addr_q <= src_q;
                    dst_addr_q <= dst_q;
                    words_remaining_q <= length_q >> 2;
                    state_q <= DMA_READ_REQUEST;
                end else begin
                    busy_q <= 1'b0;
                    error_q <= 1'b1;
                    error_code_q <= DMA_ERR_CONFIG;
                    words_remaining_q <= '0;
                    state_q <= DMA_IDLE;
                end
            end

            case (state_q)
                DMA_READ_REQUEST: if (dma_device_i.a_ready)
                    state_q <= DMA_READ_RESPONSE;

                DMA_READ_RESPONSE: if (dma_response_valid) begin
                    if (response_protocol_error || response_error) begin
                        state_q <= DMA_IDLE;
                        busy_q <= 1'b0;
                        error_q <= 1'b1;
                        abort_pending_q <= 1'b0;
                        error_code_q <= response_protocol_error ? DMA_ERR_PROTOCOL
                                                                : DMA_ERR_READ;
                    end else begin
                        read_data_q <= dma_device_i.d.data;
                        state_q <= DMA_WRITE_REQUEST;
                    end
                end

                DMA_WRITE_REQUEST: if (dma_device_i.a_ready)
                    state_q <= DMA_WRITE_RESPONSE;

                DMA_WRITE_RESPONSE: if (dma_response_valid) begin
                    if (response_protocol_error || response_error) begin
                        state_q <= DMA_IDLE;
                        busy_q <= 1'b0;
                        error_q <= 1'b1;
                        abort_pending_q <= 1'b0;
                        error_code_q <= response_protocol_error ? DMA_ERR_PROTOCOL
                                                                : DMA_ERR_WRITE;
                    end else if (words_remaining_q == 1) begin
                        state_q <= DMA_IDLE;
                        busy_q <= 1'b0;
                        done_q <= 1'b1;
                        abort_pending_q <= 1'b0;
                        words_remaining_q <= '0;
                    end else begin
                        if (!src_fixed_q)
                            src_addr_q <= src_addr_q + 32'd4;
                        if (!dst_fixed_q)
                            dst_addr_q <= dst_addr_q + 32'd4;
                        words_remaining_q <= words_remaining_q - 1'b1;
                        if (abort_pending_q) begin
                            state_q <= DMA_IDLE;
                            busy_q <= 1'b0;
                            aborted_q <= 1'b1;
                            abort_pending_q <= 1'b0;
                        end else begin
                            state_q <= DMA_READ_REQUEST;
                        end
                    end
                end

                default: ;
            endcase
        end
    end

    // Invariants of the control state, checked in simulation.
    property p_a_stable_until_accepted;
        @(posedge clk_i) disable iff (!arst_ni)
        (dma_host_o.a_valid && !dma_device_i.a_ready) |=>
            (dma_host_o.a_valid && $stable(dma_host_o.a));
    endproperty
    assert property (p_a_stable_until_accepted)
        else $error("DMA changed a pending request before it was accepted.");

    property p_busy_matches_state;
        @(posedge clk_i) disable iff (!arst_ni)
        busy_q == (state_q != DMA_IDLE);
    endproperty
    assert property (p_busy_matches_state)
        else $error("DMA busy flag disagrees with the engine state.");

    property p_remaining_bounded;
        @(posedge clk_i) disable iff (!arst_ni)
        busy_q |-> (words_remaining_q != 0) && (words_remaining_q <= (length_q >> 2));
    endproperty
    assert property (p_remaining_bounded)
        else $error("DMA remaining word count is out of range while busy.");

    property p_idle_has_no_abort_pending;
        @(posedge clk_i) disable iff (!arst_ni)
        !busy_q |-> !abort_pending_q;
    endproperty
    assert property (p_idle_has_no_abort_pending)
        else $error("DMA kept an abort request after the transfer ended.");

    property p_error_code_matches_flag;
        @(posedge clk_i) disable iff (!arst_ni)
        error_q == (error_code_q != DMA_ERR_NONE);
    endproperty
    assert property (p_error_code_matches_flag)
        else $error("DMA error flag disagrees with the error code.");
endmodule : tlul_dma
