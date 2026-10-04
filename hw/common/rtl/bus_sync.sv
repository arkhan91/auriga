// **************************************************************************************
// Module: bus_sync
// Description:
//     This module synchronizes a data stream and a pulse signal between two asynchronous
//     clock domains (write clock domain `wclk_i` and read clock domain `rclk_i`). It uses 
//     multi-level synchronizers and edge detectors to ensure safe and reliable transfer of 
//     data and pulse signals across clock domains.
//
// Parameters:
//     LEVELS     - Number of synchronization levels for flip-flop chains (default: 2).
//     WIDTH      - Width of the data bus to be synchronized (default: 2).
//
// Ports:
//     wclk_i        [INPUT]  - Write clock signal (write clock domain).
//     warst_ni      [INPUT]  - Asynchronous active-low reset for the write domain.
//     stream_i      [INPUT]  - Data bus input in the write domain.
//     wpulse_i      [INPUT]  - Pulse signal in the write domain.
//     wack_o        [OUTPUT] - Acknowledgment signal for the write domain.
//     rclk_i        [INPUT]  - Read clock signal (read clock domain).
//     rarst_ni      [INPUT]  - Asynchronous active-low reset for the read domain.
//     stream_o      [OUTPUT] - Synchronized data bus output in the read domain.
//     pulse_o       [OUTPUT] - Pulse signal synchronized to the read domain.
//
// Functionality:
//     - Synchronizes a pulse signal (`wpulse_i`) and a data bus (`stream_i`) from the 
//       write clock domain (`wclk_i`) to the read clock domain (`rclk_i`).
//     - Uses an edge detector to capture rising and falling edges of the synchronized 
//       pulse in the read clock domain.
//     - Provides acknowledgment (`wack_o`) in the write domain when data synchronization 
//       is complete.
//
// Notes:
//     - Ensure `wclk_i` and `rclk_i` are asynchronous.
//     - The module uses the `sync_ff` and `edge_detector` modules to ensure robust 
//       synchronization and edge detection across clock domains.
// **************************************************************************************

module bus_sync #(
    parameter int unsigned LEVELS = 2, // Number of synchronization levels
    parameter int unsigned EDGE_TYPE = 0,
    parameter int unsigned WIDTH  = 2  // Width of the data bus
)(
    input  logic                wclk_i,         // Write clock
    input  logic                warst_ni,       // Write domain asynchronous reset
    input  logic [WIDTH-1:0]    stream_i,       // Write domain data bus input
    input  logic                wpulse_i,       // Write domain pulse signal
    output logic                wack_o,         // Write domain acknowledgment
    input  logic                rclk_i,         // Read clock
    input  logic                rarst_ni,       // Read domain asynchronous reset
    output logic [WIDTH-1:0]    stream_o,       // Read domain data bus output
    output logic                pulse_o         // Read domain pulse signal
);

    // Internal signals
    logic wpulse_comp_q, rpulse_comp_q;
    logic feedback_q, falling_edge, rising_edge, compare;
    logic [WIDTH-1:0] rstream_q, wstream_q;
    // Edge detection in the read clock domain
    edge_detector #(
        .LEVELS(LEVELS)
    ) u_edge_detector (
        .clk_i(rclk_i),
        .arst_ni(rarst_ni),
        .data_i(wpulse_comp_q),
        .data_o(rpulse_comp_q),
        .falling_edge_o(falling_edge),
        .rising_edge_o(rising_edge)
    );

    // Synchronize the feedback signal to the write clock domain
    sync_ff #(
        .LEVELS(LEVELS)
    ) u_feedback_sync (
        .clk_i(wclk_i),
        .arst_ni(warst_ni),
        .stream_i(rpulse_comp_q),
        .stream_o(feedback_q)
    );

    // Compare write pulse completion with synchronized feedback
    assign compare = (feedback_q == wpulse_comp_q);


    // Write domain logic
    always_ff @(posedge wclk_i or negedge warst_ni) begin
        if (!warst_ni) begin
            rstream_q <= '0;
            wpulse_comp_q <= '0;
        end else if (!compare) begin
            rstream_q <= stream_i;      // Latch the write domain data
            wpulse_comp_q <= wpulse_i; // Update the write pulse completion
        end
    end

    // Read domain logic
    always_ff @(posedge rclk_i or negedge rarst_ni) begin
        if (!rarst_ni) begin
            wstream_q <= '0;
        end else if (rising_edge) begin
            wstream_q <= rstream_q; // Update read domain data on rising edge
        end
    end

    // Outputs
    assign wack_o   = compare;       // Write acknowledgment
    assign stream_o = wstream_q;     // Synchronized data output
    assign pulse_o  = rising_edge;   // Synchronized pulse output

endmodule
