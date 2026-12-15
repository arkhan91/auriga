// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
package dma_uvm_pkg;
    import uvm_pkg::*;
    `include "uvm_macros.svh"
    import tlul_pkg::*;

    typedef enum {DMA_OP_GET, DMA_OP_PUT_FULL, DMA_OP_PUT_PARTIAL} dma_op_e;

    // How the memory responder corrupts one response.
    typedef enum {
        DMA_FAULT_NONE,
        DMA_FAULT_DENIED,
        DMA_FAULT_CORRUPT,
        DMA_FAULT_BAD_OPCODE,
        DMA_FAULT_BAD_SIZE,
        DMA_FAULT_BAD_SOURCE
    } dma_fault_e;

    typedef enum {
        DMA_OUT_DONE,
        DMA_OUT_CONFIG_ERR,
        DMA_OUT_READ_ERR,
        DMA_OUT_WRITE_ERR,
        DMA_OUT_PROTO_ERR,
        DMA_OUT_ABORTED,
        DMA_OUT_RESET
    } dma_outcome_e;

    // STATUS.ERROR_CODE values from the specification
    typedef enum bit [3:0] {
        DMA_ERR_NONE     = 4'd0,
        DMA_ERR_CONFIG   = 4'd1,
        DMA_ERR_READ     = 4'd2,
        DMA_ERR_WRITE    = 4'd3,
        DMA_ERR_PROTOCOL = 4'd4
    } dma_error_e;

    // Register offsets from hw/dma/data/dma_regs.json
    localparam bit [7:0] DMA_REG_SRC       = 8'h00;
    localparam bit [7:0] DMA_REG_DST       = 8'h04;
    localparam bit [7:0] DMA_REG_LENGTH    = 8'h08;
    localparam bit [7:0] DMA_REG_CTRL      = 8'h0C;
    localparam bit [7:0] DMA_REG_STATUS    = 8'h10;
    localparam bit [7:0] DMA_REG_REMAINING = 8'h14;

    localparam bit [31:0] DMA_CTRL_START     = 32'h01;
    localparam bit [31:0] DMA_CTRL_IRQ       = 32'h02;
    localparam bit [31:0] DMA_CTRL_SRC_FIXED = 32'h04;
    localparam bit [31:0] DMA_CTRL_DST_FIXED = 32'h08;
    localparam bit [31:0] DMA_CTRL_ABORT     = 32'h10;

    // Memory window served by the responder, and an address outside it
    localparam bit [31:0] DMA_MEM_BASE  = 32'h1000_0000;
    localparam bit [31:0] DMA_MEM_SIZE  = 32'h0001_0000;
    localparam bit [31:0] DMA_UNMAPPED  = 32'h7000_0000;

    localparam bit [31:0] DMA_STATUS_BUSY    = 32'h01;
    localparam bit [31:0] DMA_STATUS_DONE    = 32'h02;
    localparam bit [31:0] DMA_STATUS_ERROR   = 32'h04;
    localparam bit [31:0] DMA_STATUS_ABORTED = 32'h08;
    localparam bit [31:0] DMA_STATUS_CLEAR   = 32'h0E;

    function automatic bit [2:0] tl_opcode(dma_op_e op);
        case (op)
            DMA_OP_GET:     return tlul_pkg::TL_A_GET;
            DMA_OP_PUT_FULL: return tlul_pkg::TL_A_PUT_FULL;
            default:        return tlul_pkg::TL_A_PUT_PARTIAL;
        endcase
    endfunction

    function automatic dma_op_e tl_op_from_opcode(bit [2:0] opcode);
        case (opcode)
            tlul_pkg::TL_A_GET:      return DMA_OP_GET;
            tlul_pkg::TL_A_PUT_FULL: return DMA_OP_PUT_FULL;
            default:                 return DMA_OP_PUT_PARTIAL;
        endcase
    endfunction

    `uvm_analysis_imp_decl(_ctrl)
    `uvm_analysis_imp_decl(_mem)
    `uvm_analysis_imp_decl(_reset)
    `uvm_analysis_imp_decl(_xfer)

    `include "agents/dma_ctrl_item.sv"
    `include "agents/dma_mem_item.sv"
    `include "agents/dma_transfer_item.sv"
    `include "agents/dma_mem_model.sv"
    `include "agents/dma_mem_cfg.sv"
    `include "agents/dma_ctrl_driver.sv"
    `include "agents/dma_ctrl_monitor.sv"
    `include "agents/dma_ctrl_agent.sv"
    `include "agents/dma_mem_responder.sv"
    `include "agents/dma_mem_monitor.sv"
    `include "agents/dma_mem_agent.sv"
    `include "agents/dma_reset_ctrl.sv"
    `include "scoreboards/dma_ref_model.sv"
    `include "scoreboards/dma_scoreboard.sv"
    `include "coverage/dma_coverage.sv"
    `include "env/dma_env.sv"
    `include "sequences/dma_base_seq.sv"
    `include "sequences/dma_register_seq.sv"
    `include "sequences/dma_copy_seq.sv"
    `include "sequences/dma_fixed_seq.sv"
    `include "sequences/dma_error_seq.sv"
    `include "sequences/dma_abort_seq.sv"
    `include "sequences/dma_reset_seq.sv"
    `include "sequences/dma_random_seq.sv"
    `include "tests/dma_base_test.sv"
    `include "tests/dma_reset_test.sv"
    `include "tests/dma_register_test.sv"
    `include "tests/dma_copy_test.sv"
    `include "tests/dma_fixed_test.sv"
    `include "tests/dma_error_test.sv"
    `include "tests/dma_abort_test.sv"
    `include "tests/dma_reset_transfer_test.sv"
    `include "tests/dma_random_test.sv"
    `include "tests/dma_checker_selfcheck_test.sv"
endpackage
