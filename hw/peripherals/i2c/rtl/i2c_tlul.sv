
/*
 * TileLink-UL I2C Master Controller for Auriga SoC
 */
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

    localparam logic [7:0] ADDR_CMD     = 8'h00;
    localparam logic [7:0] ADDR_TX      = 8'h04;
    localparam logic [7:0] ADDR_RX      = 8'h08;
    localparam logic [7:0] ADDR_STATUS  = 8'h0c;
    localparam logic [7:0] ADDR_CONTROL = 8'h10;
    localparam logic [7:0] ADDR_BAUD    = 8'h14;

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

    // Registers
    logic [7:0]  tx_data_q;
    logic [7:0]  rx_data_q;
    logic [7:0]  control_q;
    logic [15:0] baud_div_q;

    // TileLink response holding registers
    logic        d_valid_q;
    tl_d_chan_t  d_q;
    logic        a_known;
    logic        a_is_write;
    logic        a_aligned;
    logic        a_accept;
    logic        cmd_valid_write;
    logic [2:0]  cmd_op;
    logic        start_cmd;

    // I2C FSM & timing state
    i2c_state_t  state_q;
    logic [2:0]  active_op_q;
    logic        rx_nack_q;
    logic [1:0]  phase_q;
    logic [2:0]  bit_idx_q;
    logic [15:0] baud_cnt_q;
    logic [7:0]  shift_q;
    logic        busy_q;
    logic        done_q;
    logic        nack_q;
    logic        bus_active_q;
    logic        scl_drive_low_q;
    logic        sda_drive_low_q;

    // Synchronize external open-drain inputs
    logic [1:0]  scl_sync_q;
    logic [1:0]  sda_sync_q;
    logic        scl_line;
    logic        sda_line;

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
    assign scl_oe = control_q[1] && scl_drive_low_q;
    assign sda_o  = 1'b0;
    assign sda_oe = control_q[1] && sda_drive_low_q;

    // TileLink-UL decode & handshake
    assign device_o.a_ready = !d_valid_q;
    assign device_o.d_valid = d_valid_q;
    assign device_o.d       = d_q;

    assign a_is_write = (host_i.a.opcode == TL_A_PUT_FULL) ||
                        (host_i.a.opcode == TL_A_PUT_PARTIAL);
    assign a_known    = (host_i.a.address[7:0] == ADDR_CMD)     ||
                        (host_i.a.address[7:0] == ADDR_TX)      ||
                        (host_i.a.address[7:0] == ADDR_RX)      ||
                        (host_i.a.address[7:0] == ADDR_STATUS)  ||
                        (host_i.a.address[7:0] == ADDR_CONTROL) ||
                        (host_i.a.address[7:0] == ADDR_BAUD);
    assign a_aligned  = (host_i.a.size == 2'd2) &&
                        (host_i.a.address[1:0] == 2'b00);
    assign a_accept   = host_i.a_valid && device_o.a_ready;

    assign cmd_op = host_i.a.data[3:1];
    assign cmd_valid_write = (cmd_op == OP_START) ||
                             (cmd_op == OP_WRITE) ||
                             (cmd_op == OP_READ)  ||
                             (cmd_op == OP_STOP)  ||
                             (cmd_op == OP_REP_START);

    assign start_cmd = a_accept && a_is_write && !host_i.a.corrupt && a_aligned &&
                       (host_i.a.address[7:0] == ADDR_CMD) &&
                       host_i.a.mask[0] && host_i.a.data[0] &&
                       cmd_valid_write && control_q[1] && !busy_q;

    assign IRQ = control_q[0] && done_q;

    // TileLink-UL register access
    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            tx_data_q  <= 8'h00;
            control_q  <= 8'h00;
            baud_div_q <= 16'd249; // 100 kHz @ 100 MHz clk_i
            d_valid_q  <= 1'b0;
            d_q        <= '0;
        end else begin
            if (d_valid_q && host_i.d_ready)
                d_valid_q <= 1'b0;

            if (a_accept) begin
                d_valid_q <= 1'b1;
                d_q       <= '0;
                d_q.opcode <= (host_i.a.opcode == TL_A_GET) ?
                              TL_D_ACCESS_ACK_DATA : TL_D_ACCESS_ACK;
                d_q.size   <= host_i.a.size;
                d_q.source <= host_i.a.source;
                d_q.denied <= !a_known || host_i.a.corrupt || !a_aligned ||
                              !(host_i.a.opcode == TL_A_GET || a_is_write) ||
                              (busy_q && (host_i.a.address[7:0] == ADDR_CMD)) ||
                              (a_is_write &&
                               ((host_i.a.address[7:0] == ADDR_RX) ||
                                (host_i.a.address[7:0] == ADDR_STATUS)));

                if (host_i.a.opcode == TL_A_GET) begin
                    case (host_i.a.address[7:0])
                        ADDR_CMD:     d_q.data <= 32'b0;
                        ADDR_TX:      d_q.data <= {24'b0, tx_data_q};
                        ADDR_RX:      d_q.data <= {24'b0, rx_data_q};
                        ADDR_STATUS:  d_q.data <= {28'b0, bus_active_q, nack_q, busy_q, done_q};
                        ADDR_CONTROL: d_q.data <= {24'b0, control_q};
                        ADDR_BAUD:    d_q.data <= {16'b0, baud_div_q};
                        default:      d_q.data <= 32'b0;
                    endcase
                end

                if (a_is_write && !host_i.a.corrupt && a_aligned &&
                    !(busy_q && (host_i.a.address[7:0] == ADDR_CMD)) &&
                    !((host_i.a.address[7:0] == ADDR_RX) ||
                      (host_i.a.address[7:0] == ADDR_STATUS))) begin
                    case (host_i.a.address[7:0])
                        ADDR_TX: begin
                            if (host_i.a.mask[0])
                                tx_data_q <= host_i.a.data[7:0];
                        end
                        ADDR_CONTROL: begin
                            if (host_i.a.mask[0])
                                control_q <= host_i.a.data[7:0];
                        end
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

    // Quarter-SCL tick helper (pauses during clock stretching when enabled)
    logic stretch_wait;
    logic quarter_tick;

    assign stretch_wait = control_q[2] && !scl_drive_low_q && !scl_line;
    assign quarter_tick = (baud_cnt_q >= baud_div_q) && !stretch_wait;

    // I2C Master Engine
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
        end else if (!control_q[1]) begin
            // Soft reset / disabled: release bus immediately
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
            active_op_q <= cmd_op;
            rx_nack_q   <= host_i.a.data[4];
            phase_q     <= 2'd0;
            bit_idx_q   <= 3'd0;
            baud_cnt_q  <= 16'd0;
            busy_q      <= 1'b1;
            done_q      <= 1'b0;

            case (cmd_op)
                OP_START, OP_REP_START: begin
                    state_q         <= ST_START;
                    // For repeated start, keep SCL low initially so SDA can release high safely
                    scl_drive_low_q <= (cmd_op == OP_REP_START);
                    sda_drive_low_q <= 1'b0;
                end
                OP_WRITE: begin
                    state_q         <= ST_DATA;
                    shift_q         <= tx_data_q;
                    nack_q          <= 1'b0;
                    scl_drive_low_q <= 1'b1;
                    sda_drive_low_q <= !tx_data_q[7];
                end
                OP_READ: begin
                    state_q         <= ST_DATA;
                    shift_q         <= 8'h00;
                    scl_drive_low_q <= 1'b1;
                    sda_drive_low_q <= 1'b0; // Release SDA so target can drive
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
                if (baud_cnt_q < baud_div_q)
                    baud_cnt_q <= baud_cnt_q + 16'd1;
            end else begin
                baud_cnt_q <= 16'd0;

                case (state_q)
                    // 4-phase START / REPEATED START:
                    // P0: SDA=1, SCL=1 (setup) -> P1: SDA=0, SCL=1 (START edge) ->
                    // P2: SDA=0, SCL=1 (hold)  -> P3: SDA=0, SCL=0 (ready for byte)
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

                    // 4-phase Data Bit (8 bits, MSB first):
                    // P0: SCL=0, SDA valid -> P1: SCL=1 (sample SDA) ->
                    // P2: SCL=1            -> P3: SCL=0 (advance bit or enter ACK)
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
                                        sda_drive_low_q <= 1'b0; // Release SDA for target ACK
                                    end else begin
                                        rx_data_q       <= shift_q;
                                        sda_drive_low_q <= !rx_nack_q; // 0 = ACK, 1 = NACK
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

                    // 4-phase 9th Clock (ACK / NACK):
                    // P0: SCL=1 -> P1: sample target ACK (OP_WRITE) ->
                    // P2: SCL=0 -> P3: complete byte command
                    ST_ACK: begin
                        case (phase_q)
                            2'd0: begin
                                scl_drive_low_q <= 1'b0;
                                phase_q         <= 2'd1;
                            end
                            2'd1: begin
                                if (active_op_q == OP_WRITE)
                                    nack_q <= sda_line; // SDA=1 means NACK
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

                    // 4-phase STOP:
                    // P0: SCL=0, SDA=0 -> P1: SCL=1, SDA=0 ->
                    // P2: SCL=1, SDA=1 (STOP edge) -> P3: release bus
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