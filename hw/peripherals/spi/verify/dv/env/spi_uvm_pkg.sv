// Package encapsulating all UVM verification classes, sequences, and tests for the SPI design.
// Grouping files into a package avoids global namespace collisions and keeps compilation clean.
package spi_uvm_pkg;

    // Import standard UVM base classes (uvm_component, uvm_object, uvm_sequence, etc.)
    import uvm_pkg::*;
    // Include UVM convenience macros (`uvm_component_utils, `uvm_object_utils, `uvm_info, etc.)
    `include "uvm_macros.svh"
    // Import TileLink-Uncached-Lightweight (TL-UL) types/constants if register/bus transactions use them
    import tlul_pkg::*;
    // Define common testbench types, constants, and utility functions (e.g., clocking, reset, and wait helpers)
    // Defines whether a transaction represents SPI master or SPI slave behavior/role.
    // Using a typed enum makes sequences and logs much clearer than raw 0/1 bits.
    typedef enum bit {SPI_MASTER, SPI_SLAVE} spi_kind_e;

    // --- Agent Layer (ordered so each class is defined before anything that references it) ---
    // 1. Transaction/sequence item: defines the SPI transfer fields and randomization constraints
    `include "env/spi_transfer.sv"
    // 2. Sequencer: arbitrates and routes spi_transfer items from sequences to the driver
    `include "env/spi_sequencer.sv"
    // 3. Driver: pulls spi_transfer items from the sequencer and drives SPI pins via virtual interface
    `include "env/spi_driver.sv"
    // 4. Monitor: passively samples SPI pins and broadcasts observed transfers via an analysis port
    `include "env/spi_monitor.sv"

    // --- Checking Layer ---
    // 5. Scoreboard: receives monitored transfers (and/or expected data) and checks correctness
    `include "env/spi_scoreboard.sv"

    // 6. Agent: encapsulates sequencer, driver, and monitor (configurable as active or passive)
    `include "env/spi_agent.sv"

    // --- Environment Layer ---
    // 7. Environment: instantiates agents, scoreboard (and coverage if added) and wires TLM ports
    `include "env/spi_env.sv"

    // --- Stimulus & Test Layer ---
    // 8. Smoke sequence: generates initial directed/basic SPI transfers to verify basic connectivity
    `include "env/spi_smoke_sequence.sv"
    // 9. Smoke test: configures the environment, builds spi_env, and starts spi_smoke_sequence
    `include "tests/spi_smoke_test.sv"

endpackage