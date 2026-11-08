create_clock -name clk_i -period 25.000 [get_ports clk_i]
create_clock -name jtag_tck_i -period 100.000 [get_ports jtag_tck_i]

set_clock_groups -asynchronous \
    -group [get_clocks clk_i] \
    -group [get_clocks jtag_tck_i]

set_clock_uncertainty 0.200 [get_clocks clk_i]
set_clock_uncertainty 1.000 [get_clocks jtag_tck_i]

set_input_delay -clock [get_clocks clk_i] -max 2.000 \
    [get_ports {uart_rx_i spi_miso_i}]
set_input_delay -clock [get_clocks clk_i] -min 0.000 \
    [get_ports {uart_rx_i spi_miso_i}]
set_input_transition 0.100 [get_ports {uart_rx_i spi_miso_i}]

set_input_delay -clock [get_clocks jtag_tck_i] -max 10.000 \
    [get_ports {jtag_tms_i jtag_tdi_i}]
set_input_delay -clock [get_clocks jtag_tck_i] -min 0.000 \
    [get_ports {jtag_tms_i jtag_tdi_i}]
set_input_transition 0.100 [get_ports {jtag_tms_i jtag_tdi_i}]

set_false_path -from [get_ports {arst_ni jtag_trst_ni}]

set_output_delay -clock [get_clocks clk_i] -max 2.000 \
    [get_ports {debug_halted_o core_reset_ni_o peripheral_reset_ni_o peripheral_clock_enable_o instruction_access_error_o data_access_error_o gpio_out_o[*] uart_tx_o uart_tx_irq_o uart_rx_irq_o timer_irq_o spi_irq_o spi_sclk_o spi_mosi_o spi_ss_n_o dma_irq_o}]
set_output_delay -clock [get_clocks clk_i] -min 0.000 \
    [get_ports {debug_halted_o core_reset_ni_o peripheral_reset_ni_o peripheral_clock_enable_o instruction_access_error_o data_access_error_o gpio_out_o[*] uart_tx_o uart_tx_irq_o uart_rx_irq_o timer_irq_o spi_irq_o spi_sclk_o spi_mosi_o spi_ss_n_o dma_irq_o}]
set_output_delay -clock [get_clocks jtag_tck_i] -max 10.000 \
    [get_ports {jtag_tdo_o jtag_tdo_oe_o}]
set_output_delay -clock [get_clocks jtag_tck_i] -min 0.000 \
    [get_ports {jtag_tdo_o jtag_tdo_oe_o}]
