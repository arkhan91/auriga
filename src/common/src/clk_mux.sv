// **************************************************************************************
// Module: clock_mux
// Description:
//     This module implements a clock multiplexer that selects one clock signal from 
//     multiple clock sources based on a selection input. The selected clock is output 
//     as the primary clock signal. It is useful in systems with multiple clock domains 
//     or dynamic clock switching for power saving and performance optimization.
//
// Parameters:
//     NUM_CLOCKS - Specifies the number of clock input sources (default: 2).
//                  This parameter allows the design to be scaled for any number of clock inputs.
//
// Ports:
//     clk_in  [INPUT]  - Vector of clock input signals. The width of this vector is defined 
//                        by the NUM_CLOCKS parameter.
//     sel     [INPUT]  - Selection signal to choose which clock input is routed to the output. 
//                        The width is determined by $clog2(NUM_CLOCKS).
//     clk_out [OUTPUT] - The selected clock output signal.
//
// Functionality:
//     - Based on the value of the `sel` signal, the module routes the corresponding clock input 
//       from `clk_in` to the `clk_out` output.
//     - The selection is performed using combinational logic, allowing for minimal latency in clock switching.
//
// Usage Example:
//     clock_mux #(.NUM_CLOCKS(3)) u_clock_mux (
//         .clk_in({clk1, clk2, clk3}), // Clock inputs
//         .sel(sel_signal),            // Selection signal
//         .clk_out(selected_clk)       // Selected clock output
//     );
//
// Notes:
//     - This implementation does not account for glitches during clock switching. If glitch-free 
//       switching is required, additional synchronization or de-glitching circuits should be used.
//     - Ensure that all clock inputs are stable and synchronized if they drive logic in the same 
//       clock domain, to avoid metastability issues.
//
// Limitations:
//     - For glitch-free clock switching, additional measures (e.g., FSM-based switching) need to 
//       be implemented.
//     - Ensure that the selection signal (`sel`) changes only during clock inactivity (if required).
//
// **************************************************************************************

module clock_mux #(
    parameter int NUM_CLOCKS = 2 // Number of clock inputs
)(
    input  logic [NUM_CLOCKS-1:0] clk_in,      // Clock input signals
    input  logic [$clog2(NUM_CLOCKS)-1:0] sel, // Selection signal to choose the clock source
    output logic clk_out                       // Selected clock output
);

    // Combinational logic to select the appropriate clock
    always_comb begin
        clk_out = clk_in[sel]; // Select the clock based on the input selection
    end

endmodule
