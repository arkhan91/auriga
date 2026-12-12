// Driver class parameterized for 'spi_transfer' transactions.
// Pulls high-level spi_transfer items from the sequencer and translates them into
// bus (TL-UL) register accesses and/or SPI pin wiggles through a virtual interface.
class spi_driver extends uvm_driver #(spi_transfer);

    // Virtual interface handle used to drive and sample DUT/testbench signals
    virtual spi_uvm_if vif;

    // Analysis port broadcasting each driven transfer to scoreboards/subscribers
    // (for example, so a scoreboard can compare expected transfers against monitored ones)
    uvm_analysis_port #(spi_transfer) expected_ap;

    // Register 'spi_driver' with the UVM factory
    `uvm_component_utils(spi_driver)

    // Constructor: initializes base component and creates the analysis port
    function new(string name, uvm_component parent);
        super.new(name, parent);
        expected_ap = new("expected_ap", this);
    endfunction

    // Build phase: retrieve the virtual interface set by the testbench/environment
    function void build_phase(uvm_phase phase);
        super.build_phase(phase);
        if (!uvm_config_db#(virtual spi_uvm_if)::get(this, "", "vif", vif))
            `uvm_fatal("SPI_DRV", "spi_uvm_if was not configured")
    endfunction

    // Main time-consuming stimulus loop
    task run_phase(uvm_phase phase);
        spi_transfer req;
        forever begin
            // 1. Wait for and pull the next transaction from the connected sequencer
            seq_item_port.get_next_item(req);

            // 2. Publish a copy/reference of the request on expected_ap before driving
            expected_ap.write(req);

            // 3. Dispatch to slave or master driving routine based on 'req.kind'
            if (req.kind == SPI_SLAVE)
                drive_slave(req);
            else
                drive_master(req);

            // 4. Acknowledge completion so the sequencer can supply the next item
            seq_item_port.item_done();
        end
    endtask

    // Helper task: set default/idle values on TL-UL host request signals and keep d_ready high
    task automatic init_tlul();
        vif.host_i = '0;
        vif.host_i.d_ready = 1'b1;
    endtask

    // Helper task: perform a 32-bit TileLink-Uncached-Lightweight (TL-UL) write transaction
    task automatic tl_write(input logic [7:0] address, input logic [31:0] data,
                            input logic [3:0] mask = 4'hf);
        @(negedge vif.clk_i);
        // Choose full or partial put opcode based on byte mask
        vif.host_i.a.opcode  = (mask == 4'hf) ? tlul_pkg::TL_A_PUT_FULL : tlul_pkg::TL_A_PUT_PARTIAL;
        vif.host_i.a.size    = 2'd2; // 2^2 = 4-byte (32-bit) transfer
        vif.host_i.a.address = {24'b0, address};
        vif.host_i.a.data    = data;
        vif.host_i.a.mask    = mask;
        vif.host_i.a.corrupt = 1'b0;
        vif.host_i.a_valid   = 1'b1;

        // Wait until the DUT accepts the A-channel request (a_ready)
        do @(posedge vif.clk_i); while (!vif.device_o.a_ready);

        // Deassert a_valid and wait for the D-channel completion response (d_valid)
        @(negedge vif.clk_i);
        vif.host_i.a_valid = 1'b0;
        do @(posedge vif.clk_i); while (!vif.device_o.d_valid);

        // Abort simulation if the bus/DUT denied the write
        if (vif.device_o.d.denied)
            `uvm_fatal("SPI_TL", $sformatf("Write to 0x%02x denied", address))
    endtask

    // Helper task: perform a 32-bit TL-UL read transaction and return read data
    task automatic tl_read(input logic [7:0] address, output logic [31:0] data);
        @(negedge vif.clk_i);
        vif.host_i.a.opcode  = tlul_pkg::TL_A_GET;
        vif.host_i.a.size    = 2'd2; // 32-bit read
        vif.host_i.a.address = {24'b0, address};
        vif.host_i.a.data    = '0;
        vif.host_i.a.mask    = 4'hf;
        vif.host_i.a.corrupt = 1'b0;
        vif.host_i.a_valid   = 1'b1;

        // Wait for A-channel handshake, then drop a_valid
        do @(posedge vif.clk_i); while (!vif.device_o.a_ready);
        @(negedge vif.clk_i);
        vif.host_i.a_valid = 1'b0;

        // Wait for D-channel response with read data
        do @(posedge vif.clk_i); while (!vif.device_o.d_valid);
        if (vif.device_o.d.denied)
            `uvm_fatal("SPI_TL", $sformatf("Read from 0x%02x denied", address))
        data = vif.device_o.d.data;
    endtask

    task automatic init_slave_tlul();
        vif.slv_host_i = '0;
        vif.slv_host_i.d_ready = 1'b1;
    endtask

    task automatic tl_write_slave(input logic [7:0] address,
                                  input logic [31:0] data);
        @(negedge vif.s_clk);
        vif.slv_host_i.a.opcode = tlul_pkg::TL_A_PUT_FULL;
        vif.slv_host_i.a.size = 2'd2;
        vif.slv_host_i.a.address = {24'b0, address};
        vif.slv_host_i.a.data = data;
        vif.slv_host_i.a.mask = 4'hf;
        vif.slv_host_i.a.corrupt = 1'b0;
        vif.slv_host_i.a_valid = 1'b1;
        do @(posedge vif.s_clk); while (!vif.slv_device_o.a_ready);
        @(negedge vif.s_clk);
        vif.slv_host_i.a_valid = 1'b0;
        do @(posedge vif.s_clk); while (!vif.slv_device_o.d_valid);
        if (vif.slv_device_o.d.denied)
            `uvm_fatal("SPI_SLV_TL",
                       $sformatf("Write to 0x%02x denied", address))
    endtask

    // Drive a master-side SPI transfer through TL-UL register writes, SPI clock/MISO bits,
    // and post-transfer register/IRQ checks
    task automatic drive_master(spi_transfer req);
        init_tlul();

        // Pulse active-low async reset before programming registers
        vif.arst_ni = 1'b0;
        repeat (3) @(negedge vif.clk_i);
        vif.arst_ni = 1'b1;
        repeat (2) @(negedge vif.clk_i);

        // Program registers via TL-UL:
        //   0x14: baud_div | 0x04: tx_byte | 0x10: control/enable | 0x00: start/trigger
        tl_write(8'h14, {16'b0, req.baud_div});
        tl_write(8'h04, {24'b0, req.tx_byte});
        tl_write(8'h10, 32'h1);
        tl_write(8'h00, 32'h1);

        // Wait for chip select (m_ss) to go active-low, then shift MSB of rx_byte onto MISO
        wait (vif.m_ss == 1'b0);
        vif.m_miso = req.rx_byte[7];
        for (int i = 0; i < 8; i++) begin
            @(posedge vif.m_sclk);
            if (i < 7) begin
                // Update MISO on falling edge of m_sclk for subsequent bits
                @(negedge vif.m_sclk);
                vif.m_miso = req.rx_byte[6-i];
            end
        end

        // Wait for chip select to return high at the end of the 8-bit frame
        wait (vif.m_ss == 1'b1);

        // Read back RX register (0x08) and STATUS register (0x0c), and verify IRQ assertion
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

    // Drive a slave-side SPI stimulus sequence using `#2ns` delays
    task automatic drive_slave(spi_transfer req);
        init_slave_tlul();
        vif.s_rst_n   = 1'b0;
        vif.s_cpol    = 1'b0;
        vif.s_cpha    = 1'b0;
        vif.s_spi_clk = 1'b0;
        vif.s_spi_cs  = 1'b1;
        repeat (2) @(negedge vif.s_clk);
        vif.s_rst_n = 1'b1;

        tl_write_slave(8'h04, {24'b0, req.tx_byte});
        tl_write_slave(8'h10, 32'h00);

        vif.s_spi_cs = 1'b0;
        repeat (2) @(negedge vif.s_clk);

        for (int i = 0; i < 8; i++) begin
            vif.s_spi_mosi = req.rx_byte[7-i];
            vif.s_spi_clk = 1'b1;
            repeat (2) @(negedge vif.s_clk);
            vif.s_spi_clk = 1'b0;
            repeat (2) @(negedge vif.s_clk);
        end

        vif.s_spi_cs = 1'b1;
        repeat (2) @(negedge vif.s_clk);
    endtask

endclass