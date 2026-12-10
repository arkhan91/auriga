interface spi_uvm_if;
    import tlul_pkg::*;

    logic clk_i = 1'b0;
    logic arst_ni = 1'b0;
    tl_h2d_t host_i;
    tl_d2h_t device_o;
    logic irq, m_sclk, m_mosi, m_miso, m_ss;

    logic s_clk = 1'b0;
    logic s_rst_n = 1'b1;
    logic s_cen, s_sync_rst;
    logic [7:0] s_tx_data;
    logic s_load_tx;
    logic [7:0] s_rx_data;
    logic s_rx_valid;
    logic s_cpol, s_cpha, s_spi_clk, s_spi_cs, s_spi_miso, s_spi_mosi;

    clocking cb @(negedge clk_i);
        output arst_ni, host_i, m_miso;
        input device_o, irq, m_sclk, m_mosi, m_ss;
    endclocking
endinterface
