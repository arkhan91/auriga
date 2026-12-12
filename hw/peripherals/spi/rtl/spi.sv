// SPDX-License-Identifier: MIT
// Copyright (c) 2026 arkhan91

module spi_engine #(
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
    output logic              SS,

    input  logic              SLV_SCLK_I,
    input  logic              SLV_CS_N_I,
    input  logic              SLV_MOSI_I,
    output logic              SLV_MISO_O
);
    import tlul_pkg::*;

    localparam logic [7:0] ADDR_CMD     = 8'h00;
    localparam logic [7:0] ADDR_TX      = 8'h04;
    localparam logic [7:0] ADDR_RX      = 8'h08;
    localparam logic [7:0] ADDR_STATUS  = 8'h0c;
    localparam logic [7:0] ADDR_CONTROL = 8'h10;
    localparam logic [7:0] ADDR_BAUD    = 8'h14;

    logic [7:0]  tx_data_q;
    logic [7:0]  control_q;
    logic [15:0] baud_div_q;
    logic        d_valid_q;
    tl_d_chan_t  d_q;

    logic a_is_write;
    logic a_is_read;
    logic a_aligned;
    logic a_known;
    logic a_accept;
    logic request_bad;

    // Master state.
    logic [2:0]  master_bit_q;
    logic [15:0] master_baud_count_q;
    logic        master_busy_q;
    logic        master_done_q;
    logic        master_sclk_q;
    logic        master_mosi_q;
    logic        master_ss_q;
    logic [7:0]  master_rx_q;
    logic [7:0]  master_tx_q;

    // Slave state.
    logic [7:0]  slave_rx_shift_q;
    logic [7:0]  slave_tx_shift_q;
    logic [2:0]  slave_bit_q;
    logic        slave_rx_valid_q;
    logic        slave_selected_q;
    logic        slave_sclk_d0;
    logic        slave_sclk_d1;
    logic        slave_mosi_d0;
    logic        slave_mosi_d1;
    logic        slave_cs_d0;
    logic        slave_cs_d1;
    logic        slave_load_q;

    assign device_o.a_ready = !d_valid_q;
    assign device_o.d_valid = d_valid_q;
    assign device_o.d = d_q;

    assign a_is_read = host_i.a.opcode == TL_A_GET;
    assign a_is_write = host_i.a.opcode == TL_A_PUT_FULL ||
                        host_i.a.opcode == TL_A_PUT_PARTIAL;
    assign a_aligned = host_i.a.size == 2'd2 &&
                       host_i.a.address[1:0] == 2'b00;
    assign a_accept = host_i.a_valid && device_o.a_ready;
    assign a_known = (host_i.a.address[7:0] == ADDR_CMD) ||
                     (host_i.a.address[7:0] == ADDR_TX) ||
                     (host_i.a.address[7:0] == ADDR_RX) ||
                     (host_i.a.address[7:0] == ADDR_STATUS) ||
                     (host_i.a.address[7:0] == ADDR_CONTROL) ||
                     (host_i.a.address[7:0] == ADDR_BAUD);

    always_comb begin
        request_bad = host_i.a.corrupt ||
                      !a_aligned ||
                      !a_known ||
                      (!a_is_read && !a_is_write);

        if (a_is_write &&
            (host_i.a.address[7:0] == ADDR_RX ||
             host_i.a.address[7:0] == ADDR_STATUS))
            request_bad = 1'b1;

        if (MASTER_MODE &&
            master_busy_q &&
            (host_i.a.address[7:0] == ADDR_CMD ||
             host_i.a.address[7:0] == ADDR_TX) &&
            a_is_write)
            request_bad = 1'b1;
    end

    assign IRQ = control_q[0] &&
                 (MASTER_MODE ? master_done_q : slave_rx_valid_q);

    always_comb begin
        if (MASTER_MODE) begin
            SCLK = master_sclk_q;
            MOSI = master_mosi_q;
            SS = master_ss_q;
            SLV_MISO_O = 1'bz;
        end else begin
            SCLK = 1'bz;
            MOSI = 1'bz;
            SS = 1'bz;
            SLV_MISO_O = slave_selected_q ? slave_tx_shift_q[7] : 1'bz;
        end
    end

    // TileLink register interface.
    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            tx_data_q <= '0;
            control_q <= '0;
            baud_div_q <= 16'd16;
            d_valid_q <= 1'b0;
            d_q <= '0;
            slave_load_q <= 1'b0;
        end else begin
            if (d_valid_q && host_i.d_ready)
                d_valid_q <= 1'b0;

            slave_load_q <= 1'b0;

            if (a_accept) begin
                d_valid_q <= 1'b1;
                d_q <= '0;
                d_q.opcode <= a_is_read ?
                              TL_D_ACCESS_ACK_DATA : TL_D_ACCESS_ACK;
                d_q.size <= host_i.a.size;
                d_q.source <= host_i.a.source;
                d_q.denied <= request_bad;

                if (a_is_read && !request_bad) begin
                    case (host_i.a.address[7:0])
                        ADDR_CMD:
                            d_q.data <= '0;
                        ADDR_TX:
                            d_q.data <= {24'b0, tx_data_q};
                        ADDR_RX:
                            d_q.data <= MASTER_MODE ?
                                        {24'b0, master_rx_q} :
                                        {24'b0, slave_rx_shift_q};
                        ADDR_STATUS:
                            if (MASTER_MODE)
                                d_q.data <= {30'b0, master_busy_q, master_done_q};
                            else
                                d_q.data <= {30'b0, slave_selected_q,
                                             slave_rx_valid_q};
                        ADDR_CONTROL:
                            d_q.data <= {24'b0, control_q};
                        ADDR_BAUD:
                            d_q.data <= {16'b0, baud_div_q};
                        default:
                            d_q.data <= '0;
                    endcase
                end

                if (a_is_write && !request_bad) begin
                    case (host_i.a.address[7:0])
                        ADDR_TX: begin
                            if (host_i.a.mask[0]) begin
                                tx_data_q <= host_i.a.data[7:0];
                                if (!MASTER_MODE)
                                    slave_load_q <= 1'b1;
                            end
                        end
                        ADDR_CMD: begin
                            if (!MASTER_MODE &&
                                host_i.a.mask[0] &&
                                host_i.a.data[0])
                                slave_load_q <= 1'b1;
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

    // Master SPI engine.
    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            master_sclk_q <= 1'b0;
            master_mosi_q <= 1'b0;
            master_ss_q <= 1'b1;
            master_busy_q <= 1'b0;
            master_done_q <= 1'b0;
            master_bit_q <= '0;
            master_baud_count_q <= '0;
            master_rx_q <= '0;
            master_tx_q <= '0;
        end else if (MASTER_MODE) begin
            if (a_accept &&
                a_is_write &&
                !request_bad &&
                host_i.a.address[7:0] == ADDR_CMD &&
                host_i.a.data[0] &&
                host_i.a.mask[0]) begin
                master_sclk_q <= control_q[3];
                master_mosi_q <= tx_data_q[7];
                master_ss_q <= 1'b0;
                master_busy_q <= 1'b1;
                master_done_q <= 1'b0;
                master_bit_q <= '0;
                master_baud_count_q <= '0;
                master_rx_q <= '0;
                master_tx_q <= tx_data_q;
            end else if (master_busy_q) begin
                if (master_baud_count_q >= baud_div_q) begin
                    master_baud_count_q <= '0;
                    if (master_sclk_q == control_q[3]) begin
                        // Leading edge.
                        if (control_q[4] == 1'b0)
                            master_rx_q[7-master_bit_q] <= MISO;
                        else
                            master_mosi_q <= master_tx_q[7-master_bit_q];
                    end else begin
                        // Trailing edge.
                        if (control_q[4] == 1'b1)
                            master_rx_q[7-master_bit_q] <= MISO;

                        if (master_bit_q == 3'd7) begin
                            master_busy_q <= 1'b0;
                            master_ss_q <= 1'b1;
                            master_done_q <= 1'b1;
                        end else begin
                            master_bit_q <= master_bit_q + 1'b1;
                            if (control_q[4] == 1'b0 &&
                                master_bit_q < 3'd7)
                                master_mosi_q <= master_tx_q[6-master_bit_q];
                        end
                    end
                    master_sclk_q <= ~master_sclk_q;
                end else begin
                    master_baud_count_q <= master_baud_count_q + 1'b1;
                end
            end
        end
    end

    // Slave clock synchronization and SPI state.
    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            slave_sclk_d0 <= 1'b0;
            slave_sclk_d1 <= 1'b0;
            slave_mosi_d0 <= 1'b0;
            slave_mosi_d1 <= 1'b0;
            slave_cs_d0 <= 1'b1;
            slave_cs_d1 <= 1'b1;
            slave_tx_shift_q <= '0;
            slave_rx_shift_q <= '0;
            slave_bit_q <= '0;
            slave_rx_valid_q <= 1'b0;
            slave_selected_q <= 1'b0;
        end else if (!MASTER_MODE) begin
            slave_sclk_d1 <= slave_sclk_d0;
            slave_sclk_d0 <= SLV_SCLK_I;
            slave_mosi_d1 <= slave_mosi_d0;
            slave_mosi_d0 <= SLV_MOSI_I;
            slave_cs_d1 <= slave_cs_d0;
            slave_cs_d0 <= SLV_CS_N_I;

            if (slave_cs_d1 == 1'b1 && slave_cs_d0 == 1'b0) begin
                slave_selected_q <= 1'b1;
                slave_tx_shift_q <= tx_data_q;
                slave_rx_shift_q <= '0;
                slave_bit_q <= '0;
                slave_rx_valid_q <= 1'b0;
            end else if (slave_cs_d0 == 1'b1) begin
                slave_selected_q <= 1'b0;
            end

            if (slave_load_q)
                slave_tx_shift_q <= tx_data_q;

            if (slave_selected_q && slave_cs_d0 == 1'b0) begin
                logic leading_edge;
                logic trailing_edge;
                leading_edge = (slave_sclk_d1 == control_q[3]) &&
                               (slave_sclk_d0 != control_q[3]);
                trailing_edge = (slave_sclk_d1 != control_q[3]) &&
                                (slave_sclk_d0 == control_q[3]);

                if (control_q[4] == 1'b0) begin
                    if (leading_edge)
                        slave_rx_shift_q <= {slave_rx_shift_q[6:0],
                                             slave_mosi_d0};
                    if (trailing_edge) begin
                        if (slave_bit_q == 3'd7)
                            slave_rx_valid_q <= 1'b1;
                        else
                            slave_bit_q <= slave_bit_q + 1'b1;
                        slave_tx_shift_q <= {slave_tx_shift_q[6:0], 1'b0};
                    end
                end else begin
                    if (trailing_edge) begin
                        slave_rx_shift_q <= {slave_rx_shift_q[6:0],
                                             slave_mosi_d0};
                        slave_tx_shift_q <= {slave_tx_shift_q[6:0], 1'b0};
                        if (slave_bit_q == 3'd7) begin
                            slave_rx_valid_q <= 1'b1;
                        end else begin
                            slave_bit_q <= slave_bit_q + 1'b1;
                        end
                    end
                end
            end
        end
    end

endmodule

module spi_slave_core (
    input  logic        clk,
    input  logic        rst_n,
    input  logic        cen,
    input  logic        sync_rst,
    input  logic [7:0]  tx_data,
    input  logic        load_tx,
    output logic [7:0]  rx_data,
    output logic        rx_valid,
    input  logic        cpol,
    input  logic        cpha,
    input  logic        spi_clk,
    input  logic        spi_cs,
    input  logic        spi_miso,
    output logic        spi_mosi
);
    logic [7:0] tx_shift_q;
    logic [7:0] rx_shift_q;
    logic [2:0] bit_q;
    logic       rx_valid_q;
    logic       selected_q;
    logic       clk_d0;
    logic       clk_d1;
    logic       mosi_d0;
    logic       mosi_d1;

    assign rx_data = rx_shift_q;
    assign rx_valid = rx_valid_q;
    assign spi_mosi = (!spi_cs && cen) ? tx_shift_q[7] : 1'bz;

    always_ff @(posedge clk or posedge rst_n) begin
        if (rst_n) begin
            tx_shift_q <= '0;
            rx_shift_q <= '0;
            bit_q <= '0;
            rx_valid_q <= 1'b0;
            selected_q <= 1'b0;
            clk_d0 <= 1'b0;
            clk_d1 <= 1'b0;
            mosi_d0 <= 1'b0;
            mosi_d1 <= 1'b0;
        end else if (sync_rst) begin
            tx_shift_q <= '0;
            rx_shift_q <= '0;
            bit_q <= '0;
            rx_valid_q <= 1'b0;
        end else begin
            clk_d1 <= clk_d0;
            clk_d0 <= spi_clk;
            mosi_d1 <= mosi_d0;
            mosi_d0 <= spi_miso;

            if (!spi_cs) begin
                selected_q <= 1'b1;
                if (load_tx) begin
                    tx_shift_q <= tx_data;
                    rx_shift_q <= '0;
                    bit_q <= '0;
                    rx_valid_q <= 1'b0;
                end

                if (clk_d1 == cpol && clk_d0 != cpol) begin
                    if (cpha == 1'b0)
                        rx_shift_q <= {rx_shift_q[6:0], mosi_d0};
                end

                if (clk_d1 != cpol && clk_d0 == cpol) begin
                    if (cpha == 1'b1)
                        rx_shift_q <= {rx_shift_q[6:0], mosi_d0};
                    tx_shift_q <= {tx_shift_q[6:0], 1'b0};
                    if (bit_q == 3'd7)
                        rx_valid_q <= 1'b1;
                    else
                        bit_q <= bit_q + 1'b1;
                    if (cpha == 1'b0)
                        tx_shift_q <= {tx_shift_q[6:0], 1'b0};
                end
            end else begin
                selected_q <= 1'b0;
                rx_valid_q <= 1'b0;
            end
        end
    end
endmodule

// Compatibility wrapper for existing module-oriented testbenches.
module spi_slave (
    input  logic        clk,
    input  logic        rst_n,
    input  logic        cen,
    input  logic        sync_rst,
    input  logic [7:0]  tx_data,
    input  logic        load_tx,
    output logic [7:0]  rx_data,
    output logic        rx_valid,
    input  logic        cpol,
    input  logic        cpha,
    input  logic        spi_clk,
    input  logic        spi_cs,
    input  logic        spi_miso,
    output logic        spi_mosi
);
    spi_slave_core u_core (
        .clk(clk),
        .rst_n(rst_n),
        .cen(cen),
        .sync_rst(sync_rst),
        .tx_data(tx_data),
        .load_tx(load_tx),
        .rx_data(rx_data),
        .rx_valid(rx_valid),
        .cpol(cpol),
        .cpha(cpha),
        .spi_clk(spi_clk),
        .spi_cs(spi_cs),
        .spi_miso(spi_miso),
        .spi_mosi(spi_mosi)
    );
endmodule

// Compatibility name used by older core-only testbenches.
module spi_core (
    input  logic        spi_clk,
    input  logic        cpol,
    input  logic        cpha,
    input  logic        rst,
    input  logic        spi_cs,
    input  logic [7:0]  tx_data,
    input  logic        load_tx,
    output logic [7:0]  rx_data,
    output logic        spi_mosi,
    input  logic        spi_miso
);
    spi_slave_core u_core (
        .clk(spi_clk),
        .rst_n(rst),
        .cen(1'b1),
        .sync_rst(1'b0),
        .tx_data(tx_data),
        .load_tx(load_tx),
        .rx_data(rx_data),
        .rx_valid(),
        .cpol(cpol),
        .cpha(cpha),
        .spi_clk(spi_clk),
        .spi_cs(spi_cs),
        .spi_miso(spi_miso),
        .spi_mosi(spi_mosi)
    );
endmodule

// Compatibility wrapper for existing TileLink SoC and peripheral testbench instantiations.
module spi_master_tlul (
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
    spi_engine #(
        .MASTER_MODE(1'b1)
    ) u_master (
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .host_i(host_i),
        .device_o(device_o),
        .IRQ(IRQ),
        .SCLK(SCLK),
        .MOSI(MOSI),
        .MISO(MISO),
        .SS(SS),
        .SLV_SCLK_I(1'b0),
        .SLV_CS_N_I(1'b1),
        .SLV_MOSI_I(1'b0),
        .SLV_MISO_O()
    );
endmodule
