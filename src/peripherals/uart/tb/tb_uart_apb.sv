`timescale 1ns/1ps

module tb_uart_apb;

    // Clock and Reset
    reg PCLK;
    reg PRESETn;

    // APB Interface
    reg PSEL;
    reg PENABLE;
    reg PWRITE;
    reg [7:0] PADDR;
    reg [31:0] PWDATA;
    wire [31:0] PRDATA;
    wire PREADY;

    // UART Signals
    reg RX;
    wire TX;

    // Interrupts
    wire IRQ_TX;
    wire IRQ_RX;

    // UART Instance
    uart_apb uut (
        .PCLK(PCLK),
        .PRESETn(PRESETn),
        .PSEL(PSEL),
        .PENABLE(PENABLE),
        .PWRITE(PWRITE),
        .PADDR(PADDR),
        .PWDATA(PWDATA),
        .PRDATA(PRDATA),
        .PREADY(PREADY),
        .RX(RX),
        .TX(TX),
        .IRQ_TX(IRQ_TX),
        .IRQ_RX(IRQ_RX)
    );

    // Clock Generation
    initial begin
        PCLK = 0;
        forever #5 PCLK = ~PCLK; // 100 MHz clock (10 ns period)
    end

    // Testbench Tasks
    task apb_write(input [7:0] addr, input [31:0] data);
        begin
            @(posedge PCLK);
            PSEL = 1;
            PENABLE = 0;
            PWRITE = 1;
            PADDR = addr;
            PWDATA = data;
            @(posedge PCLK);
            PENABLE = 1;
            @(posedge PCLK);
            PSEL = 0;
            PENABLE = 0;
        end
    endtask

    task apb_read(input [7:0] addr, output [31:0] data);
        begin
            @(posedge PCLK);
            PSEL = 1;
            PENABLE = 0;
            PWRITE = 0;
            PADDR = addr;
            @(posedge PCLK);
            PENABLE = 1;
            @(posedge PCLK);
            data = PRDATA;
            PSEL = 0;
            PENABLE = 0;
        end
    endtask

    task uart_send_byte(input [7:0] data);
        integer i;
        begin
            // Start bit
            RX = 0;
            #(16 * 10); // Simulate baud rate timing

            // Data bits
            for (i = 0; i < 8; i = i + 1) begin
                RX = data[i];
                #(16 * 10); // Simulate baud rate timing
            end

            // Stop bit
            RX = 1;
            #(16 * 10); // Simulate baud rate timing
        end
    endtask

    initial begin
        // Test Initialization
        PRESETn = 0;
        PSEL = 0;
        PENABLE = 0;
        PWRITE = 0;
        PADDR = 0;
        PWDATA = 0;
        RX = 1; // Idle state for RX

        #20 PRESETn = 1; // Deassert reset

        // Configure Baud Rate
        apb_write(8'h10, 16); // Set BAUD_DIV to 16

        // Enable TX and RX interrupts
        apb_write(8'h0C, 8'b11); // Enable TX and RX IRQs in CONTROL_REG

        // Transmit Data
        $display("Writing data to TX register...");
        apb_write(8'h00, 8'hA5); // Write 0xA5 to TX_REG
        wait(!uut.tx_busy); // Wait for TX to complete
        $display("Transmission complete. TX=%b", TX);

        // Receive Data
        $display("Simulating UART RX...");
        uart_send_byte(8'h5A); // Simulate receiving 0x5A
        #100; // Wait for data to be received

        $display("Reading RX register...");
        apb_read(8'h04, PWDATA); // Read RX_REG
        $display("Received data: 0x%0X", PWDATA);

        // Check Status Register
        $display("Reading STATUS register...");
        apb_read(8'h08, PWDATA); // Read STATUS_REG
        $display("STATUS register: 0x%0X", PWDATA);

        // Test Interrupts
        if (IRQ_TX) $display("TX Interrupt triggered.");
        if (IRQ_RX) $display("RX Interrupt triggered.");

        $stop; // End simulation
    end
endmodule
