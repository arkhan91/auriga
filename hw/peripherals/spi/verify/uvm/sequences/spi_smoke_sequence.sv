class spi_smoke_sequence extends uvm_sequence #(spi_transfer);
    `uvm_object_utils(spi_smoke_sequence)
    function new(string name = "spi_smoke_sequence");
        super.new(name);
    endfunction

    task body();
        spi_transfer tr;
        tr = spi_transfer::type_id::create("slave_tx");
        start_item(tr);
        tr.kind = SPI_SLAVE;
        tr.tx_byte = 8'hA6;
        tr.check_rx = 1'b0;
        finish_item(tr);

        tr = spi_transfer::type_id::create("master_transfer");
        start_item(tr);
        tr.kind = SPI_MASTER;
        tr.tx_byte = 8'h96;
        tr.rx_byte = 8'h3C;
        tr.baud_div = 16'd2;
        tr.check_rx = 1'b1;
        finish_item(tr);

        tr = spi_transfer::type_id::create("master_transfer_second");
        start_item(tr);
        tr.kind = SPI_MASTER;
        tr.tx_byte = 8'h5A;
        tr.rx_byte = 8'hC3;
        tr.baud_div = 16'd1;
        tr.check_rx = 1'b1;
        finish_item(tr);
    endtask
endclass
