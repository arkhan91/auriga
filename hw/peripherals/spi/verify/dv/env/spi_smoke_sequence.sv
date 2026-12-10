// Smoke sequence extending uvm_sequence parameterized for 'spi_transfer'.
// Sends a small, ordered set of directed transactions (one slave transfer and
// two master transfers) to verify basic connectivity and data flow early in bring-up.
class spi_smoke_sequence extends uvm_sequence #(spi_transfer);

    // Register 'spi_smoke_sequence' with the UVM factory so it can be created via
    // type_id::create(...) and overridden in tests if needed.
    `uvm_object_utils(spi_smoke_sequence)

    // Standard UVM object constructor
    function new(string name = "spi_smoke_sequence");
        super.new(name);
    endfunction

    // Main stimulus task executed when the sequence is started on a sequencer
    // (e.g., seq.start(env.agent.sequencer)).
    task body();
        spi_transfer tr;

        // 1. First transaction: SPI_SLAVE transfer sending 8'hA6; RX checking disabled
        tr = spi_transfer::type_id::create("slave_tx");
        start_item(tr);                    // Wait for driver/sequencer readiness
        tr.kind     = SPI_SLAVE;             // Select slave driving branch in driver
        tr.tx_byte  = 8'hA6;                 // Data byte driven by slave stimulus
        tr.check_rx = 1'b0;                  // Scoreboard will not check rx_byte here
        finish_item(tr);                   // Hand off item to driver and wait until done

        // 2. Second transaction: first SPI_MASTER transfer with baud_div = 2 and RX check on
        tr = spi_transfer::type_id::create("master_transfer");
        start_item(tr);
        tr.kind     = SPI_MASTER;            // Select master TL-UL + SPI transfer branch
        tr.tx_byte  = 8'h96;                 // Master transmitted byte (MOSI)
        tr.rx_byte  = 8'h3C;                 // Expected/driven MISO receive byte
        tr.baud_div = 16'd2;                 // Clock divider setting written to register 0x14
        tr.check_rx = 1'b1;                  // Enable scoreboard check on rx_byte
        finish_item(tr);

        // 3. Third transaction: second SPI_MASTER transfer with faster baud_div = 1 and RX check on
        tr = spi_transfer::type_id::create("master_transfer_second");
        start_item(tr);
        tr.kind     = SPI_MASTER;
        tr.tx_byte  = 8'h5A;
        tr.rx_byte  = 8'hC3;
        tr.baud_div = 16'd1;
        tr.check_rx = 1'b1;
        finish_item(tr);
    endtask

endclass