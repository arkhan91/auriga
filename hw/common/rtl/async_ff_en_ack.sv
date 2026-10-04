
// LICENSE
// *****************************************************************************


module async_ff_en_ack  #(
    parameter int unsigned LEVELS = 2,
    parameter int unsigned WIDTH  = 2
)(
    input  logic                wclk_i,
    input  logic                warst_ni,
    input  logic [WIDTH-1:0]    stream_i,
    input  logic                en_i,
    output logic                ack_o,


    input  logic                rclk_i,
    input  logic                rarst_ni,
    output logic [WIDTH-1:0]    stream_o,
    output logic                en_o
);

logic [LEVELS-1:0] [WIDTH-1:0]sync_data_q,sync_data_d;
logic [LEVELS-1:0] [WIDTH-1:0]sync_en_q,sync_en_d;
logic falling_edge,rising_edge;
logic enable_sync;
logic [LEVELS-1:0] feed_back_q;


edge_detector  #(
    .LEVELS(LEVELS)
) u_edge_detector(
    .clk_i(wclk_i),
    .arst_ni(warst_ni),
    .data_i(en_i),
    .data_o(enable_sync),
    .pulse_o(),
    .falling_edge_o(falling_edge),
    .rising_edge_o(rising_edge)
);


always_comb begin
    sync_data_d[0] = stream_i;
    sync_en_d[0] = en_i;
    for (int stage = 1; stage < LEVELS; stage++) begin
        sync_data_d[stage] = sync_data_q[stage-1];
        sync_en_d[stage] = sync_en_q[stage-1];
    end
end

always_ff @(posedge wclk_i or negedge warst_ni) begin
    if (!warst_ni) begin
        sync_data_q[0] <= '0;
        sync_en_q[0] <= '0;
        feed_back_q <= '0;
    end else begin
        sync_data_q[0]          <= sync_data_d[0];
        sync_en_q[0] <= sync_en_d[0];
        feed_back_q <= {feed_back_q[LEVELS-2:0], enable_sync};
    end     
end

always_ff @(posedge rclk_i or negedge rarst_ni) begin
    if (!rarst_ni) begin
        sync_data_q[LEVELS-1:1] <= '0;
        sync_en_q[LEVELS-1:1] <= '0;
    end else begin
        if (rising_edge) begin
            sync_data_q[LEVELS-1:1] <= sync_data_d[LEVELS-1:1];
            sync_en_q[LEVELS-1:1] <= sync_en_d[LEVELS-1:1];
        end
    end     
end
assign stream_o = sync_data_q[LEVELS-1];
assign en_o     = sync_en_q[LEVELS-1];
assign ack_o    = feed_back_q[LEVELS-1];

endmodule : async_ff_en_ack