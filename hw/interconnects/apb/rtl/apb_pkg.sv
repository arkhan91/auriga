// **************************************************************************************
// Package: apb_pkg
// Description:
//     This package defines the parameters and address ranges for the APB bus system.
//     Users can configure the address ranges for each slave and set bus attributes
//     such as address and data widths.
// **************************************************************************************

package apb_pkg;

// Configurable parameters for the APB Bus
parameter int unsigned ADDR_WIDTH = 32;   // Address width
parameter int unsigned DATA_WIDTH = 32;   // Data width
parameter int unsigned NUM_SLAVES = 4;    // Number of slave interfaces

// Address ranges for slaves (each slave has a pair of {LOW, HIGH} addresses)
// Example for NUM_SLAVES = 4:
// Slave 0: 0x00000000 - 0x0000FFFF
// Slave 1: 0x00010000 - 0x0001FFFF
// Slave 2: 0x00020000 - 0x0002FFFF
// Slave 3: 0x00030000 - 0x0003FFFF
typedef struct {
    logic [ADDR_WIDTH-1:0] addr_low;
    logic [ADDR_WIDTH-1:0] addr_high;
} slave_addr_t;

// Define address ranges for each slave
slave_addr_t SLAVE_ADDR_RANGES [NUM_SLAVES] = '{
    '{32'h00000000, 32'h0000FFFF},  // Slave 0
    '{32'h00010000, 32'h0001FFFF},  // Slave 1
    '{32'h00020000, 32'h0002FFFF},  // Slave 2
    '{32'h00030000, 32'h0003FFFF}   // Slave 3
};

// Bus attributes
typedef struct {
    logic [ADDR_WIDTH-1:0] base_addr;
    logic [ADDR_WIDTH-1:0] high_addr;
    logic                  enable;
} bus_attr_t;

// Example bus attributes (can be expanded as needed)
bus_attr_t BUS_ATTRIBUTES = '{32'h00000000, 32'hFFFFFFFF, 1'b1};

endpackage : apb_pkg
