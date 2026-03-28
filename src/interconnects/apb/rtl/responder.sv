// **************************************************************************************
// Module: responder
// Description:
//     Responds to APB read and write transactions received on the APB slave interface.
// **************************************************************************************

module responder #(
    parameter int ADDR_WIDTH = 32,
    parameter int DATA_WIDTH = 32,
    parameter int MEMORY_DEPTH = 256
)(
    input  logic                   clk,
    input  logic                   resetn,
    input  apb_slave_if #(.ADDR_WIDTH(ADDR_WIDTH), .DATA_WIDTH(DATA_WIDTH)) slave_if,
    output logic [DATA_WIDTH-1:0]  stored_data [MEMORY_DEPTH-1:0]
);

    // Internal memory
    logic [DATA_WIDTH-1:0] mem [MEMORY_DEPTH-1:0];
    logic [ADDR_WIDTH-1:0] addr_index;

    // Decode address to index
    always_comb begin
        addr_index = slave_if.paddr[ADDR_WIDTH-1:0];
    end

    // APB Slave behavior
    always_ff @(posedge clk or negedge resetn) begin
        if (!resetn) begin
            // Initialize memory and response signals
            for (int i = 0; i < MEMORY_DEPTH; i++) begin
                mem[i] <= '0;
            end
            slave_if.prdata  <= '0;
            slave_if.pready  <= 1'b1;
            slave_if.pslverr <= 1'b0;
        end else if (slave_if.psel && slave_if.penable) begin
            slave_if.pready <= 1'b1; // Indicate ready

            if (slave_if.pwrite) begin
                // Write operation
                mem[addr_index] <= slave_if.pwdata;
                slave_if.pslverr <= 1'b0; // No error
            end else begin
                // Read operation
                slave_if.prdata  <= mem[addr_index];
                slave_if.pslverr <= 1'b0; // No error
            end
        end else begin
            slave_if.pready  <= 1'b0; // Not ready when not selected
            slave_if.pslverr <= 1'b0; // No error
        end
    end

endmodule : responder
