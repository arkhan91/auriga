`uvm_analysis_imp_decl(_expected)
`uvm_analysis_imp_decl(_actual)

class spi_scoreboard extends uvm_scoreboard;
    uvm_analysis_imp_expected #(spi_transfer, spi_scoreboard) expected_export;
    uvm_analysis_imp_actual #(spi_transfer, spi_scoreboard) actual_export;
    spi_transfer expected_q[$];
    spi_transfer actual_q[$];
    int unsigned checked_count;

    `uvm_component_utils(spi_scoreboard)

    function new(string name, uvm_component parent);
        super.new(name, parent);
        expected_export = new("expected_export", this);
        actual_export = new("actual_export", this);
    endfunction

    function void write_expected(spi_transfer tr);
        spi_transfer copy;
        $cast(copy, tr.clone());
        expected_q.push_back(copy);
        compare_queued();
    endfunction

    function void write_actual(spi_transfer tr);
        spi_transfer copy;
        $cast(copy, tr.clone());
        actual_q.push_back(copy);
        compare_queued();
    endfunction

    function void compare_queued();
        spi_transfer exp, got;
        while (expected_q.size() && actual_q.size()) begin
            exp = expected_q.pop_front();
            got = actual_q.pop_front();
            if (exp.kind != got.kind)
                `uvm_error("SPI_SCB", $sformatf("Kind mismatch expected=%0d actual=%0d", exp.kind, got.kind))
            if (exp.kind == SPI_MASTER) begin
                if (got.tx_byte !== exp.tx_byte)
                    `uvm_error("SPI_SCB", $sformatf("Master MOSI mismatch expected=%02x actual=%02x", exp.tx_byte, got.tx_byte))
                if (exp.check_rx && got.rx_byte !== exp.rx_byte)
                    `uvm_error("SPI_SCB", $sformatf("Master MISO mismatch expected=%02x actual=%02x", exp.rx_byte, got.rx_byte))
            end else if (got.tx_byte !== exp.tx_byte) begin
                `uvm_error("SPI_SCB", $sformatf("Slave MOSI mismatch expected=%02x actual=%02x", exp.tx_byte, got.tx_byte))
            end
            checked_count++;
            `uvm_info("SPI_SCB", $sformatf("Checked %s transfer TX=%02x RX=%02x", exp.kind == SPI_MASTER ? "master" : "slave", got.tx_byte, got.rx_byte), UVM_MEDIUM)
        end
    endfunction

    function void check_phase(uvm_phase phase);
        super.check_phase(phase);
        if (expected_q.size() || actual_q.size())
            `uvm_error("SPI_SCB", $sformatf("Unmatched transfers expected=%0d actual=%0d", expected_q.size(), actual_q.size()))
        if (checked_count == 0)
            `uvm_error("SPI_SCB", "No SPI transfers were checked")
    endfunction
endclass
