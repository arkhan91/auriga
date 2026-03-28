// **************************************************************************************
// Module: edge_detector
// Description:
//     This module detects rising edges, falling edges, and pulses in a signal. It also 
//     synchronizes the input signal to the clock domain using a multi-stage synchronizer 
//     (`sync_ff`). The design ensures safe signal processing in potentially asynchronous 
//     input scenarios.
//
// Parameters:
//     LEVELS - Number of synchronization stages for the `sync_ff` module (default: 2).
//
// Ports:
//     clk_i           [INPUT]  - Clock signal.
//     arst_ni         [INPUT]  - Asynchronous active-low reset.
//     data_i          [INPUT]  - Input data signal to be monitored for edges and pulses.
//     data_o          [OUTPUT] - Synchronized version of the input data.
//     pulse_o         [OUTPUT] - Pulse signal (high when a transition occurs).
//     falling_edge_o  [OUTPUT] - High when a falling edge is detected.
//     rising_edge_o   [OUTPUT] - High when a rising edge is detected.
//
// Functionality:
//     - Synchronizes `data_i` to `clk_i` using the `sync_ff` module.
//     - Detects edges (rising and falling) and pulses in the synchronized signal.
//     - Outputs synchronized data (`data_o`), a pulse signal (`pulse_o`), and individual 
//       edge signals (`rising_edge_o`, `falling_edge_o`).
//
// Notes:
//     - Ensure that `data_i` is slow-changing relative to `clk_i` to avoid metastability.
//     - The `LEVELS` parameter in `sync_ff` determines the number of synchronization stages.
//
// **************************************************************************************

module edge_detector #(
    parameter int unsigned LEVELS = 2 // Number of synchronization levels
)(
    input  logic clk_i,               // Clock signal
    input  logic arst_ni,             // Asynchronous active-low reset
    input  logic data_i,              // Input data signal
    output logic data_o,              // Synchronized data output
    output logic pulse_o,             // Pulse signal
    output logic falling_edge_o,      // Falling edge detection output
    output logic rising_edge_o        // Rising edge detection output
);

    // Internal signals
    logic data_stream_d;              // Synchronized data signal
    logic data_stream_q;              // Delayed version of synchronized signal
    logic pulse;                      // Pulse signal for XOR operation

    // Synchronize the input signal using a multi-stage flip-flop chain
    sync_ff #(
        .LEVELS(LEVELS)
    ) u_sync_2ff (
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .stream_i(data_i),
        .stream_o(data_stream_d)
    );

    // Generate a pulse when there is a transition
    assign pulse = data_i ^ data_stream_q;

    // Register synchronized data and capture transitions
    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            data_stream_q <= '0; // Reset the delayed signal
        end else if (pulse == 1'b1) begin
            data_stream_q <= data_stream_d; // Update on signal transition
        end
    end

    // Assign synchronized data output
    assign data_o = data_stream_q;

    // Detect falling and rising edges
    assign falling_edge_o = (~data_i) & data_stream_q; // Falling edge condition
    assign rising_edge_o  = data_i & ~data_stream_q;   // Rising edge condition

    // Assign the pulse output
    assign pulse_o = pulse;

endmodule
