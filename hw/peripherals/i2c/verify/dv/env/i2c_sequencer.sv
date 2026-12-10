class i2c_sequencer extends uvm_sequencer #(i2c_transfer);
  `uvm_component_utils(i2c_sequencer)

  // Constructor
  function new(string name, uvm_component parent);
    super.new(name, parent);
  endfunction

endclass