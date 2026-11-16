create_clock -name clk_pad_io -period 25.000 [get_ports clk_pad_io]
create_clock -name jtag_gpio_pad -period 100.000 [get_ports {gpio_pad_io[0]}]

set_clock_groups -asynchronous \
    -group [get_clocks clk_pad_io] \
    -group [get_clocks jtag_gpio_pad]

set_clock_uncertainty 0.200 [get_clocks clk_pad_io]
set_clock_uncertainty 1.000 [get_clocks jtag_gpio_pad]

set_input_delay -clock [get_clocks clk_pad_io] -max 2.000 \
    [get_ports {gpio_pad_io[5] flash_miso_pad_io}]
set_input_delay -clock [get_clocks clk_pad_io] -min 0.000 \
    [get_ports {gpio_pad_io[5] flash_miso_pad_io}]
set_input_transition 0.100 \
    [get_ports {gpio_pad_io[5] flash_miso_pad_io}]

set_input_delay -clock [get_clocks jtag_gpio_pad] -max 10.000 \
    [get_ports {gpio_pad_io[1] gpio_pad_io[2]}]
set_input_delay -clock [get_clocks jtag_gpio_pad] -min 0.000 \
    [get_ports {gpio_pad_io[1] gpio_pad_io[2]}]
set_input_transition 0.100 \
    [get_ports {gpio_pad_io[1] gpio_pad_io[2]}]

set_false_path -from [get_ports {reset_n_pad_io gpio_pad_io[3]}]

set_output_delay -clock [get_clocks clk_pad_io] -max 2.000 \
    [get_ports {gpio_pad_io[*] flash_sck_pad_io flash_mosi_pad_io \
        flash_cs_n_pad_io}]
set_output_delay -clock [get_clocks clk_pad_io] -min 0.000 \
    [get_ports {gpio_pad_io[*] flash_sck_pad_io flash_mosi_pad_io \
        flash_cs_n_pad_io}]
set_output_delay -clock [get_clocks jtag_gpio_pad] -max 10.000 \
    [get_ports {gpio_pad_io[4]}]
set_output_delay -clock [get_clocks jtag_gpio_pad] -min 0.000 \
    [get_ports {gpio_pad_io[4]}]
