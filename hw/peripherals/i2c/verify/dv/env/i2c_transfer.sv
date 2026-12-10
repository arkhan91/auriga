class i2c_transfer extends uvm_sequence_item;
  `uvm_object_utils(i2c_transfer)

  // Transaction fields
  rand bit [6:0] addr; // 7-bit I2C address
  rand bit [7:0] data; // Data byte to write or read
  rand bit rw;         // Read/Write flag: 0 for write, 1 for read

  // Constructor
  function new(string name = "i2c_transfer");
    super.new(name);
  endfunction

  // Display method for debugging
  function void display();
    $display("I2C Transfer - Addr: %h, Data: %h, R/W: %b", addr, data, rw);
  endfunction

endclass