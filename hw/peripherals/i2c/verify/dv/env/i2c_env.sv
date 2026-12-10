class i2c_env extends uvm_env;
  `uvm_component_utils(i2c_env)

  // Agent instance
  i2c_agent agent;

  // Constructor
  function new(string name, uvm_component parent);
    super.new(name, parent);
  endfunction

  // Build phase: create the agent
  function void build_phase(uvm_phase phase);
    super.build_phase(phase);

    // Create the I2C agent
    agent = i2c_agent::type_id::create("agent", this);
  endfunction

  // Connect phase: connect the agent's driver to the sequencer
  function void connect_phase(uvm_phase phase);
    super.connect_phase(phase);
    agent.driver.seq_item_port.connect(agent.sequencer.seq_item_export);
  endfunction
endclass