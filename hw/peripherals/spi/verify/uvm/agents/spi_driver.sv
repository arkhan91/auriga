class spi_driver extends uvm_driver #(spi_transfer);
    virtual spi_uvm_if vif;
    uvm_analysis_port #(spi_transfer) expected_ap;

    `uvm_component_utils(spi_driver)

    function new(string name, uvm_component parent);
        super.new(name, parent);
        expected_ap = new("expected_ap", this);
    endfunction

    function void build_phase(uvm_phase phase);
        super.build_phase(phase);
        if (!uvm_config_db#(virtual spi_uvm_if)::get(this, "", "vif", vif))
            `uvm_fatal("SPI_DRV", "spi_uvm_if was not configured")
    endfunction

    task run_phase(uvm_phase phase);
        spi_transfer req;
        forever begin
            seq_item_port.get_next_item(req);
            expected_ap.write(req);
            if (req.kind == SPI_SLAVE)
                drive_slave(req);
            else
                drive_master(req);
            seq_item_port.item_done();
        end
    endtask

    task automatic init_tlul();
        vif.host_i = '0;
        vif.host_i.d_ready = 1'b1;
    endtask

    task automatic tl_write(input logic [7:0] address, input logic [31:0] data,
                            input logic [3:0] mask = 4'hf);
        @(negedge vif.clk_i);
        vif.host_i.a.opcode = (mask == 4'hf) ? tlul_pkg::TL_A_PUT_FULL : tlul_pkg::TL_A_PUT_PARTIAL;
        vif.host_i.a.size = 2'd2;
        vif.host_i.a.address = {24'b0, address};
        vif.host_i.a.data = data;
        vif.host_i.a.mask = mask;
        vif.host_i.a.corrupt = 1'b0;
        vif.host_i.a_valid = 1'b1;
        do @(posedge vif.clk_i); while (!vif.device_o.a_ready);
        @(negedge vif.clk_i);
        vif.host_i.a_valid = 1'b0;
        do @(posedge vif.clk_i); while (!vif.device_o.d_valid);
        if (vif.device_o.d.denied)
            `uvm_fatal("SPI_TL", $sformatf("Write to 0x%02x denied", address))
    endtask

    task automatic tl_read(input logic [7:0] address, output logic [31:0] data);
        @(negedge vif.clk_i);
        vif.host_i.a.opcode = tlul_pkg::TL_A_GET;
        vif.host_i.a.size = 2'd2;
        vif.host_i.a.address = {24'b0, address};
        vif.host_i.a.data = '0;
        vif.host_i.a.mask = 4'hf;
        vif.host_i.a.corrupt = 1'b0;
        vif.host_i.a_valid = 1'b1;
        do @(posedge vif.clk_i); while (!vif.device_o.a_ready);
        @(negedge vif.clk_i);
        vif.host_i.a_valid = 1'b0;
        do @(posedge vif.clk_i); while (!vif.device_o.d_valid);
        if (vif.device_o.d.denied)
            `uvm_fatal("SPI_TL", $sformatf("Read from 0x%02x denied", address))
        data = vif.device_o.d.data;
    endtask

    task automatic drive_master(spi_transfer req);
        init_tlul();
        vif.arst_ni = 1'b0;
        repeat (3) @(negedge vif.clk_i);
        vif.arst_ni = 1'b1;
        repeat (2) @(negedge vif.clk_i);
        tl_write(8'h14, {16'b0, req.baud_div});
        tl_write(8'h04, {24'b0, req.tx_byte});
        tl_write(8'h10, 32'h1);
        tl_write(8'h00, 32'h1);

        wait (vif.m_ss == 1'b0);
        vif.m_miso = req.rx_byte[7];
        for (int i = 0; i < 8; i++) begin
            @(posedge vif.m_sclk);
            if (i < 7) begin
                @(negedge vif.m_sclk);
                vif.m_miso = req.rx_byte[6-i];
            end
        end
        wait (vif.m_ss == 1'b1);
        begin
            logic [31:0] read_data;
            tl_read(8'h08, read_data);
            if (read_data[7:0] !== req.rx_byte)
                `uvm_fatal("SPI_DRV", $sformatf("RX register expected=%02x actual=%02x", req.rx_byte, read_data[7:0]))
            tl_read(8'h0c, read_data);
            if (read_data[1:0] !== 2'b01)
                `uvm_fatal("SPI_DRV", $sformatf("STATUS expected done=1 busy=0, got=%02x", read_data[7:0]))
            if (vif.irq !== 1'b1)
                `uvm_fatal("SPI_DRV", "IRQ did not assert after enabled transfer completion")
        end
        repeat (2) @(negedge vif.clk_i);
    endtask

    task automatic drive_slave(spi_transfer req);
        vif.s_rst_n = 1'b0;
        vif.s_cpol = 1'b0;
        vif.s_cpha = 1'b0;
        vif.s_spi_clk = 1'b0;
        vif.s_spi_cs = 1'b1;
        vif.s_load_tx = 1'b0;
        vif.s_tx_data = req.tx_byte;
        #2ns;
        vif.s_rst_n = 1'b1;
        #2ns;
        vif.s_rst_n = 1'b0;
        vif.s_spi_cs = 1'b0;
        vif.s_load_tx = 1'b1;
        #2ns;
        vif.s_spi_clk = 1'b1;
        #2ns;
        vif.s_spi_clk = 1'b0;
        vif.s_load_tx = 1'b0;
        for (int i = 0; i < 8; i++) begin
            #2ns;
            vif.s_spi_clk = 1'b1;
            #2ns;
            vif.s_spi_clk = 1'b0;
        end
        #2ns;
        vif.s_spi_cs = 1'b1;
        #2ns;
        vif.s_rst_n = 1'b1;
    endtask
endclass
