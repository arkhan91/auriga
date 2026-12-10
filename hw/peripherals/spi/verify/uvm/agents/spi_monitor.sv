class spi_monitor extends uvm_component;
    virtual spi_uvm_if vif;
    uvm_analysis_port #(spi_transfer) actual_ap;

    `uvm_component_utils(spi_monitor)

    function new(string name, uvm_component parent);
        super.new(name, parent);
        actual_ap = new("actual_ap", this);
    endfunction

    function void build_phase(uvm_phase phase);
        super.build_phase(phase);
        if (!uvm_config_db#(virtual spi_uvm_if)::get(this, "", "vif", vif))
            `uvm_fatal("SPI_MON", "spi_uvm_if was not configured")
    endfunction

    task run_phase(uvm_phase phase);
        fork
            monitor_master();
            monitor_slave();
        join
    endtask

    task automatic monitor_master();
        spi_transfer tr;
        bit [7:0] tx, rx;
        forever begin
            @(negedge vif.m_ss);
            tx = '0;
            rx = '0;
            for (int i = 0; i < 8; i++) begin
                @(posedge vif.m_sclk);
                #1ps;
                tx[7-i] = vif.m_mosi;
                rx[7-i] = vif.m_miso;
            end
            @(posedge vif.m_ss);
            tr = spi_transfer::type_id::create("master_observation");
            tr.kind = SPI_MASTER;
            tr.tx_byte = tx;
            tr.rx_byte = rx;
            tr.observed = 1'b1;
            actual_ap.write(tr);
        end
    endtask

    task automatic monitor_slave();
        spi_transfer tr;
        bit [7:0] tx;
        forever begin
            @(negedge vif.s_spi_cs);
            wait (vif.s_load_tx == 1'b1);
            @(posedge vif.s_spi_clk);
            #1ps;
            tx = '0;
            tx[7] = vif.s_spi_mosi;
            for (int i = 1; i < 8; i++) begin
                @(posedge vif.s_spi_clk);
                #1ps;
                tx[7-i] = vif.s_spi_mosi;
            end
            @(posedge vif.s_spi_cs);
            tr = spi_transfer::type_id::create("slave_observation");
            tr.kind = SPI_SLAVE;
            tr.tx_byte = tx;
            tr.observed = 1'b1;
            actual_ap.write(tr);
        end
    endtask
endclass
