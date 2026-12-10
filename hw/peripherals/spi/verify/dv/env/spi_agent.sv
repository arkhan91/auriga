// Agent class encapsulating the SPI sequencer, driver, and monitor into a single
// reusable verification component for the SPI interface.
class spi_agent extends uvm_agent;

    // Sub-components of the SPI agent:
    //   sequencer - routes spi_transfer items from sequences to the driver
    //   driver    - pulls items from the sequencer and drives DUT/interface signals
    //   monitor   - passively observes SPI pin activity and broadcasts transfers
    spi_sequencer sequencer;
    spi_driver    driver;
    spi_monitor   monitor;

    // Register 'spi_agent' with the UVM factory so it can be created via
    // type_id::create(...) and configured/overridden at higher levels (env/test).
    `uvm_component_utils(spi_agent)

    // Standard UVM component constructor:
    //   'name'   - instance name (e.g., "agent" or "spi_agt")
    //   'parent' - owning parent component (typically an instance of spi_env)
    function new(string name, uvm_component parent);
        super.new(name, parent);
    endfunction

    // Build phase (runs top-down): instantiate sequencer, driver, and monitor.
    // Note: if you later want passive mode support (e.g., monitor-only at top level),
    // you can check 'is_active == UVM_ACTIVE' before creating sequencer and driver.
    function void build_phase(uvm_phase phase);
        super.build_phase(phase);
        sequencer = spi_sequencer::type_id::create("sequencer", this);
        driver    = spi_driver::type_id::create("driver", this);
        monitor   = spi_monitor::type_id::create("monitor", this);
    endfunction

    // Connect phase (runs bottom-up): wire the driver's TLM request port
    // (seq_item_port) to the sequencer's export (seq_item_export).
    // Note: monitor.actual_ap and driver.expected_ap are typically connected up in
    // spi_env::connect_phase() to the scoreboard/subscribers.
    function void connect_phase(uvm_phase phase);
        super.connect_phase(phase);
        driver.seq_item_port.connect(sequencer.seq_item_export);
    endfunction

endclass