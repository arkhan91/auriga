typedef enum bit {SPI_MASTER, SPI_SLAVE} spi_kind_e;

class spi_transfer extends uvm_sequence_item;
    rand spi_kind_e kind;
    rand bit [7:0] tx_byte;
    rand bit [7:0] rx_byte;
    rand bit [15:0] baud_div;
    bit check_rx;
    bit observed;

    `uvm_object_utils_begin(spi_transfer)
        `uvm_field_enum(spi_kind_e, kind, UVM_DEFAULT)
        `uvm_field_int(tx_byte, UVM_DEFAULT)
        `uvm_field_int(rx_byte, UVM_DEFAULT)
        `uvm_field_int(baud_div, UVM_DEFAULT)
        `uvm_field_int(check_rx, UVM_DEFAULT)
        `uvm_field_int(observed, UVM_DEFAULT)
    `uvm_object_utils_end

    function new(string name = "spi_transfer");
        super.new(name);
        baud_div = 16'd2;
    endfunction
endclass
