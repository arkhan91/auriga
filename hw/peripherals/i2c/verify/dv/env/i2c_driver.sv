class i2c_driver extends uvm_driver #(i2c_transfer);
  `uvm_component_utils(i2c_driver)

  // Virtual interface handle to the I2C DUT interface
  virtual i2c_uvm_if vif;
  // Analysis port to send completed transactions to subscribers (e.g., scoreboard)
  uvm_analysis_port #(i2c_transfer) completed_ap;
  //Register 'i2c_driver' with the UVM factory
  `uvm_component_utils(i2c_driver)    

  // Constructor
  function new(string name, uvm_component parent);
    super.new(name, parent);
  endfunction

  // Build phase: retrieve the virtual interface from the UVM configuration database
  function void build_phase(uvm_phase phase);
    super.build_phase(phase);
    if (!uvm_config_db#(virtual i2c_uvm_if)::get(this, "", "vif", vif))
      `uvm_fatal("DRV", "Virtual interface not found in configuration database")
  endfunction

    // Run phase: main stimulus loop to get transactions from the sequencer and drive them
    task run_phase(uvm_phase phase);
    i2c_transfer tr;
      forever begin
        // 1. Get the next transaction from the sequencer
        seq_item_port.get_next_item(tr);

        // 2. Drive the I2C transaction onto the DUT interface
        drive_i2c_transaction(tr);

        // 3. Send the completed transaction to subscribers via the analysis port
        completed_ap.write(tr);

        // 5. Optionally, add a small delay between transactions
        #10ns;
        // 6. Notify the sequencer that the item is done
        seq_item_port.item_done();
      end   
    endtask

  // Helper task: drive an I2C transaction onto the DUT interface
  task automatic drive_i2c_transaction(i2c_transfer tr);
    // Implement the logic to drive the I2C transaction based on tr.addr, tr.data, and tr.rw
    // This may involve setting signals on vif and waiting for appropriate handshakes
    // For example:
    @(negedge vif.clk_i);
    vif.host_i.addr = tr.addr;
    vif.host_i.data = tr.data;
    vif.host_i.rw   = tr.rw;
    vif.host_i.valid = 1'b1;

    // Wait for acknowledgment from the DUT (e.g., ready signal)
    do @(posedge vif.clk_i); while (!vif.device_o.ready);

    @(negedge vif.clk_i);
    vif.host_i.valid = 1'b0;
  endtask
  // Helper task: set default/idle values on I2C host request signals
  task automatic init_i2c();
    vif.host_i = '0;
  endtask
  // Helper task: perform an I2C write transaction
  task automatic i2c_write(input logic [6:0] address, input logic [7:0] data);
    i2c_transfer tr;
    tr.addr = address;
    tr.data = data;
    tr.rw   = 1'b0; // Write operation
    drive_i2c_transaction(tr);

  endtask
  // Helper task: perform an I2C read transaction
  task automatic i2c_read(input logic [6:0] address, output logic [7:0] data);
    i2c_transfer tr;
    tr.addr = address;
    tr.rw   = 1'b1; // Read operation
    drive_i2c_transaction(tr);
    data = tr.data; // Capture the read data
  endtask
  // Helper task: perform an I2C write followed by a read transaction
  task automatic i2c_write_read(input logic [6:0] address, input logic [7:0] write_data, output logic [7:0] read_data);
    i2c_write(address, write_data);
    i2c_read(address, read_data);
  endtask
  // Helper task: perform an I2C write transaction with a repeated start condition
  task automatic i2c_write_repeated_start(input logic [6:0] address, input logic [7:0] write_data);
    i2c_transfer tr;
    tr.addr = address;
    tr.data = write_data;
    tr.rw   = 1'b0; // Write operation
    // Set a flag or signal to indicate a repeated start condition if needed
    drive_i2c_transaction(tr);
  endtask

endclass