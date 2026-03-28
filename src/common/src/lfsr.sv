
// LICENSE
module lfsr  #(
    parameter int unsigned LFSR_WIDTH = 32,
    parameter int unsigned DATA_WIDTH = 8
)(
    input logic                             clk_i,
    input logic                             arst_ni,
    input logic                             en_i,
    output logic    [DATA_WIDTH-1:0]        data_o
);

localparam int unsigned LOG_WIDTH = $clog2(LFSR_WIDTH);
localparam int unsigned SEED = 32'hDEADBEEF;
logic [LFSR_WIDTH-1:0] shift_q, shift_d;

always_comb begin
    automatic logic shift_in;
    shift_in = !(shift_q[7] ^ shift_q[3] ^ shift_q[2] ^ shift_q[1]);
    shift_d =  {shift_q[LFSR_WIDTH-2:0], shift_in};
    if (en_i)
        data_o = {shift_q[DATA_WIDTH-2:0], shift_in};
    else
        data_o = shift_q[DATA_WIDTH-1:0];
end

always_ff @(posedge clk_i) begin
    if (!arst_ni)
        shift_q <= SEED;
    else 
        shift_q <= shift_d;
end

endmodule : lfsr