// SystemVerilog interface grouping the TL-UL bus signals, SPI master/slave signals,
// clocks, resets, and clocking block so UVM components (via a virtual interface)
// can drive and sample hardware signals cleanly.
interface spi_uvm_if;

    // Import TileLink-Uncached-Lightweight (TL-UL) struct/type definitions (tl_h2d_t, tl_d2h_t)
    import tlul_pkg::*;

    // --- Main / Master Clock & Reset (TL-UL & SPI Master Domain) ---
    logic clk_i   = 1'b0;   // Main system/bus clock (initialized to 0)
    logic arst_ni = 1'b0;   // Active-low asynchronous reset (initialized to 0/asserted)

    // --- TL-UL Host-to-Device (Master -> Peripheral) and Device-to-Host (Response) ---
    tl_h2d_t host_i;        // TL-UL request channel signals driven toward the DUT
    tl_d2h_t device_o;      // TL-UL response channel signals driven back from the DUT

    // --- SPI Master & Interrupt Signals ---
    logic irq;              // Interrupt request output from the SPI controller
    logic m_sclk;           // SPI master serial clock output
    logic m_mosi;           // SPI master data out (Master Out, Slave In)
    logic m_miso;           // SPI master data in (Master In, Slave Out)
    logic m_ss;             // SPI master slave-select / chip-select output

    // --- SPI Slave Domain Signals ---
    logic       s_clk      = 1'b0; // SPI slave internal/reference clock
    logic       s_rst_n    = 1'b1; // Active-low slave reset (initialized to 1/deasserted)
    logic       s_cen;             // Slave clock-enable
    logic       s_sync_rst;        // Slave synchronous reset
    logic [7:0] s_tx_data;         // 8-bit parallel transmit data loaded into slave
    logic       s_load_tx;         // Strobe/control signal to load s_tx_data
    logic [7:0] s_rx_data;         // 8-bit parallel receive data shifted in by slave
    logic       s_rx_valid;        // Valid indicator when s_rx_data is ready
    logic       s_cpol;            // SPI clock polarity configuration
    logic       s_cpha;            // SPI clock phase configuration
    logic       s_spi_clk;         // External SPI clock seen by slave
    logic       s_spi_cs;          // External SPI chip-select seen by slave
    logic       s_spi_miso;        // Slave serial data output (to master MISO)
    logic       s_spi_mosi;        // Slave serial data input (from master MOSI)

    // Separate slave TileLink endpoint used by the unified slave DUT in this bench.
    tl_h2d_t slv_host_i;
    tl_d2h_t slv_device_o;

    // Clocking block synchronized to negedge of clk_i to help avoid race conditions
    // between synchronous testbench stimulus/sampling and posedge-triggered RTL.
    clocking cb @(negedge clk_i);
        // Signals driven by the testbench (outputs from clocking block perspective)
        output arst_ni, host_i, m_miso;
        // Signals sampled by the testbench (inputs to clocking block perspective)
        input  device_o, irq, m_sclk, m_mosi, m_ss;
    endclocking

endinterface