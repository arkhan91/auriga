// Top-level simulation module ('spi_uvm_tb') that bridges the hardware/RTL world
// (clocks, interface wires, and DUT instances) with the UVM class-based testbench.
module spi_uvm_tb;

    // Import UVM base classes and your custom SPI UVM package (transactions,
    // agent, scoreboard, sequences, and tests). Note: `uvm_macros.svh` is already
    // included inside `spi_uvm_pkg` (or can be included here if needed).
    import uvm_pkg::*;
    import spi_uvm_pkg::*;

    // Instantiate the SystemVerilog interface connecting the TL-UL host bus,
    // SPI master signals, SPI slave signals, and clocks/resets.
    spi_uvm_if spi_if();

    // Generate 100 MHz clocks (10 ns period, toggling every 5 ns) for both the
    // main/master clock (`clk_i`) and slave clock (`s_clk`).
    always #5ns spi_if.clk_i = ~spi_if.clk_i;
    always #5ns spi_if.s_clk = ~spi_if.s_clk;

    // Instantiate the TL-UL-controlled SPI master DUT and wire its ports to `spi_if`
    spi_master_tlul master (
        .clk_i    (spi_if.clk_i),
        .arst_ni  (spi_if.arst_ni),
        .host_i   (spi_if.host_i),
        .device_o (spi_if.device_o),
        .IRQ      (spi_if.irq),
        .SCLK     (spi_if.m_sclk),
        .MOSI     (spi_if.m_mosi),
        .MISO     (spi_if.m_miso),
        .SS       (spi_if.m_ss)
    );

    // Instantiate the SPI slave DUT and wire its ports to `spi_if`
    spi_slave slave (
        .clk      (spi_if.s_clk),
        .rst_n    (spi_if.s_rst_n),
        .cen      (spi_if.s_cen),
        .sync_rst (spi_if.s_sync_rst),
        .tx_data  (spi_if.s_tx_data),
        .load_tx  (spi_if.s_load_tx),
        .rx_data  (spi_if.s_rx_data),
        .rx_valid (spi_if.s_rx_valid),
        .cpol     (spi_if.s_cpol),
        .cpha     (spi_if.s_cpha),
        .spi_clk  (spi_if.s_spi_clk),
        .spi_cs   (spi_if.s_spi_cs),
        .spi_miso (spi_if.s_spi_miso),
        .spi_mosi (spi_if.s_spi_mosi)
    );

    // Initial block to configure waveform dumping, initialize default signal levels,
    // pass the virtual interface via `uvm_config_db`, and start UVM execution.
    initial begin
        // Enable VCD waveform capture only when `+WAVE` is passed on the simulator command line
        if ($test$plusargs("WAVE")) begin
            $dumpfile("results/spi_uvm_tb.vcd");
            $dumpvars(0, spi_uvm_tb);
        end

        // Set safe idle/default values on interface signals before/during UVM startup
        spi_if.host_i         = '0;
        spi_if.host_i.d_ready = 1'b1;
        spi_if.m_miso         = 1'b0;
        spi_if.s_cen          = 1'b1;
        spi_if.s_sync_rst     = 1'b0;
        spi_if.s_tx_data      = '0;
        spi_if.s_load_tx      = 1'b0;
        spi_if.s_cpol         = 1'b0;
        spi_if.s_cpha         = 1'b0;
        spi_if.s_spi_clk      = 1'b0;
        spi_if.s_spi_cs       = 1'b1;
        spi_if.s_spi_miso     = 1'b0;

        // Share the `spi_if` interface handle with UVM components (such as `spi_driver`
        // and `spi_monitor`) so they can look it up via `uvm_config_db::get(...)`
        uvm_config_db#(virtual spi_uvm_if)::set(null, "*", "vif", spi_if);

        // Launch UVM phases and run the test selected via `+UVM_TESTNAME=<test_name>`
        // (or a default test if configured)
        run_test();
    end

endmodule