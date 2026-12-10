// SPDX-License-Identifier: MIT
// Copyright (c) 2026 arkhan91

module spi_slave_core (
    /*      System Interface              */
    input  logic        clk,           // system clock input
    input  logic        rst_n,         // reset signal (active high, matching original spi_slave)
    input  logic        cen,           // clock enable
    input  logic        sync_rst,      // sync_reset signal

    input  logic [7:0]  tx_data,       // Data to transmit
    input  logic        load_tx,       // Load signal for TX data
    output logic [7:0]  rx_data,       // Received data
    output logic        rx_valid,      // Received data valid

    /*      SPI Interface              */
    input  logic        cpol,          // Clock polarity
    input  logic        cpha,          // Clock phase
    input  logic        spi_clk,       // SPI clock input
    input  logic        spi_cs,        // SPI Chip Select (active low)
    input  logic        spi_miso,      // SPI Master In Slave Out data input
    output logic        spi_mosi       // SPI Master Out Slave In data output
);
    logic clk_out;                     // Non-inverted clock from the clock mux
    logic clk_out_inv;                 // Inverted clock from the clock mux
    logic [7:0] shift_reg;             // 8-bit shift register
    logic [2:0] bit_cnt;               // Bit counter
    logic [7:0] rx_data_q;
    logic       rx_valid_q;

    always_comb begin
        case ({cpol, cpha})
            2'b00: begin
                clk_out     =  spi_clk;
                clk_out_inv = ~spi_clk;
            end
            2'b01: begin
                clk_out     = ~spi_clk;
                clk_out_inv =  spi_clk;
            end
            2'b10: begin
                clk_out     = ~spi_clk;
                clk_out_inv =  spi_clk;
            end
            2'b11: begin
                clk_out     =  spi_clk;
                clk_out_inv = ~spi_clk;
            end
            default: begin
                clk_out     =  spi_clk;
                clk_out_inv = ~spi_clk;
            end
        endcase
    end

    always_ff @(posedge clk_out or posedge rst_n) begin
        if (rst_n) begin
            shift_reg  <= 8'b0;
            bit_cnt    <= 3'b0;
            rx_data_q  <= 8'b0;
            rx_valid_q <= 1'b0;
        end else if (sync_rst) begin
            shift_reg  <= 8'b0;
            bit_cnt    <= 3'b0;
            rx_data_q  <= 8'b0;
            rx_valid_q <= 1'b0;
        end else if (~spi_cs && cen) begin
            if (load_tx) begin
                shift_reg  <= tx_data;
                bit_cnt    <= 3'b0;
                rx_valid_q <= 1'b0;
            end else begin
                rx_data_q <= {shift_reg[6:0], spi_miso};
                if (bit_cnt < 3'b111) begin
                    shift_reg <= {shift_reg[6:0], 1'b0};
                    bit_cnt   <= bit_cnt + 1'b1;
                end else begin
                    rx_valid_q <= 1'b1;
                end
            end
        end
    end

    always_comb begin
        rx_data = rx_data_q;
        rx_valid = rx_valid_q;
        if (~spi_cs) begin
            spi_mosi = shift_reg[7];
        end else begin
            spi_mosi = 1'bz;
        end
    end
endmodule


module spi_unified_tlul #(
    parameter bit MASTER_MODE = 1'b1
) (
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

    // Shared TL-UL & register state
    logic [7:0]  tx_data_q;
    logic [7:0]  rx_data_q;
    logic [7:0]  control_q;
    logic [15:0] baud_div_q;
    logic        d_valid_q;
    tl_d_chan_t  d_q;
    logic        a_known;
    logic        a_is_write;
    logic        a_aligned;
    logic        a_accept;
    logic        write_allowed;

    // Master-mode signals
    logic [2:0]  bit_q;
    logic [15:0] baud_count_q;
    logic        busy_q;
    logic        done_q;
    logic        start_spi;
    logic        mst_sclk_q;
    logic        mst_mosi_q;
    logic        mst_ss_q;
    logic [7:0]  mst_rx_data_q;

    // Slave-mode signals
    logic        slv_load_tx_q;
    logic [7:0]  slv_rx_data;
    logic        slv_rx_valid;
    logic        slv_mosi;
    logic        slv_active_n;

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

    assign write_allowed = a_is_write && !host_i.a.corrupt && a_aligned &&
                           !(MASTER_MODE && busy_q && (host_i.a.address[7:0] == ADDR_CMD)) &&
                           !((host_i.a.address[7:0] == ADDR_RX) ||
                             (host_i.a.address[7:0] == ADDR_STATUS));

    assign start_spi = MASTER_MODE && a_accept && a_is_write &&
                       !host_i.a.corrupt && a_aligned &&
                       (host_i.a.address[7:0] == ADDR_CMD) &&
                       host_i.a.data[0] && !busy_q;

    assign slv_active_n = !MASTER_MODE && !SS;
    assign IRQ = MASTER_MODE ? (control_q[0] && done_q)
                             : (control_q[0] && slv_rx_valid);

    always_comb begin
        if (MASTER_MODE) begin
            SCLK = mst_sclk_q;
            MOSI = mst_mosi_q;
            SS   = mst_ss_q;
        end else begin
            // In slave mode, SCLK is driven externally by the SPI master,
            // SS is an active-low chip select input, and MOSI carries slave TX out.
            SCLK = 1'bz;
            MOSI = slv_mosi;
            SS   = 1'b1;
        end
    end

    // Instantiate slave engine when MASTER_MODE == 0
    if (!MASTER_MODE) begin : gen_slave
        logic slv_spi_clk_in;
        logic slv_cs_in;
        logic slv_miso_in;

        // Map external SPI pins onto slave ports:
        // External master drives SCLK -> slave spi_clk
        // External master drives SS   -> slave spi_cs
        // External master drives MOSI -> slave spi_miso
        assign slv_spi_clk_in = SCLK;
        assign slv_cs_in      = SS;
        assign slv_miso_in    = MISO;

        spi_slave_core u_spi_slave_core (
            .clk      (clk_i),
            .rst_n    (!arst_ni),
            .cen      (control_q[2] | ~control_q[2]), // Enabled by default; bit 2 can gate if desired
            .sync_rst (control_q[1]),
            .tx_data  (tx_data_q),
            .load_tx  (slv_load_tx_q),
            .rx_data  (slv_rx_data),
            .rx_valid (slv_rx_valid),
            .cpol     (control_q[3]),
            .cpha     (control_q[4]),
            .spi_clk  (slv_spi_clk_in),
            .spi_cs   (slv_cs_in),
            .spi_miso (slv_miso_in),
            .spi_mosi (slv_mosi)
        );
    end else begin : gen_no_slave
        assign slv_rx_data  = 8'h00;
        assign slv_rx_valid = 1'b0;
        assign slv_mosi     = 1'b0;
    end

    // TileLink-UL register & response logic
    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            tx_data_q     <= '0;
            control_q     <= '0;
            baud_div_q    <= 16'd16;
            d_valid_q     <= 1'b0;
            d_q           <= '0;
            slv_load_tx_q <= 1'b0;
        end else begin
            if (d_valid_q && host_i.d_ready)
                d_valid_q <= 1'b0;

            if (slv_load_tx_q)
                slv_load_tx_q <= 1'b0;

            if (a_accept) begin
                d_valid_q <= 1'b1;
                d_q       <= '0;
                d_q.opcode <= (host_i.a.opcode == TL_A_GET) ?
                              TL_D_ACCESS_ACK_DATA : TL_D_ACCESS_ACK;
                d_q.size   <= host_i.a.size;
                d_q.source <= host_i.a.source;
                d_q.denied <= !a_known || host_i.a.corrupt || !a_aligned ||
                              !(host_i.a.opcode == TL_A_GET || a_is_write) ||
                              (MASTER_MODE && busy_q && (host_i.a.address[7:0] == ADDR_CMD)) ||
                              (a_is_write &&
                               ((host_i.a.address[7:0] == ADDR_RX) ||
                                (host_i.a.address[7:0] == ADDR_STATUS)));

                if (host_i.a.opcode == TL_A_GET) begin
                    case (host_i.a.address[7:0])
                        ADDR_CMD:     d_q.data <= '0;
                        ADDR_TX:      d_q.data <= {24'b0, tx_data_q};
                        ADDR_RX:      d_q.data <= {24'b0, rx_data_q};
                        ADDR_STATUS:  d_q.data <= MASTER_MODE ?
                                                  {30'b0, busy_q, done_q} :
                                                  {30'b0, slv_active_n, slv_rx_valid};
                        ADDR_CONTROL: d_q.data <= {24'b0, control_q};
                        ADDR_BAUD:    d_q.data <= {16'b0, baud_div_q};
                        default:      d_q.data <= '0;
                    endcase
                end

                if (write_allowed) begin
                    case (host_i.a.address[7:0])
                        ADDR_TX: begin
                            if (host_i.a.mask[0]) begin
                                tx_data_q <= host_i.a.data[7:0];
                                if (!MASTER_MODE)
                                    slv_load_tx_q <= 1'b1;
                            end
                        end
                        ADDR_CMD: begin
                            if (!MASTER_MODE && host_i.a.mask[0] && host_i.a.data[0])
                                slv_load_tx_q <= 1'b1;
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

    // RX register mux between Master and Slave modes
    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            rx_data_q <= '0;
        end else if (MASTER_MODE) begin
            rx_data_q <= mst_rx_data_q;
        end else if (slv_rx_valid) begin
            rx_data_q <= slv_rx_data;
        end
    end

    // Master SPI transfer state machine
    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            mst_sclk_q    <= 1'b0;
            mst_mosi_q    <= 1'b0;
            mst_ss_q      <= 1'b1;
            busy_q        <= 1'b0;
            done_q        <= 1'b0;
            bit_q         <= '0;
            baud_count_q  <= '0;
            mst_rx_data_q <= '0;
        end else if (start_spi) begin
            mst_sclk_q    <= 1'b0;
            mst_ss_q      <= 1'b0;
            mst_mosi_q    <= tx_data_q[7];
            busy_q        <= 1'b1;
            done_q        <= 1'b0;
            bit_q         <= '0;
            baud_count_q  <= '0;
            mst_rx_data_q <= '0;
        end else if (MASTER_MODE && busy_q) begin
            if (baud_count_q >= baud_div_q) begin
                baud_count_q <= '0;
                mst_sclk_q   <= ~mst_sclk_q;
                if (!mst_sclk_q) begin
                    mst_rx_data_q[7-bit_q] <= MISO;
                end else if (bit_q == 3'd7) begin
                    busy_q        <= 1'b0;
                    mst_ss_q      <= 1'b1;
                    done_q        <= 1'b1;
                end else begin
                    bit_q         <= bit_q + 1'b1;
                    mst_mosi_q    <= tx_data_q[6-bit_q];
                end
            end else begin
                baud_count_q <= baud_count_q + 1'b1;
            end
        end
    end
endmodule