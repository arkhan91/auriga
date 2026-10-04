    // Internal Registers
    // TX_REG: Holds data to be transmitted via the UART TX line.
    // RX_REG: Stores received data from the UART RX line.
    // STATUS_REG: Indicates the UART status (e.g., RX Ready, TX Busy).
    // CONTROL_REG: Enables or disables UART features (e.g., TX and RX IRQs).
    // BAUD_DIV: Configures the baud rate by dividing the input clock.

    // UART Internal Signals
    // tx_busy: Indicates if the UART is currently transmitting data.
    // rx_ready: Indicates if new data has been received and is ready to be read.
    // tx_shift_reg: Shift register for transmitting data, bit by bit.
    // rx_shift_reg: Shift register for receiving data, bit by bit.
    // bit_counter: Tracks the current bit being transmitted or received.
    // baud_counter: Counter used for generating the baud tick signal.
    // baud_tick: Signal that triggers actions at the configured baud rate.

    // Address Map
    // ADDR_TX: Address for writing data to the TX register.
    // ADDR_RX: Address for reading data from the RX register.
    // ADDR_STATUS: Address for reading the UART status register.
    // ADDR_CONTROL: Address for configuring UART control features.
    // ADDR_BAUD_DIV: Address for configuring the baud rate divider.

    // Baud Rate Generator
    // Generates a baud tick signal at intervals determined by BAUD_DIV.
    // The baud tick drives the timing for transmitting and receiving data.

    // APB Read/Write Logic
    // Handles read and write transactions for the APB interface.
    // Updates internal registers based on APB writes.
    // Provides register values during APB reads.

    // UART Transmit Logic
    // Handles the transmission of data over the UART TX line.
    // Includes a start bit, data bits, and a stop bit.
    // Driven by the baud tick signal to ensure proper timing.

    // UART Receive Logic
    // Handles the reception of data from the UART RX line.
    // Includes start bit detection, data sampling, and stop bit verification.
    // Captures received data in the RX register and sets the RX Ready flag.

    // Interrupt Logic
    // IRQ_TX: Asserted when a transmit operation completes, if TX IRQ is enabled.
    // IRQ_RX: Asserted when new data is received, if RX IRQ is enabled.
    // Controlled by the CONTROL_REG register.

    // Summary
    // This UART module connects to an APB bus and provides serial communication.
    // Features:
    // - Programmable baud rate generator
    // - Status and control registers
    // - Transmit (TX) and Receive (RX) functionality
    // - Interrupt support for efficient communication
    // The module is designed for integration with a RISC-V core or any other processor supporting an APB interface.

module uart_apb (
    input  wire        PCLK,        // APB Clock
    input  wire        PRESETn,     // Active-low Reset
    input  wire        PSEL,        // APB Select
    input  wire        PENABLE,     // APB Enable
    input  wire        PWRITE,      // APB Write Enable
    input  wire [7:0]  PADDR,       // APB Address
    input  wire [31:0] PWDATA,      // APB Write Data
    output reg  [31:0] PRDATA,      // APB Read Data
    output reg         PREADY,      // APB Ready
    output wire        IRQ_TX,      // Transmit Interrupt
    output wire        IRQ_RX,      // Receive Interrupt
    input  wire        RX,          // UART RX
    output reg         TX           // UART TX
);

    // Internal Registers
    reg [7:0] TX_REG;           // Transmit Register
    reg [7:0] RX_REG;           // Receive Register
    reg [7:0] STATUS_REG;       // Status Register (0: RX Ready, 1: TX Busy)
    reg [7:0] CONTROL_REG;      // Control Register (0: TX IRQ Enable, 1: RX IRQ Enable)
    reg [15:0] BAUD_DIV;        // Baud Rate Divider

    // UART Internal Signals
    reg tx_busy;
    reg rx_ready;
    reg [7:0] tx_shift_reg;
    reg [7:0] rx_shift_reg;
    reg [3:0] bit_counter;
    reg [15:0] baud_counter;
    wire baud_tick;

    // Address Map
    localparam ADDR_TX         = 8'h00;
    localparam ADDR_RX         = 8'h04;
    localparam ADDR_STATUS     = 8'h08;
    localparam ADDR_CONTROL    = 8'h0C;
    localparam ADDR_BAUD_DIV   = 8'h10;

    // Baud Rate Generator
    assign baud_tick = (baud_counter == BAUD_DIV);

    always @(posedge PCLK or negedge PRESETn) begin
        if (!PRESETn) begin
            baud_counter <= 16'b0;
        end else if (baud_tick) begin
            baud_counter <= 16'b0;
        end else begin
            baud_counter <= baud_counter + 1;
        end
    end

    // APB Read/Write Logic
    always @(posedge PCLK or negedge PRESETn) begin
        if (!PRESETn) begin
            TX_REG       <= 8'b0;
            RX_REG       <= 8'b0;
            STATUS_REG   <= 8'b0;
            CONTROL_REG  <= 8'b0;
            BAUD_DIV     <= 16'd16; // Default baud rate divider
            PREADY       <= 1'b0;
            PRDATA       <= 32'b0;
        end else begin
            PREADY <= PSEL & PENABLE;

            if (PSEL && PENABLE && PWRITE) begin
                case (PADDR)
                    ADDR_TX:         TX_REG      <= PWDATA[7:0];
                    ADDR_CONTROL:    CONTROL_REG <= PWDATA[7:0];
                    ADDR_BAUD_DIV:   BAUD_DIV    <= PWDATA[15:0];
                    default: ; // Ignore writes to undefined addresses
                endcase
            end else if (PSEL && PENABLE && !PWRITE) begin
                case (PADDR)
                    ADDR_RX:         PRDATA <= {24'b0, RX_REG};
                    ADDR_STATUS:     PRDATA <= {24'b0, STATUS_REG};
                    ADDR_CONTROL:    PRDATA <= {24'b0, CONTROL_REG};
                    ADDR_BAUD_DIV:   PRDATA <= {16'b0, BAUD_DIV};
                    default:         PRDATA <= 32'b0;
                endcase
            end
        end
    end

    // UART Transmit Logic
    always @(posedge PCLK or negedge PRESETn) begin
        if (!PRESETn) begin
            tx_busy       <= 1'b0;
            tx_shift_reg  <= 8'b0;
            TX            <= 1'b1; // Idle state
            bit_counter   <= 4'b0;
        end else begin
            if (!tx_busy && PSEL && PENABLE && PWRITE && (PADDR == ADDR_TX)) begin
                tx_busy      <= 1'b1;
                tx_shift_reg <= TX_REG;
                bit_counter  <= 4'd10; // Start bit + 8 data bits + Stop bit
            end

            if (tx_busy && baud_tick) begin
                if (bit_counter > 0) begin
                    if (bit_counter == 10) begin
                        TX <= 1'b0; // Start bit
                    end else if (bit_counter > 1) begin
                        TX <= tx_shift_reg[0];
                        tx_shift_reg <= {1'b0, tx_shift_reg[7:1]};
                    end else begin
                        TX <= 1'b1; // Stop bit
                    end
                    bit_counter <= bit_counter - 1;
                end else begin
                    tx_busy <= 1'b0;
                end
            end
        end
    end

    // UART Receive Logic
    always @(posedge PCLK or negedge PRESETn) begin
        if (!PRESETn) begin
            rx_ready      <= 1'b0;
            rx_shift_reg  <= 8'b0;
            bit_counter   <= 4'b0;
        end else if (!rx_ready && !RX) begin // Start bit detected
            rx_ready     <= 1'b1;
            bit_counter  <= 4'd9; // 8 data bits + Stop bit
        end else if (rx_ready && baud_tick) begin
            if (bit_counter > 0) begin
                rx_shift_reg <= {RX, rx_shift_reg[7:1]};
                bit_counter  <= bit_counter - 1;
            end else begin
                RX_REG      <= rx_shift_reg;
                STATUS_REG  <= 8'b1; // Data ready flag
                rx_ready    <= 1'b0;
            end
        end
    end

    // Interrupt Logic
    assign IRQ_TX = CONTROL_REG[0] && !tx_busy;
    assign IRQ_RX = CONTROL_REG[1] && (STATUS_REG[0]);

endmodule
