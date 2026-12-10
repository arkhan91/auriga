// Declare distinct analysis implementation classes so `spi_scoreboard` can have
// separate `write_expected` and `write_actual` callbacks without method-name clashes.
`uvm_analysis_imp_decl(_expected)
`uvm_analysis_imp_decl(_actual)

// Scoreboard class that checks actual monitored SPI transfers against expected
// transfers pushed from the driver (or a reference model/predictor).
class spi_scoreboard extends uvm_scoreboard;

    // Analysis import ports connected to:
    //   expected_export <- driver's expected_ap (transactions sent for driving)
    //   actual_export   <- monitor's actual_ap (transactions observed on pins)
    uvm_analysis_imp_expected #(spi_transfer, spi_scoreboard) expected_export;
    uvm_analysis_imp_actual   #(spi_transfer, spi_scoreboard) actual_export;

    // Queues buffering expected and actual transfers until both sides have at least
    // one item available to compare in arrival order.
    spi_transfer expected_q[$];
    spi_transfer actual_q[$];

    // Counter tracking how many SPI transfers have been compared
    int unsigned checked_count;

    // Register 'spi_scoreboard' with the UVM factory
    `uvm_component_utils(spi_scoreboard)

    // Constructor: creates base component and instantiates both analysis import ports
    function new(string name, uvm_component parent);
        super.new(name, parent);
        expected_export = new("expected_export", this);
        actual_export   = new("actual_export", this);
    endfunction

    // Called automatically whenever a connected port writes to `expected_export`.
    // Clones 'tr' so later modifications to the original object cannot corrupt the queue.
    function void write_expected(spi_transfer tr);
        spi_transfer copy;
        $cast(copy, tr.clone());
        expected_q.push_back(copy);
        compare_queued();
    endfunction

    // Called automatically whenever a connected port writes to `actual_export`.
    // Clones 'tr' and attempts to match/compare against queued expected transfers.
    function void write_actual(spi_transfer tr);
        spi_transfer copy;
        $cast(copy, tr.clone());
        actual_q.push_back(copy);
        compare_queued();
    endfunction

    // Pops matching pairs from `expected_q` and `actual_q` whenever both queues
    // are non-empty and checks protocol role, TX byte, and (when enabled) RX byte.
    function void compare_queued();
        spi_transfer exp, got;
        while (expected_q.size() && actual_q.size()) begin
            exp = expected_q.pop_front();
            got = actual_q.pop_front();

            // Verify transfer kind (SPI_MASTER vs. SPI_SLAVE) matches
            if (exp.kind != got.kind)
                `uvm_error("SPI_SCB", $sformatf("Kind mismatch expected=%0d actual=%0d", exp.kind, got.kind))

            if (exp.kind == SPI_MASTER) begin
                // Check transmitted master byte (MOSI)
                if (got.tx_byte !== exp.tx_byte)
                    `uvm_error("SPI_SCB", $sformatf("Master MOSI mismatch expected=%02x actual=%02x", exp.tx_byte, got.tx_byte))

                // Check received master byte (MISO) only when `check_rx` is asserted
                if (exp.check_rx && got.rx_byte !== exp.rx_byte)
                    `uvm_error("SPI_SCB", $sformatf("Master MISO mismatch expected=%02x actual=%02x", exp.rx_byte, got.rx_byte))
            end else if (got.tx_byte !== exp.tx_byte) begin
                // For slave transfers, verify observed slave TX/MOSI byte matches expected
                `uvm_error("SPI_SCB", $sformatf("Slave MOSI mismatch expected=%02x actual=%02x", exp.tx_byte, got.tx_byte))
            end

            checked_count++;
            `uvm_info("SPI_SCB", $sformatf("Checked %s transfer TX=%02x RX=%02x",
                      exp.kind == SPI_MASTER ? "master" : "slave", got.tx_byte, got.rx_byte), UVM_MEDIUM)
        end
    endfunction

    // Runs near the end of simulation to catch leftover unmatched items or a test
    // that finished without checking any transfers at all.
    function void check_phase(uvm_phase phase);
        super.check_phase(phase);
        if (expected_q.size() || actual_q.size())
            `uvm_error("SPI_SCB", $sformatf("Unmatched transfers expected=%0d actual=%0d",
                       expected_q.size(), actual_q.size()))
        if (checked_count == 0)
            `uvm_error("SPI_SCB", "No SPI transfers were checked")
    endfunction

endclass