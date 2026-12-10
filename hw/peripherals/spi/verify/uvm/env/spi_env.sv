class spi_env extends uvm_env;
    spi_agent agent;
    spi_scoreboard scoreboard;

    `uvm_component_utils(spi_env)

    function new(string name, uvm_component parent);
        super.new(name, parent);
    endfunction

    function void build_phase(uvm_phase phase);
        super.build_phase(phase);
        agent = spi_agent::type_id::create("agent", this);
        scoreboard = spi_scoreboard::type_id::create("scoreboard", this);
    endfunction

    function void connect_phase(uvm_phase phase);
        super.connect_phase(phase);
        agent.driver.expected_ap.connect(scoreboard.expected_export);
        agent.monitor.actual_ap.connect(scoreboard.actual_export);
    endfunction
endclass
