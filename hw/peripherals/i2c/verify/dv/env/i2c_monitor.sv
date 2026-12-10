class i2c_monitor extends uvm_monitor;
  `uvm_component_utils(i2c_monitor)

  // Virtual interface handle
  virtual i2c_uvm_if vif;

  // Analysis port to send observed transactions to subscribers
  uvm_analysis_port #(i2c_transfer) analysis_port;

  // Constructor
  function new(string name, uvm_component parent);
    super.new(name, parent);
    analysis_port = new("analysis_port", this);
  endfunction

  // Build phase: get the virtual interface from the configuration database
  function void build_phase(uvm_phase phase);
    super.build_phase(phase);
    if (!uvm_config_db#(virtual i2c_uvm_if)::get(this, "", "vif", vif)) begin
      `uvm_fatal("NOVIF", "Virtual interface must be set for: " + get_full_name())
    end
  endfunction

  // Run phase: monitor the I2C signals and create transactions
  task run_phase(uvm_phase phase);
    i2c_transfer tr;
    forever begin
      // Wait for a start condition on the I2C bus
      @(posedge vif.sda && vif.scl); // Start condition detected

      // Create a new transaction item
      tr = i2c_transfer::type_id::create("tr", this);

      // Capture the address and read/write bit from the bus
      tr.addr = capture_address();
      tr.rw   = capture_rw_bit();

      // Capture data bytes based on the read/write operation
      if (tr.rw == 1'b0) begin
        tr.data = capture_write_data();
      end else begin
        tr.data = capture_read_data();
      end

      // Send the transaction to subscribers via the analysis port
      analysis_port.write(tr);

      // Wait for a stop condition before continuing to monitor
      @(negedge vif.sda && vif.scl); // Stop condition detected
    end
  endtask
  endclass