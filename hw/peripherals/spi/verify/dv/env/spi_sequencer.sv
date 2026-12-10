// Sequencer class parameterized for 'spi_transfer' transaction items.
// Acts as a traffic router/arbitrator between one or more sequences (which generate
// spi_transfer items) and the driver (which consumes items and wiggles the SPI pins).
class spi_sequencer extends uvm_sequencer #(spi_transfer);

    // Register 'spi_sequencer' with the UVM factory so it can be created via
    // type_id::create(...) and overridden if needed in tests or environments.
    `uvm_component_utils(spi_sequencer)

    // Standard UVM component constructor:
    //   'name'   - instance name (e.g., "seqr")
    //   'parent' - owning parent component (typically an instance of spi_agent)
    function new(string name, uvm_component parent);
        super.new(name, parent);
    endfunction

endclass