// Monitor class for passively observing SPI pin activity on 'spi_uvm_if'.
// Extends uvm_component directly (rather than uvm_monitor, which is a thin subclass
// of uvm_component in UVM) and broadcasts observed transfers via an analysis port.
class spi_monitor extends uvm_component;

    // Virtual interface handle used to passively sample signals (never drives DUT pins)
    virtual spi_uvm_if vif;

    // Analysis port broadcasting observed 'spi_transfer' transactions to subscribers
    // (such as a scoreboard or functional coverage collector)
    uvm_analysis_port #(spi_transfer) actual_ap;

    // Register 'spi_monitor' with the UVM factory
    `uvm_component_utils(spi_monitor)

    // Constructor: sets up the component hierarchy and instantiates the analysis port
    function new(string name, uvm_component parent);
        super.new(name, parent);
        actual_ap = new("actual_ap", this);
    endfunction

    // Build phase: fetch the virtual interface handle placed in uvm_config_db
    function void build_phase(uvm_phase phase);
        super.build_phase(phase);
        if (!uvm_config_db#(virtual spi_uvm_if)::get(this, "", "vif", vif))
            `uvm_fatal("SPI_MON", "spi_uvm_if was not configured")
    endfunction

    // Run phase: run master and slave SPI bus monitors concurrently in parallel
    task run_phase(uvm_phase phase);
        fork
            monitor_master();
            monitor_slave();
        join
    endtask

    // Passively monitors an 8-bit master SPI frame bounded by active-low chip select (m_ss)
    task automatic monitor_master();
        spi_transfer tr;
        bit [7:0] tx, rx;

        forever begin
            // Wait for start of transfer when master chip select asserts low
            @(negedge vif.m_ss);
            tx = '0;
            rx = '0;

            // Sample 8 bits (MSB first: index 7 down to 0) on rising edge of m_sclk
            for (int i = 0; i < 8; i++) begin
                @(posedge vif.m_sclk);
                // Small 1 ps delay lets NBA/clock edge updates settle before sampling
                #1ps;
                tx[7-i] = vif.m_mosi;
                rx[7-i] = vif.m_miso;
            end

            // Wait for end of transfer when chip select returns high
            @(posedge vif.m_ss);

            // Package observed data into a transaction and publish to connected components
            tr = spi_transfer::type_id::create("master_observation");
            tr.kind     = SPI_MASTER;
            tr.tx_byte  = tx;
            tr.rx_byte  = rx;
            tr.observed = 1'b1;
            actual_ap.write(tr);
        end
    endtask

    // Passively monitors a slave-side 8-bit frame after s_spi_cs asserts and s_load_tx triggers
    task automatic monitor_slave();
        spi_transfer tr;
        bit [7:0] tx;

        forever begin
            // Wait for slave chip select active-low, then wait for TX load strobe
            @(negedge vif.s_spi_cs);
            wait (vif.s_load_tx == 1'b1);

            // Sample MSB (bit 7) on the first rising edge of s_spi_clk
            @(posedge vif.s_spi_clk);
            #1ps;
            tx = '0;
            tx[7] = vif.s_spi_mosi;

            // Sample remaining 7 bits (bits 6 down to 0) on subsequent rising edges
            for (int i = 1; i < 8; i++) begin
                @(posedge vif.s_spi_clk);
                #1ps;
                tx[7-i] = vif.s_spi_mosi;
            end

            // Wait for slave chip select deassertion at frame completion
            @(posedge vif.s_spi_cs);

            // Create and broadcast the observed slave transaction
            tr = spi_transfer::type_id::create("slave_observation");
            tr.kind     = SPI_SLAVE;
            tr.tx_byte  = tx;
            tr.observed = 1'b1;
            actual_ap.write(tr);
        end
    endtask

endclass