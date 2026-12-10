package spi_uvm_pkg;
    import uvm_pkg::*;
    `include "uvm_macros.svh"
    import tlul_pkg::*;

    `include "agents/spi_transfer.sv"
    `include "agents/spi_sequencer.sv"
    `include "agents/spi_driver.sv"
    `include "agents/spi_monitor.sv"
    `include "scoreboards/spi_scoreboard.sv"
    `include "agents/spi_agent.sv"
    `include "env/spi_env.sv"
    `include "sequences/spi_smoke_sequence.sv"
    `include "tests/spi_smoke_test.sv"
endpackage
