module spi_master_apb (
    input  wire        PCLK,        // APB Clock
    input  wire        PRESETn,     // Active-low Reset
    input  wire        PSEL,        // APB Select
    input  wire        PENABLE,     // APB Enable
    input  wire        PWRITE,      // APB Write Enable
    input  wire [7:0]  PADDR,       // APB Address
    input  wire [31:0] PWDATA,      // APB Write Data
    output reg  [31:0] PRDATA,      // APB Read Data
    output reg         PREADY,      // APB Ready
    output reg         IRQ,         // Interrupt Signal
    output reg         SCLK,        // SPI Clock
    output reg         MOSI,        // Master Out Slave In
    input  wire        MISO,        // Master In Slave Out
    output reg         SS           // Slave Select (Active Low)
);

    // Internal Registers
    reg [7:0] CMD_REG;           // Command Register
    reg [7:0] TX_REG;            // Transmit Register
    reg [7:0] RX_REG;            // Receive Register
    reg [7:0] STATUS_REG;        // Status Register
    reg [7:0] CONTROL_REG;       // Control Register
    reg [15:0] BAUD_DIV;         // Baud Rate Divider
    reg [15:0] baud_counter;     // Baud Counter for SCLK generation

    // SPI Internal States
    reg [3:0] bit_counter;       // Bit Counter for data transfer
    reg spi_busy;                // SPI Busy Flag
    wire baud_tick;              // Baud Tick for clock timing

    // Address Map
    localparam ADDR_CMD         = 8'h00;
    localparam ADDR_TX          = 8'h04;
    localparam ADDR_RX          = 8'h08;
    localparam ADDR_STATUS      = 8'h0C;
    localparam ADDR_CONTROL     = 8'h10;
    localparam ADDR_BAUD_DIV    = 8'h14;

    // Baud Tick Generation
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
            CMD_REG       <= 8'b0;
            TX_REG        <= 8'b0;
            RX_REG        <= 8'b0;
            STATUS_REG    <= 8'b0;
            CONTROL_REG   <= 8'b0;
            BAUD_DIV      <= 16'd16; // Default Baud Divider
            PRDATA        <= 32'b0;
            PREADY        <= 1'b0;
        end else begin
            PREADY <= PSEL & PENABLE;

            if (PSEL && PENABLE && PWRITE) begin
                case (PADDR)
                    ADDR_CMD:         CMD_REG      <= PWDATA[7:0];
                    ADDR_TX:          TX_REG       <= PWDATA[7:0];
                    ADDR_CONTROL:     CONTROL_REG  <= PWDATA[7:0];
                    ADDR_BAUD_DIV:    BAUD_DIV     <= PWDATA[15:0];
                    default: ;
                endcase
            end else if (PSEL && PENABLE && !PWRITE) begin
                case (PADDR)
                    ADDR_RX:          PRDATA <= {24'b0, RX_REG};
                    ADDR_STATUS:      PRDATA <= {24'b0, STATUS_REG};
                    ADDR_CONTROL:     PRDATA <= {24'b0, CONTROL_REG};
                    ADDR_BAUD_DIV:    PRDATA <= {16'b0, BAUD_DIV};
                    default:          PRDATA <= 32'b0;
                endcase
            end
        end
    end

    // SPI Clock and Data Transfer Logic
    always @(posedge PCLK or negedge PRESETn) begin
        if (!PRESETn) begin
            SCLK        <= 1'b0;
            MOSI        <= 1'b0;
            SS          <= 1'b1; // Slave Select inactive
            spi_busy    <= 1'b0;
            bit_counter <= 4'b0;
            STATUS_REG  <= 8'b0;
        end else if (baud_tick) begin
            if (!spi_busy && CMD_REG[0]) begin // Start SPI transaction
                spi_busy    <= 1'b1;
                SS          <= 1'b0; // Activate Slave
                SCLK        <= 1'b0;
                MOSI        <= TX_REG[7]; // Send MSB first
                bit_counter <= 4'd7; // Start transferring 8 bits
            end else if (spi_busy) begin
                SCLK <= ~SCLK; // Toggle SPI Clock
                if (SCLK) begin // Falling edge of SCLK
                    MOSI        <= TX_REG[bit_counter]; // Send next bit
                    RX_REG[bit_counter] <= MISO;       // Sample MISO
                    bit_counter <= bit_counter - 1;
                    if (bit_counter == 0) begin
                        spi_busy   <= 1'b0; // End of transaction
                        SS         <= 1'b1; // Deactivate Slave
                        STATUS_REG[0] <= 1'b1; // Transaction Complete
                        if (CONTROL_REG[0]) begin
                            IRQ <= 1'b1; // Trigger interrupt if enabled
                        end
                    end
                end
            end else begin
                IRQ <= 1'b0; // Clear interrupt
            end
        end
    end

endmodule
