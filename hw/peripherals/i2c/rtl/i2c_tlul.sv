// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91

module i2c_tlul (
    input  logic              clk_i,
    input  logic              arst_ni,
    input  tlul_pkg::tl_h2d_t host_i,
    output tlul_pkg::tl_d2h_t device_o,
    output logic              IRQ,
    input  logic              scl_i,
    output logic              scl_o,
    output logic              scl_oe,
    input  logic              sda_i,
    output logic              sda_o,
    output logic              sda_oe
);
    import tlul_pkg::*;

    localparam logic [7:0] ADDR_CMD     = 8'h00;
    localparam logic [7:0] ADDR_TX      = 8'h04;
    localparam logic [7:0] ADDR_RX      = 8'h08;
    localparam logic [7:0] ADDR_STATUS  = 8'h0c;
    localparam logic [7:0] ADDR_CONTROL = 8'h10;
    localparam logic [7:0] ADDR_BAUD    = 8'h14;

    localparam logic [2:0] OP_START = 3'd1;
    localparam logic [2:0] OP_WRITE = 3'd2;
    localparam logic [2:0] OP_READ  = 3'd3;
    localparam logic [2:0] OP_STOP  = 3'd4;
    localparam logic [2:0] OP_REP_START = 3'd5;

    typedef enum logic [2:0] {
        ST_IDLE,
        ST_START,
        ST_DATA,
        ST_ACK,
        ST_STOP
    } i2c_state_t;

    logic [7:0]  tx_q;
    logic [7:0]  rx_q;
    logic [7:0]  control_q;
    logic [15:0] baud_q;
    logic [15:0] baud_count_q;
    logic [2:0]  bit_index_q;
    logic [1:0]  phase_q;
    logic [7:0]  shift_q;
    logic [2:0]  active_op_q;
    logic        rx_nack_q;
    logic        busy_q;
    logic        done_q;
    logic        nack_q;
    logic        bus_active_q;
    logic        scl_drive_low_q;
    logic        sda_drive_low_q;
    i2c_state_t  state_q;

    logic [1:0] scl_sync_q;
    logic [1:0] sda_sync_q;
    logic d_valid_q;
    tl_d_chan_t d_q;
    logic a_is_write;
    logic a_is_read;
    logic a_aligned;
    logic a_known;
    logic request_bad;
    logic start_command;

    assign device_o.a_ready = !d_valid_q;
    assign device_o.d_valid = d_valid_q;
    assign device_o.d = d_q;

    assign scl_o = 1'b0;
    assign sda_o = 1'b0;
    assign scl_oe = control_q[1] && scl_drive_low_q;
    assign sda_oe = control_q[1] && sda_drive_low_q;
    assign IRQ = control_q[0] && done_q;

    assign a_is_read = host_i.a.opcode == TL_A_GET;
    assign a_is_write = host_i.a.opcode == TL_A_PUT_FULL ||
                        host_i.a.opcode == TL_A_PUT_PARTIAL;
    assign a_aligned = host_i.a.size == 2'd2 &&
                       host_i.a.address[1:0] == 2'b00;
    assign a_known = host_i.a.address[7:0] == ADDR_CMD ||
                     host_i.a.address[7:0] == ADDR_TX ||
                     host_i.a.address[7:0] == ADDR_RX ||
                     host_i.a.address[7:0] == ADDR_STATUS ||
                     host_i.a.address[7:0] == ADDR_CONTROL ||
                     host_i.a.address[7:0] == ADDR_BAUD;

    always_comb begin
        request_bad = host_i.a.corrupt ||
                      !a_aligned ||
                      !a_known ||
                      (!a_is_read && !a_is_write);
        if (a_is_write &&
            (host_i.a.address[7:0] == ADDR_RX ||
             host_i.a.address[7:0] == ADDR_STATUS))
            request_bad = 1'b1;
    end

    assign start_command =
        host_i.a_valid &&
        device_o.a_ready &&
        a_is_write &&
        !host_i.a.corrupt &&
        a_aligned &&
        host_i.a.address[7:0] == ADDR_CMD &&
        host_i.a.mask[0] &&
        host_i.a.data[0] &&
        control_q[1] &&
        !busy_q &&
        ((host_i.a.data[3:1] >= 3'd1) &&
         (host_i.a.data[3:1] <= 3'd5));

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            scl_sync_q <= 2'b11;
            sda_sync_q <= 2'b11;
        end else begin
            scl_sync_q <= {scl_sync_q[0], scl_i};
            sda_sync_q <= {sda_sync_q[0], sda_i};
        end
    end

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            tx_q <= '0;
            control_q <= '0;
            baud_q <= 16'h00f9;
            d_valid_q <= 1'b0;
            d_q <= '0;
        end else begin
            if (d_valid_q && host_i.d_ready)
                d_valid_q <= 1'b0;

            if (host_i.a_valid && device_o.a_ready) begin
                d_valid_q <= 1'b1;
                d_q <= '0;
                d_q.opcode <= a_is_read ?
                              TL_D_ACCESS_ACK_DATA : TL_D_ACCESS_ACK;
                d_q.size <= host_i.a.size;
                d_q.source <= host_i.a.source;
                d_q.denied <= request_bad ||
                              (host_i.a.address[7:0] == ADDR_CMD &&
                               a_is_write && busy_q);

                if (a_is_read && !request_bad) begin
                    case (host_i.a.address[7:0])
                        ADDR_CMD:
                            d_q.data <= '0;
                        ADDR_TX:
                            d_q.data <= {24'b0, tx_q};
                        ADDR_RX:
                            d_q.data <= {24'b0, rx_q};
                        ADDR_STATUS:
                            d_q.data <= {28'b0, bus_active_q, nack_q,
                                         busy_q, done_q};
                        ADDR_CONTROL:
                            d_q.data <= {24'b0, control_q};
                        ADDR_BAUD:
                            d_q.data <= {16'b0, baud_q};
                        default:
                            d_q.data <= '0;
                    endcase
                end

                if (a_is_write && !request_bad &&
                    !(host_i.a.address[7:0] == ADDR_CMD && busy_q)) begin
                    case (host_i.a.address[7:0])
                        ADDR_TX:
                            if (host_i.a.mask[0])
                                tx_q <= host_i.a.data[7:0];
                        ADDR_CONTROL:
                            if (host_i.a.mask[0])
                                control_q <= host_i.a.data[7:0];
                        ADDR_BAUD: begin
                            if (host_i.a.mask[0])
                                baud_q[7:0] <= host_i.a.data[7:0];
                            if (host_i.a.mask[1])
                                baud_q[15:8] <= host_i.a.data[15:8];
                        end
                        default: ;
                    endcase
                end
            end
        end
    end

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            state_q <= ST_IDLE;
            active_op_q <= '0;
            rx_nack_q <= 1'b0;
            busy_q <= 1'b0;
            nack_q <= 1'b0;
            bus_active_q <= 1'b0;
            scl_drive_low_q <= 1'b0;
            sda_drive_low_q <= 1'b0;
            phase_q <= '0;
            bit_index_q <= '0;
            baud_count_q <= '0;
            shift_q <= '0;
            rx_q <= '0;
            done_q <= 1'b0;
        end else if (!control_q[1]) begin
            state_q <= ST_IDLE;
            active_op_q <= '0;
            busy_q <= 1'b0;
            scl_drive_low_q <= 1'b0;
            sda_drive_low_q <= 1'b0;
            bus_active_q <= 1'b0;
            phase_q <= '0;
            baud_count_q <= '0;
            done_q <= 1'b0;
        end else if (start_command) begin
            done_q <= 1'b0;
            active_op_q <= host_i.a.data[3:1];
            rx_nack_q <= host_i.a.data[4];
            busy_q <= 1'b1;
            phase_q <= '0;
            baud_count_q <= '0;
            bit_index_q <= '0;
            nack_q <= 1'b0;
            case (host_i.a.data[3:1])
                OP_START, OP_REP_START: begin
                    state_q <= ST_START;
                    scl_drive_low_q <= 1'b0;
                    sda_drive_low_q <= 1'b0;
                end
                OP_WRITE: begin
                    state_q <= ST_DATA;
                    shift_q <= tx_q;
                    scl_drive_low_q <= 1'b1;
                    sda_drive_low_q <= !tx_q[7];
                end
                OP_READ: begin
                    state_q <= ST_DATA;
                    shift_q <= '0;
                    scl_drive_low_q <= 1'b1;
                    sda_drive_low_q <= 1'b0;
                end
                OP_STOP: begin
                    state_q <= ST_STOP;
                    scl_drive_low_q <= 1'b1;
                    sda_drive_low_q <= 1'b1;
                end
                default: begin
                    state_q <= ST_IDLE;
                    busy_q <= 1'b0;
                end
            endcase
        end else if (busy_q) begin
            if (baud_count_q < baud_q)
                baud_count_q <= baud_count_q + 1'b1;
            else begin
                baud_count_q <= '0;
                case (state_q)
                    ST_START: begin
                        if (phase_q == 2'd0) begin
                            sda_drive_low_q <= 1'b1;
                            scl_drive_low_q <= 1'b0;
                            phase_q <= 2'd1;
                        end else if (phase_q == 2'd1) begin
                            sda_drive_low_q <= 1'b0;
                            phase_q <= 2'd2;
                        end else if (phase_q == 2'd2) begin
                            sda_drive_low_q <= 1'b0;
                            scl_drive_low_q <= 1'b0;
                            phase_q <= 2'd3;
                        end else begin
                            bus_active_q <= 1'b1;
                            busy_q <= 1'b0;
                            done_q <= 1'b1;
                            state_q <= ST_IDLE;
                        end
                    end
                    ST_DATA: begin
                        case (phase_q)
                            2'd0: begin
                                scl_drive_low_q <= 1'b0;
                                phase_q <= 2'd1;
                            end
                            2'd1: begin
                                scl_drive_low_q <= 1'b0;
                                if (active_op_q == OP_READ)
                                    shift_q <= {shift_q[6:0], sda_sync_q[1]};
                                phase_q <= 2'd2;
                            end
                            2'd2: begin
                                if (!control_q[2] || scl_sync_q[1])
                                    scl_drive_low_q <= 1'b1;
                                phase_q <= 2'd3;
                            end
                            2'd3: begin
                                scl_drive_low_q <= 1'b1;
                                if (bit_index_q == 3'd7) begin
                                    bit_index_q <= '0;
                                    phase_q <= '0;
                                    state_q <= ST_ACK;
                                end else begin
                                    bit_index_q <= bit_index_q + 1'b1;
                                    phase_q <= '0;
                                    if (active_op_q == OP_WRITE) begin
                                        shift_q <= {shift_q[6:0], 1'b0};
                                        sda_drive_low_q <= !shift_q[6];
                                    end
                                end
                            end
                        endcase
                    end
                    ST_ACK: begin
                        if (active_op_q == OP_WRITE) begin
                            scl_drive_low_q <= 1'b1;
                            sda_drive_low_q <= 1'b0;
                            nack_q <= sda_sync_q[1];
                        end else begin
                            rx_q <= shift_q;
                            sda_drive_low_q <= rx_nack_q;
                            scl_drive_low_q <= 1'b1;
                        end
                        busy_q <= 1'b0;
                        done_q <= 1'b1;
                        state_q <= ST_IDLE;
                    end
                    ST_STOP: begin
                        sda_drive_low_q <= 1'b0;
                        scl_drive_low_q <= 1'b0;
                        bus_active_q <= 1'b0;
                        busy_q <= 1'b0;
                        done_q <= 1'b1;
                        state_q <= ST_IDLE;
                    end
                    default: begin
                        state_q <= ST_IDLE;
                        busy_q <= 1'b0;
                    end
                endcase
            end
        end
    end
endmodule
