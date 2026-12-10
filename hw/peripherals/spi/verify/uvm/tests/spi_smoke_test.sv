class spi_smoke_test extends uvm_test;
    spi_env env;
    `uvm_component_utils(spi_smoke_test)

    function new(string name, uvm_component parent);
        super.new(name, parent);
    endfunction

    function void build_phase(uvm_phase phase);
        super.build_phase(phase);
        env = spi_env::type_id::create("env", this);
    endfunction

    task run_phase(uvm_phase phase);
        spi_smoke_sequence seq;
        phase.raise_objection(this);
        seq = spi_smoke_sequence::type_id::create("seq");
        seq.start(env.agent.sequencer);
        repeat (5) @(posedge env.agent.driver.vif.clk_i);
        phase.drop_objection(this);
    endtask
endclass
