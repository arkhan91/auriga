module spi_uvm_tb;
    import uvm_pkg::*;
    import spi_uvm_pkg::*;

    spi_uvm_if spi_if();

    always #5ns spi_if.clk_i = ~spi_if.clk_i;
    always #5ns spi_if.s_clk = ~spi_if.s_clk;

    spi_master_tlul master (
        .clk_i(spi_if.clk_i), .arst_ni(spi_if.arst_ni),
        .host_i(spi_if.host_i), .device_o(spi_if.device_o),
        .IRQ(spi_if.irq), .SCLK(spi_if.m_sclk), .MOSI(spi_if.m_mosi),
        .MISO(spi_if.m_miso), .SS(spi_if.m_ss)
    );

    spi_slave slave (
        .clk(spi_if.s_clk), .rst_n(spi_if.s_rst_n), .cen(spi_if.s_cen),
        .sync_rst(spi_if.s_sync_rst), .tx_data(spi_if.s_tx_data),
        .load_tx(spi_if.s_load_tx), .rx_data(spi_if.s_rx_data),
        .rx_valid(spi_if.s_rx_valid), .cpol(spi_if.s_cpol),
        .cpha(spi_if.s_cpha), .spi_clk(spi_if.s_spi_clk),
        .spi_cs(spi_if.s_spi_cs), .spi_miso(spi_if.s_spi_miso),
        .spi_mosi(spi_if.s_spi_mosi)
    );

    initial begin
        if ($test$plusargs("WAVE")) begin
            $dumpfile("results/spi_uvm_tb.vcd");
            $dumpvars(0, spi_uvm_tb);
        end

        spi_if.host_i = '0;
        spi_if.host_i.d_ready = 1'b1;
        spi_if.m_miso = 1'b0;
        spi_if.s_cen = 1'b1;
        spi_if.s_sync_rst = 1'b0;
        spi_if.s_tx_data = '0;
        spi_if.s_load_tx = 1'b0;
        spi_if.s_cpol = 1'b0;
        spi_if.s_cpha = 1'b0;
        spi_if.s_spi_clk = 1'b0;
        spi_if.s_spi_cs = 1'b1;
        spi_if.s_spi_miso = 1'b0;
        uvm_config_db#(virtual spi_uvm_if)::set(null, "*", "vif", spi_if);
        run_test();
    end
endmodule
