module i2c_uvm_tb;
  import uvm_pkg::*;
  `include "uvm_macros.svh"

  // Clock and reset signals
  bit clk_i;
  bit arst_ni;

  // Instantiate the I2C interface
  i2c_uvm_if i2c_if(clk_i, arst_ni);

  // Clock generation
  initial begin
    clk_i = 0;
    forever #5 clk_i = ~clk_i; // 100 MHz clock
  end

  // Reset generation
  initial begin
    arst_ni = 0;
    #20;
    arst_ni = 1; // Deassert reset after some time
  end

  // UVM testbench instantiation
  initial begin
    run_test("i2c_test");
  end
  // set default/idle values on interface signals before/during UVM startup
  initial begin 
    i2c_if.scl = 1'b1;
    i2c_if.sda = 1'b1;
    i2c_if.s_scl = 1'b1;
    i2c_if.s_sda = 1'b1;
  end   
endmodule