// Environment class ('spi_env') that acts as the container/wiring hub for the SPI
// verification bench. In a larger block- or top-level testbench, this is where you
// also group multiple agents, a reference predictor, and functional coverage collectors.
class spi_env extends uvm_env;

    // Reusable SPI agent containing sequencer, driver, and monitor
    spi_agent      agent;

    // Scoreboard that compares expected transfers against actual monitored transfers
    spi_scoreboard scoreboard;

    // Register 'spi_env' with the UVM factory so it can be created via
    // type_id::create(...) and configured/overridden by tests
    `uvm_component_utils(spi_env)

    // Standard UVM component constructor:
    //   'name'   - instance name (e.g., "env")
    //   'parent' - owning parent component (typically a uvm_test instance)
    function new(string name, uvm_component parent);
        super.new(name, parent);
    endfunction

    // Build phase (top-down): instantiate the agent and scoreboard
    function void build_phase(uvm_phase phase);
        super.build_phase(phase);
        agent      = spi_agent::type_id::create("agent", this);
        scoreboard = spi_scoreboard::type_id::create("scoreboard", this);
    endfunction

    // Connect phase (bottom-up): link TLM/analysis ports between child components.
    // 1. Expected transactions from driver -> scoreboard's expected_export
    // 2. Actual observed transactions from monitor -> scoreboard's actual_export
    function void connect_phase(uvm_phase phase);
        super.connect_phase(phase);
        agent.driver.expected_ap.connect(scoreboard.expected_export);
        agent.monitor.actual_ap.connect(scoreboard.actual_export);
    endfunction

endclass