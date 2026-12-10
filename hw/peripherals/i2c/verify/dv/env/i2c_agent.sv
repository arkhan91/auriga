class i2c_agent extends uvm_agent;
  `uvm_component_utils(i2c_agent)

  // Virtual interface for the I2C DUT
  virtual i2c_uvm_if vif;

  // Sequencer and driver instances
  i2c_sequencer sequencer;
  i2c_driver    driver;

  // Constructor
  function new(string name, uvm_component parent);
    super.new(name, parent);
  endfunction

  // Build phase: create sequencer and driver, and get the virtual interface
  function void build_phase(uvm_phase phase);
    super.build_phase(phase);

    // Create the sequencer and driver
    sequencer = i2c_sequencer::type_id::create("sequencer", this);
    driver    = i2c_driver::type_id::create("driver", this);

    // Get the virtual interface from the configuration database
    if (!uvm_config_db#(virtual i2c_uvm_if)::get(this, "", "vif", vif)) begin
      `uvm_fatal("NOVIF", "Virtual interface not found in configuration database")
    end
  endfunction

  // Connect phase: connect the driver to the sequencer
  function void connect_phase(uvm_phase phase);
    super.connect_phase(phase);
    driver.seq_item_port.connect(sequencer.seq_item_export);
  endfunction
  // Run phase: start the driver and sequencer
  task run_phase(uvm_phase phase); 
    super.run_phase(phase);
    // The driver and sequencer will run automatically once connected 
 endtask
 endclass