module apb_master #(
    parameter int unsigned ADDR_WIDTH = 32,
    parameter int unsigned DATA_WIDTH = 32
)(
    input  logic                   pclk,      // Clock signal
    input  logic                   presetn,   // Active low reset
    output logic [ADDR_WIDTH-1:0]  paddr,     // Address output
    output logic                   psel,      // Slave select
    output logic                   penable,   // Enable signal
    output logic                   pwrite,    // Write control signal
    output logic [DATA_WIDTH-1:0]  pwdata,    // Write data
    input  logic [DATA_WIDTH-1:0]  prdata,    // Read data
    input  logic                   pready,    // Ready signal
    input  logic                   pslverr    // Slave error
);

    // Master control signals
    logic transaction_active;  // Indicates a transaction is ongoing

    // State machine states
    typedef enum logic [1:0] {
        IDLE,
        SETUP,
        ACCESS
    } state_t;

    state_t current_state, next_state;

    // APB Master state machine
    always_ff @(posedge pclk or negedge presetn) begin
        if (!presetn)
            current_state <= IDLE;
        else
            current_state <= next_state;
    end

    always_comb begin
        // Default assignments
        next_state = current_state;
        psel       = 1'b0;
        penable    = 1'b0;

        case (current_state)
            IDLE: begin
                if (transaction_active)
                    next_state = SETUP;
            end
            SETUP: begin
                psel = 1'b1;
                if (transaction_active)
                    next_state = ACCESS;
            end
            ACCESS: begin
                penable = 1'b1;
                if (pready) begin
                    if (transaction_active)
                        next_state = SETUP;
                    else
                        next_state = IDLE;
                end
            end
        endcase
    end

    // Master transaction logic (Example transaction)
    always_ff @(posedge pclk or negedge presetn) begin
        if (!presetn) begin
            paddr              <= '0;
            pwdata             <= '0;
            pwrite             <= 1'b0;
            transaction_active <= 1'b0;
        end else if (current_state == IDLE) begin
            // Example setup for a write transaction
            transaction_active <= 1'b1;
            paddr              <= 32'h00010000; // Example address
            pwdata             <= 32'h12345678; // Example write data
            pwrite             <= 1'b1;
        end else if (current_state == ACCESS && pwrite && pready) begin
            transaction_active <= 1'b0; // End transaction after write
        end
    end

endmodule
