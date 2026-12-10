// Transaction (sequence item) representing a single 8-bit SPI transfer packet.
// Extends uvm_sequence_item so it can be generated in sequences, routed through a
// sequencer, driven by a driver, sampled by a monitor, and checked in a scoreboard.
class spi_transfer extends uvm_sequence_item;

    // 'rand' allows randomization of role (master/slave), transmit byte, receive byte,
    // and clock divider when sequences call tx.randomize() (or with constraints).
    rand spi_kind_e  kind;      // Direction/role of this transfer (SPI_MASTER or SPI_SLAVE)
    rand bit [7:0]   tx_byte;   // 8-bit data byte to transmit (e.g., shifted out on MOSI/SDO)
    rand bit [7:0]   rx_byte;   // 8-bit data byte received/expected (e.g., sampled on MISO/SDI)
    rand bit [15:0]  baud_div;  // Clock divider value controlling SPI clock speed/timing

    // Non-'rand' status/control fields typically set or updated by testbench logic
    // rather than randomized directly as stimulus inputs:
    bit check_rx;               // Flag indicating whether the scoreboard should check rx_byte
    bit observed;               // Flag set by monitor/scoreboard when transfer has been seen

    // Register 'spi_transfer' and all its fields with the UVM factory and field automation system.
    // `UVM_DEFAULT` enables built-in copy(), clone(), compare(), print(), and pack()/unpack()
    // support for each registered field.
    `uvm_object_utils_begin(spi_transfer)
        `uvm_field_enum(spi_kind_e, kind,     UVM_DEFAULT)
        `uvm_field_int(tx_byte,              UVM_DEFAULT)
        `uvm_field_int(rx_byte,              UVM_DEFAULT)
        `uvm_field_int(baud_div,             UVM_DEFAULT)
        `uvm_field_int(check_rx,             UVM_DEFAULT)
        `uvm_field_int(observed,             UVM_DEFAULT)
    `uvm_object_utils_end

    // Constructor required by uvm_object; 'name' identifies this specific transaction instance.
    function new(string name = "spi_transfer");
        super.new(name);
        // Default clock divider when a transfer is constructed (can be overridden by
        // randomization or explicit assignment in a sequence).
        baud_div = 16'd2;
    endfunction

endclass