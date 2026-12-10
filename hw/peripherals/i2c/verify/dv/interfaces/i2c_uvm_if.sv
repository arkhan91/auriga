interface i2c_uvm_if (input bit clk_i, input bit arst_ni);
  // I2C master signals
  logic scl;
  logic sda;

  // I2C slave signals
  logic s_scl;
  logic s_sda;

  // Clocking block for driving and sampling I2C signals
  clocking cb @(posedge clk_i);
    default input #1ns output #1ns;
    output scl, sda;
    input s_scl, s_sda;
  endclocking

  // Task to generate a start condition on the I2C bus
  task start_condition();
    @(cb);
    sda <= 1'b1;
    scl <= 1'b1;
    @(cb);
    sda <= 1'b0; // SDA goes low while SCL is high
    @(cb);
    scl <= 1'b0; // SCL goes low to start the transaction
  endtask

  // Task to generate a stop condition on the I2C bus
  task stop_condition();
    @(cb);
    sda <= 1'b0;
    scl <= 1'b1; // SCL goes high first
    @(cb);
    sda <= 1'b1; // SDA goes high while SCL is high
  endtask

  endinterface