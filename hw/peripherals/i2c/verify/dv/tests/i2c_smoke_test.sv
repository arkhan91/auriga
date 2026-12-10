class i2c_smoke_test extends uvm_test;
  `uvm_component_utils(i2c_smoke_test)

  // Environment instance
  i2c_env env;

  // Constructor
  function new(string name, uvm_component parent);
    super.new(name, parent);
  endfunction

  // Build phase: create the environment
  function void build_phase(uvm_phase phase);
    super.build_phase(phase);

    // Create the I2C environment
    env = i2c_env::type_id::create("env", this);
  endfunction

  // Run phase: start the test sequence
  task run_phase(uvm_phase phase);
    super.run_phase(phase);

    // Start the I2C smoke test sequence
    i2c_transfer transfer;
    transfer = i2c_transfer::type_id::create("transfer");
    transfer.addr = 7'h50; // Example I2C address
    transfer.data = 8'hA5; // Example data to write
    transfer.rw = 0;       // Write operation

    env.agent.sequencer.start(transfer);
  endtask

  endclass