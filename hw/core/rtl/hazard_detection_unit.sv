// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91

/***************************************************************************************
File name     : hazard_detection_unit.sv
Project       : Auriga
Language      : SystemVerilog
Description   : Pipeline stall control for the Auriga core.

  Pipeline registers (oldest on the right):

      fetch reg -> R1 (decode out) -> R2 (execute out) -> R3 (memory out) -> R4 (writeback)

  Two kinds of stall are produced:

  stall           Global freeze. Every pipeline register holds. Raised while the data
                  memory has not granted a request, while the multi-cycle M-extension
                  unit is busy, and while the debug controller holds the core halted.

  load_use_stall  Load-use hazard. The instruction waiting in the fetch register reads
                  the destination of a load that is in R1. The load must reach R3 before
                  its data can be forwarded, so the front end (fetch register and PC)
                  holds for one cycle and a bubble enters R1. R1..R4 keep moving, which
                  is what allows the load itself to complete. A load whose consumer is
                  already two instructions behind it needs no stall because its data is
                  forwarded from R3.
***************************************************************************************/

module hazard_detection_unit (
    input  logic [4:0] rs1_id,         // rs1 read by the instruction in the fetch register (0 if unused)
    input  logic [4:0] rs2_id,         // rs2 read by the instruction in the fetch register (0 if unused)
    input  logic [4:0] rd_r1,          // Destination register of the instruction in R1
    input  logic       load_r1,        // The instruction in R1 is a load
    input  logic       mul_div_busy,   // M-extension unit is busy
    input  logic       memory_stall,   // Data memory request has not been granted
    input  logic       debug_halted,   // Debug controller holds the core halted
    output logic       stall,          // Global freeze
    output logic       load_use_stall  // Front-end hold with a bubble into R1
);

    always_comb begin
        load_use_stall = load_r1 && (rd_r1 != 5'd0) &&
                         ((rd_r1 == rs1_id) || (rd_r1 == rs2_id));
        stall          = mul_div_busy | memory_stall | debug_halted;
    end

endmodule : hazard_detection_unit
