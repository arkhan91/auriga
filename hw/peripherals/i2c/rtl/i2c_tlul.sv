// SPDX-License-Identifier: MIT
// Copyright (c) 2026 arkhan91
module i2c_tlul (
    input  logic              clk_i,
    input  logic              arst_ni,
    input  tlul_pkg::tl_h2d_t host_i,
    output tlul_pkg::tl_d2h_t device_o,
    output logic              IRQ,

    // Open-drain I2C physical lines (connect to IO pad cells or wired-AND pull-ups)
    input  logic              scl_i,
    output logic              scl_o,
    output logic              scl_oe,
    input  logic              sda_i,
    output logic              sda_o,
    output logic              sda_oe
);
    import tlul_pkg::*;
    import i2c_reg_pkg::*;

    localparam logic [2:0] OP_START     = 3'b001;
    localparam logic [2:0] OP_WRITE     = 3'b010;
    localparam logic [2:0] OP_READ      = 3'b011;
    localparam logic [2:0] OP_STOP      = 3'b100;
    localparam logic [2:0] OP_REP_START = 3'b101;

    typedef enum logic [2:0] {
        ST_IDLE,
        ST_START,
        ST_DATA,
        ST_ACK,
        ST_STOP
    } i2c_state_t;

    i2c_reg2hw_t reg2hw;
    i2c_hw2reg_t hw2reg;

    logic       a_is_write;
    logic       a_aligned;
    logic       a_accept;
    logic       cmd_valid_op;
    logic       start_cmd;

    i2c_state_t state_q;
    logic [2:0] active_op_q;
    logic       rx_nack_q;
    logic [1:0] phase_q;
    logic [2:0] bit_idx_q;
    logic [15:0] baud_cnt_q;
    logic [7:0] shift_q;
    logic [7:0] rx_data_q;
    logic       busy_q;
    logic       done_q;
    logic       nack_q;
    logic       bus_active_q;
    logic       scl_drive_low_q;
    logic       sda_drive_low_q;

    logic [1:0] scl_sync_q;
    logic [1:0] sda_sync_q;
    logic       scl_line;
    logic       sda_line;
    logic       stretch_wait;
    logic       quarter_tick;

    // Generated TileLink-UL register bank & bus decoder
    i2c_reg_tlul u_reg_tlul (
        .clk_i    (clk_i),
        .arst_ni  (arst_ni),
        .host_i   (host_i),
        .device_o (device_o),
        .reg2hw_o (reg2hw),
        .hw2reg_i (hw2reg)
    );

    assign hw2reg.rx_data          = rx_data_q;
    assign hw2reg.status_done      = done_q;
    assign hw2reg.status_busy      = busy_q;
    assign hw2reg.status_nack      = nack_q;
    assign hw2reg.status_bus_active = bus_active_q;
    assign IRQ                     = reg2hw.control_irq_en && done_q;

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            scl_sync_q <= 2'b11;
            sda_sync_q <= 2'b11;
        end else begin
            scl_sync_q <= {scl_sync_q[0], scl_i};
            sda_sync_q <= {sda_sync_q[0], sda_i};
        end
    end

    assign scl_line = scl_sync_q[1];
    assign sda_line = sda_sync_q[1];

    // Open-drain outputs: drive 0 when _oe == 1, release (high-Z) when _oe == 0
    assign scl_o  = 1'b0;
    assign scl_oe = reg2hw.control_en && scl_drive_low_q;
    assign sda_o  = 1'b0;
    assign sda_oe = reg2hw.control_en && sda_drive_low_q;

    assign a_is_write = (host_i.a.opcode == TL_A_PUT_FULL) ||
                        (host_i.a.opcode == TL_A_PUT_PARTIAL);
    assign a_aligned  = (host_i.a.size == 2'd2) && (host_i.a.address[1:0] == 2'b00);
    assign a_accept   = host_i.a_valid && device_o.a_ready;

    assign cmd_valid_op = (reg2hw.cmd_op == OP_START)     ||
                          (reg2hw.cmd_op == OP_WRITE)     ||
                          (reg2hw.cmd_op == OP_READ)      ||
                          (reg2hw.cmd_op == OP_STOP)      ||
                          (reg2hw.cmd_op == OP_REP_START);

    assign start_cmd = a_accept && a_is_write && !host_i.a.corrupt && a_aligned &&
                       (host_i.a.address[7:0] == ADDR_CMD) &&
                       host_i.a.mask[0] && reg2hw.cmd_exec &&
                       cmd_valid_op && reg2hw.control_en && !busy_q;

    assign stretch_wait = reg2hw.control_clk_stretch_en && !scl_drive_low_q && !scl_line;
    assign quarter_tick = (baud_cnt_q >= reg2hw.baud_div) && !stretch_wait;

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            state_q         <= ST_IDLE;
            active_op_q     <= 3'b000;
            rx_nack_q       <= 1'b0;
            phase_q         <= 2'd0;
            bit_idx_q       <= 3'd0;
            baud_cnt_q      <= 16'd0;
            shift_q         <= 8'h00;
            rx_data_q       <= 8'h00;
            busy_q          <= 1'b0;
            done_q          <= 1'b0;
            nack_q          <= 1'b0;
            bus_active_q    <= 1'b0;
            scl_drive_low_q <= 1'b0;
            sda_drive_low_q <= 1'b0;
        end else if (!reg2hw.control_en) begin
            state_q         <= ST_IDLE;
            phase_q         <= 2'd0;
            bit_idx_q       <= 3'd0;
            baud_cnt_q      <= 16'd0;
            busy_q          <= 1'b0;
            done_q          <= 1'b0;
            nack_q          <= 1'b0;
            bus_active_q    <= 1'b0;
            scl_drive_low_q <= 1'b0;
            sda_drive_low_q <= 1'b0;
        end else if (start_cmd) begin
            active_op_q <= reg2hw.cmd_op;
            rx_nack_q   <= reg2hw.cmd_rx_nack;
            phase_q     <= 2'd0;
            bit_idx_q   <= 3'd0;
            baud_cnt_q  <= 16'd0;
            busy_q      <= 1'b1;
            done_q      <= 1'b0;

            case (reg2hw.cmd_op)
                OP_START, OP_REP_START: begin
                    state_q         <= ST_START;
                    scl_drive_low_q <= (reg2hw.cmd_op == OP_REP_START);
                    sda_drive_low_q <= 1'b0;
                end
                OP_WRITE: begin
                    state_q         <= ST_DATA;
                    shift_q         <= reg2hw.tx_data;
                    nack_q          <= 1'b0;
                    scl_drive_low_q <= 1'b1;
                    sda_drive_low_q <= !reg2hw.tx_data[7];
                end
                OP_READ: begin
                    state_q         <= ST_DATA;
                    shift_q         <= 8'h00;
                    scl_drive_low_q <= 1'b1;
                    sda_drive_low_q <= 1'b0;
                end
                OP_STOP: begin
                    state_q         <= ST_STOP;
                    scl_drive_low_q <= 1'b1;
                    sda_drive_low_q <= 1'b1;
                end
                default: begin
                    state_q <= ST_IDLE;
                    busy_q  <= 1'b0;
                end
            endcase
        end else if (busy_q) begin
            if (!quarter_tick) begin
                if (baud_cnt_q < reg2hw.baud_div)
                    baud_cnt_q <= baud_cnt_q + 16'd1;
            end else begin
                baud_cnt_q <= 16'd0;

                case (state_q)
                    ST_START: begin
                        case (phase_q)
                            2'd0: begin
                                scl_drive_low_q <= 1'b0;
                                sda_drive_low_q <= 1'b0;
                                phase_q         <= 2'd1;
                            end
                            2'd1: begin
                                scl_drive_low_q <= 1'b0;
                                sda_drive_low_q <= 1'b1;
                                phase_q         <= 2'd2;
                            end
                            2'd2: begin
                                scl_drive_low_q <= 1'b0;
                                sda_drive_low_q <= 1'b1;
                                phase_q         <= 2'd3;
                            end
                            2'd3: begin
                                scl_drive_low_q <= 1'b1;
                                sda_drive_low_q <= 1'b1;
                                bus_active_q    <= 1'b1;
                                busy_q          <= 1'b0;
                                done_q          <= 1'b1;
                                state_q         <= ST_IDLE;
                            end
                        endcase
                    end

                    ST_DATA: begin
                        case (phase_q)
                            2'd0: begin
                                scl_drive_low_q <= 1'b0;
                                phase_q         <= 2'd1;
                            end
                            2'd1: begin
                                if (active_op_q == OP_READ)
                                    shift_q <= {shift_q[6:0], sda_line};
                                phase_q <= 2'd2;
                            end
                            2'd2: begin
                                scl_drive_low_q <= 1'b1;
                                phase_q         <= 2'd3;
                            end
                            2'd3: begin
                                if (bit_idx_q == 3'd7) begin
                                    bit_idx_q <= 3'd0;
                                    phase_q   <= 2'd0;
                                    state_q   <= ST_ACK;
                                    if (active_op_q == OP_WRITE) begin
                                        sda_drive_low_q <= 1'b0;
                                    end else begin
                                        rx_data_q       <= shift_q;
                                        sda_drive_low_q <= !rx_nack_q;
                                    end
                                end else begin
                                    bit_idx_q <= bit_idx_q + 3'd1;
                                    phase_q   <= 2'd0;
                                    if (active_op_q == OP_WRITE) begin
                                        sda_drive_low_q <= !shift_q[6];
                                        shift_q         <= {shift_q[6:0], 1'b0};
                                    end
                                end
                            end
                        endcase
                    end

                    ST_ACK: begin
                        case (phase_q)
                            2'd0: begin
                                scl_drive_low_q <= 1'b0;
                                phase_q         <= 2'd1;
                            end
                            2'd1: begin
                                if (active_op_q == OP_WRITE)
                                    nack_q <= sda_line;
                                phase_q <= 2'd2;
                            end
                            2'd2: begin
                                scl_drive_low_q <= 1'b1;
                                phase_q         <= 2'd3;
                            end
                            2'd3: begin
                                sda_drive_low_q <= 1'b0;
                                busy_q          <= 1'b0;
                                done_q          <= 1'b1;
                                state_q         <= ST_IDLE;
                            end
                        endcase
                    end

                    ST_STOP: begin
                        case (phase_q)
                            2'd0: begin
                                scl_drive_low_q <= 1'b0;
                                sda_drive_low_q <= 1'b1;
                                phase_q         <= 2'd1;
                            end
                            2'd1: begin
                                scl_drive_low_q <= 1'b0;
                                sda_drive_low_q <= 1'b0;
                                phase_q         <= 2'd2;
                            end
                            2'd2: begin
                                scl_drive_low_q <= 1'b0;
                                sda_drive_low_q <= 1'b0;
                                phase_q         <= 2'd3;
                            end
                            2'd3: begin
                                bus_active_q <= 1'b0;
                                busy_q       <= 1'b0;
                                done_q       <= 1'b1;
                                state_q      <= ST_IDLE;
                            end
                        endcase
                    end

                    default: begin
                        state_q <= ST_IDLE;
                        busy_q  <= 1'b0;
                    end
                endcase
            end
        end
    end
endmodule