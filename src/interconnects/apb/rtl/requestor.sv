// **************************************************************************************
// Module: requestor
// Description:
//     Generates APB read and write requests to be sent through the APB master interface.
// **************************************************************************************

module requestor #(
    parameter int ADDR_WIDTH = 32,
    parameter int DATA_WIDTH = 32
)(
    input  logic                   clk,
    input  logic                   resetn,
    output logic [ADDR_WIDTH-1:0]  req_addr,
    output logic                   req_write,
    output logic [DATA_WIDTH-1:0]  req_wdata,
    input  logic [DATA_WIDTH-1:0]  resp_rdata,
    input  logic                   resp_ready,
    input  logic                   resp_error
);

    // Internal state machine states
    typedef enum logic [1:0] {
        IDLE,
        WRITE,
        READ,
        WAIT
    } state_t;

    state_t current_state, next_state;

    // Requestor state machine
    always_ff @(posedge clk or negedge resetn) begin
        if (!resetn)
            current_state <= IDLE;
        else
            current_state <= next_state;
    end

    always_comb begin
        // Default assignments
        next_state = current_state;
        req_write = 1'b0;
        req_addr  = '0;
        req_wdata = '0;

        case (current_state)
            IDLE: begin
                // Initiate a write transaction
                next_state = WRITE;
            end

            WRITE: begin
                req_write = 1'b1;
                req_addr  = 32'h00010000;          // Example write address
                req_wdata = 32'hDEADBEEF;          // Example write data
                next_state = WAIT;
            end

            READ: begin
                req_write = 1'b0;
                req_addr  = 32'h00010000;          // Example read address
                next_state = WAIT;
            end

            WAIT: begin
                if (resp_ready) begin
                    if (resp_error)
                        next_state = IDLE;
                    else
                        next_state = READ;
                end
            end

            default: next_state = IDLE;
        endcase
    end

endmodule : requestor
