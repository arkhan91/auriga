// SPDX-License-Identifier: MIT
// Copyright (c) 2026 arkhan91
module auriga_cru #(
    parameter logic [31:0] BASE_ADDR = 32'hF000_0000
) (
    input  logic              clk_i,
    input  logic              arst_ni,
    input  tlul_pkg::tl_h2d_t host_i,
    output tlul_pkg::tl_d2h_t device_o,
    output logic              system_reset_ni_o,
    output logic              core_reset_ni_o,
    output logic              peripheral_reset_ni_o,
    output logic              peripheral_clock_enable_o
);
    import tlul_pkg::*;

    localparam logic [31:0] REG_STATUS      = 32'h0000_0000;
    localparam logic [31:0] REG_RESET_CTRL  = 32'h0000_0004;
    localparam logic [31:0] REG_CLOCK_CTRL  = 32'h0000_0008;

    logic [1:0] reset_sync_q;
    logic       peripheral_reset_hold_q;
    logic       peripheral_clock_enable_q;
    logic       core_reset_pending_q;
    logic       core_reset_pulse_q;
    logic       d_valid_q;
    logic       request_bad;
    logic       request_read;
    logic       request_write;
    logic [31:0] register_offset;
    logic [31:0]read_data;
    tl_d_chan_t d_q;

    assign device_o.a_ready = !d_valid_q;
    assign device_o.d_valid = d_valid_q;
    assign device_o.d = d_q;

    assign system_reset_ni_o = reset_sync_q[1];
    assign core_reset_ni_o = reset_sync_q[1] && !core_reset_pulse_q;
    assign peripheral_reset_ni_o =
        reset_sync_q[1] && !peripheral_reset_hold_q;
    assign peripheral_clock_enable_o =
        reset_sync_q[1] && peripheral_clock_enable_q &&
        !peripheral_reset_hold_q;

    always_comb begin
        register_offset = host_i.a.address - BASE_ADDR;
        request_read = host_i.a.opcode == TL_A_GET;
        request_write = host_i.a.opcode == TL_A_PUT_FULL;
        request_bad = host_i.a.corrupt || host_i.a.size != 2'd2 ||
                      host_i.a.address[1:0] != 2'b00 ||
                      host_i.a.mask != 4'b1111 ||
                      !(request_read || request_write);

        read_data = 32'b0;
        case (register_offset)
            REG_STATUS: begin
                read_data[0] = reset_sync_q[1];
                read_data[1] = core_reset_pending_q || core_reset_pulse_q;
                read_data[2] = !peripheral_reset_ni_o;
                read_data[3] = peripheral_clock_enable_q;
            end
            REG_RESET_CTRL: begin
                read_data[1] = peripheral_reset_hold_q;
            end
            REG_CLOCK_CTRL: begin
                read_data[0] = peripheral_clock_enable_q;
            end
            default: request_bad = 1'b1;
        endcase

        if (request_write &&
            register_offset != REG_RESET_CTRL &&
            register_offset != REG_CLOCK_CTRL)
            request_bad = 1'b1;
    end

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni)
            reset_sync_q <= 2'b00;
        else
            reset_sync_q <= {reset_sync_q[0], 1'b1};
    end

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            peripheral_reset_hold_q <= 1'b0;
            peripheral_clock_enable_q <= 1'b1;
            core_reset_pending_q <= 1'b0;
            core_reset_pulse_q <= 1'b0;
            d_valid_q <= 1'b0;
            d_q <= '0;
        end else begin
            core_reset_pulse_q <= 1'b0;

            if (d_valid_q && host_i.d_ready) begin
                d_valid_q <= 1'b0;
                core_reset_pulse_q <= core_reset_pending_q;
                core_reset_pending_q <= 1'b0;
            end

            if (host_i.a_valid && device_o.a_ready) begin
                d_valid_q <= 1'b1;
                d_q <= '0;
                d_q.opcode <= request_read ?
                              TL_D_ACCESS_ACK_DATA : TL_D_ACCESS_ACK;
                d_q.size <= host_i.a.size;
                d_q.source <= host_i.a.source;
                d_q.denied <= request_bad;

                if (!request_bad && request_read)
                    d_q.data <= read_data;

                if (!request_bad && request_write) begin
                    if (register_offset == REG_RESET_CTRL) begin
                        core_reset_pending_q <= host_i.a.data[0];
                        peripheral_reset_hold_q <= host_i.a.data[1];
                    end else if (register_offset == REG_CLOCK_CTRL) begin
                        peripheral_clock_enable_q <= host_i.a.data[0];
                    end
                end
            end
        end
    end
endmodule
