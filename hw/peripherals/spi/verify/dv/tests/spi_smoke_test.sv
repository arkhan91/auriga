// Top-level UVM test class ('spi_smoke_test') extending uvm_test.
// Responsible for configuring the verification environment, instantiating 'spi_env',
// controlling simulation lifetime with objections, and launching test sequences.
class spi_smoke_test extends uvm_test;

    // Verification environment instance containing the SPI agent and scoreboard
    spi_env env;

    // Register 'spi_smoke_test' with the UVM factory so run_test("spi_smoke_test")
    // can look up and construct this test by name.
    `uvm_component_utils(spi_smoke_test)

    // Standard UVM component constructor:
    //   'name'   - test instance name (typically "uvm_test_top")
    //   'parent' - parent component (typically null for the root test)
    function new(string name, uvm_component parent);
        super.new(name, parent);
    endfunction

    // Build phase (top-down): instantiate the SPI environment under this test.
    // Any test-level configuration overrides (e.g., uvm_config_db::set) would also
    // happen here before super.build_phase() or child builds finish.
    function void build_phase(uvm_phase phase);
        super.build_phase(phase);
        env = spi_env::type_id::create("env", this);
    endfunction

    // Run phase (time-consuming): start the smoke sequence and manage simulation
    // objections so UVM does not end the phase while transactions are still running.
    task run_phase(uvm_phase phase);
        spi_smoke_sequence seq;

        // Tell UVM this test is active so simulation does not exit prematurely
        phase.raise_objection(this);

        // Create and start the directed smoke sequence on the SPI agent's sequencer
        seq = spi_smoke_sequence::type_id::create("seq");
        seq.start(env.agent.sequencer);

        // Wait a few extra clock cycles after the final transaction finishes so
        // trailing monitor observations, register reads, and scoreboard checks settle
        repeat (5) @(posedge env.agent.driver.vif.clk_i);

        // Release the objection; once all raised objections are dropped, UVM moves
        // to the cleanup/check/report phases and ends the run phase.
        phase.drop_objection(this);
    endtask

endclass