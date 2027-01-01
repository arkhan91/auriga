// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91

/***************************************************************************************
File name     : csr_unit.sv
Project       : Auriga
Language      : SystemVerilog
Description   : Machine-mode control and status registers of the Auriga core.
                - Trap CSRs (mstatus, mtvec, mepc, mcause, mtval, mie, mip, mscratch).
                - Identification CSRs (misa, mvendorid, marchid, mimpid, mhartid).
                - Hardware performance monitors: mcycle, minstret and up to 29
                  programmable counters with event selectors and mcountinhibit.
                - Machine interrupt selection and the trap-vector calculation.
                The core runs only in machine mode. A CSR access to a register that does
                not exist, or a write to a read-only register, is reported through
                `csr_illegal_o` and has no effect.
***************************************************************************************/

import core_pkg::*;

module csr_unit #(
    parameter logic [31:0] HART_ID      = 32'h0,
    parameter int unsigned M_LEVEL      = 2,       // misa.M is set only for the full M (2), not Zmmul
    parameter bit          XAURIGA_EN   = 1'b1,    // Advertised in misa (X bit)
    parameter bit          RV32E_EN     = 1'b0,    // misa E instead of I
    parameter bit          ZICNTR_EN    = 1'b1,    // mcycle, minstret and their aliases
    parameter bit          IRQ_EN       = 1'b1,    // mie, mip and machine interrupts
    parameter logic [31:0] TRAP_ADDR    = 32'h0,
    parameter int unsigned HPM_COUNTERS = 4        // mhpmcounter3 .. mhpmcounter(2+n), 0..29
) (
    input  logic         clk_i,
    input  logic         arst_ni,

    // CSR access interface (one access per cycle, from the execute stage)
    input  logic         csr_en_i,
    input  csr_op_t      csr_op_i,
    input  logic [11:0]  csr_addr_i,
    input  logic         csr_write_i,        // The instruction attempts to write
    input  logic [31:0]  csr_wdata_i,        // rs1 value or zero-extended literal
    output logic [31:0]  csr_rdata_o,        // Value before the write
    output logic         csr_illegal_o,      // Unknown CSR, or write to a read-only CSR

    // Exception/Trap interface
    input  logic         exception_i,
    input  logic         exc_interrupt_i,    // The trap is an interrupt (mcause[31])
    input  exc_cause_t   exc_cause_i,
    input  logic [31:0]  exc_pc_i,
    input  logic [31:0]  exc_tval_i,
    input  logic         mret_i,

    // Trap vector output and trap-return target
    output logic [31:0]  trap_vector_o,
    output logic [31:0]  mepc_o,

    // Machine interrupt that can be taken now, and its cause code
    output logic         interrupt_pending_o,
    output logic [4:0]   interrupt_code_o,

    // WFI: some interrupt is enabled in mie, and one of those is pending. Both ignore
    // mstatus.MIE.
    output logic         wfi_armed_o,
    output logic         wfi_wake_o,

    // Interrupt request levels
    input  logic         ext_interrupt_i,
    input  logic         timer_interrupt_i,
    input  logic         sw_interrupt_i,

    // Performance monitor inputs
    input  logic                    retire_i,      // One instruction retired
    input  logic [HPM_EVENTS-1:0]   hpm_event_i
);

    if (HPM_COUNTERS > HPM_MAX_COUNTERS) begin : gen_bad_hpm
        $error("csr_unit: HPM_COUNTERS must be 0..%0d", HPM_MAX_COUNTERS);
    end

    // ------------------------------------------------------------------
    // Constants
    // ------------------------------------------------------------------
    // misa: MXL = 1 (RV32); I; M and X when implemented. No C, A, S or U.
    localparam logic [31:0] MisaValue = 32'h4000_0000 |
                                        (RV32E_EN ? (32'd1 << 4) : (32'd1 << 8)) |
                                        ((M_LEVEL == 2) ? (32'd1 << 12) : 32'd0) |
                                        (XAURIGA_EN ? (32'd1 << 23) : 32'd0);
    localparam logic [31:0] MimpidValue = 32'h0001_0000;   // implementation revision 1.0

    // mcountinhibit bits that exist: CY (0), IR (2) and one per HPM counter.
    localparam logic [31:0] InhibitMask = (ZICNTR_EN ? 32'h0000_0005 : 32'h0) |
                                          (((32'd1 << HPM_COUNTERS) - 32'd1) << 3);
    localparam logic [31:0] EventMask   = (32'd1 << HPM_EVENTS) - 32'd1;

    // ------------------------------------------------------------------
    // State
    // ------------------------------------------------------------------
    logic        mie_global_q;      // mstatus.MIE
    logic        mpie_q;            // mstatus.MPIE
    logic        msie_q, mtie_q, meie_q;   // mie.MSIE / MTIE / MEIE
    logic [31:0] mtvec_q;
    logic [31:0] mscratch_q;
    logic [31:2] mepc_q;
    logic [31:0] mcause_q;
    logic [31:0] mtval_q;
    logic [63:0] mcycle_q;
    logic [63:0] minstret_q;
    logic [31:0] mcountinhibit_q;

    localparam int unsigned HpmArray = (HPM_COUNTERS > 0) ? HPM_COUNTERS : 1;

    logic [63:0]            hpm_counter_q [HpmArray];
    logic [HPM_EVENTS-1:0]  hpm_event_q   [HpmArray];

    logic [31:0] mip_value;
    logic [31:0] mstatus_value;
    logic [31:0] mie_value;

    assign mip_value     = IRQ_EN ? {20'b0, ext_interrupt_i, 3'b0, timer_interrupt_i, 3'b0, sw_interrupt_i, 3'b0} : 32'h0;
    assign mstatus_value = {19'b0, 2'b11, 3'b0, mpie_q, 3'b0, mie_global_q, 3'b0};   // MPP is always M
    assign mie_value     = {20'b0, meie_q, 3'b0, mtie_q, 3'b0, msie_q, 3'b0};

    // ------------------------------------------------------------------
    // Read side: existence, access class and value
    // ------------------------------------------------------------------
    logic        csr_exists;
    logic        csr_read_only;

    assign csr_read_only = (csr_addr_i[11:10] == 2'b11);

    always_comb begin
        csr_rdata_o = 32'h0;
        csr_exists  = 1'b0;

        case (csr_addr_i)
            CSR_MSTATUS:       begin csr_rdata_o = mstatus_value;        csr_exists = 1'b1; end
            CSR_MISA:          begin csr_rdata_o = MisaValue;            csr_exists = 1'b1; end
            CSR_MIE:           begin csr_rdata_o = mie_value;            csr_exists = 1'b1; end
            CSR_MTVEC:         begin csr_rdata_o = mtvec_q;              csr_exists = 1'b1; end
            CSR_MCOUNTINHIBIT: begin csr_rdata_o = mcountinhibit_q;      csr_exists = 1'b1; end
            CSR_MSCRATCH:      begin csr_rdata_o = mscratch_q;           csr_exists = 1'b1; end
            CSR_MEPC:          begin csr_rdata_o = {mepc_q, 2'b00};      csr_exists = 1'b1; end
            CSR_MCAUSE:        begin csr_rdata_o = mcause_q;             csr_exists = 1'b1; end
            CSR_MTVAL:         begin csr_rdata_o = mtval_q;              csr_exists = 1'b1; end
            CSR_MIP:           begin csr_rdata_o = mip_value;            csr_exists = 1'b1; end
            CSR_MCYCLE,
            CSR_CYCLE:         begin csr_rdata_o = mcycle_q[31:0];       csr_exists = ZICNTR_EN; end
            CSR_MCYCLEH,
            CSR_CYCLEH:        begin csr_rdata_o = mcycle_q[63:32];      csr_exists = ZICNTR_EN; end
            CSR_MINSTRET,
            CSR_INSTRET:       begin csr_rdata_o = minstret_q[31:0];     csr_exists = ZICNTR_EN; end
            CSR_MINSTRETH,
            CSR_INSTRETH:      begin csr_rdata_o = minstret_q[63:32];    csr_exists = ZICNTR_EN; end
            CSR_MVENDORID:     begin csr_rdata_o = 32'h0;                csr_exists = 1'b1; end
            CSR_MARCHID:       begin csr_rdata_o = 32'h0;                csr_exists = 1'b1; end
            CSR_MIMPID:        begin csr_rdata_o = MimpidValue;          csr_exists = 1'b1; end
            CSR_MHARTID:       begin csr_rdata_o = HART_ID;              csr_exists = 1'b1; end
            CSR_MCONFIGPTR:    begin csr_rdata_o = 32'h0;                csr_exists = 1'b1; end
            default: ;
        endcase

        for (int i = 0; i < HPM_COUNTERS; i++) begin
            if (csr_addr_i == CSR_MHPMCOUNTER_BASE + 12'd3 + 12'(i)) begin
                csr_rdata_o = hpm_counter_q[i][31:0];
                csr_exists  = 1'b1;
            end
            if (csr_addr_i == CSR_MHPMCOUNTER_BASE + 12'h80 + 12'd3 + 12'(i)) begin
                csr_rdata_o = hpm_counter_q[i][63:32];
                csr_exists  = 1'b1;
            end
            if (csr_addr_i == CSR_MHPMEVENT_BASE + 12'd3 + 12'(i)) begin
                csr_rdata_o = {{(32 - HPM_EVENTS){1'b0}}, hpm_event_q[i]};
                csr_exists  = 1'b1;
            end
        end
    end

    assign csr_illegal_o = csr_en_i && (!csr_exists || (csr_write_i && csr_read_only));

    // ------------------------------------------------------------------
    // Write side
    // ------------------------------------------------------------------
    logic        do_write;
    logic [31:0] write_value;

    assign do_write = csr_en_i && csr_write_i && !csr_illegal_o;

    always_comb begin
        unique case (csr_op_i)
            CSRRS, CSRRSI: write_value = csr_rdata_o | csr_wdata_i;
            CSRRC, CSRRCI: write_value = csr_rdata_o & ~csr_wdata_i;
            default:       write_value = csr_wdata_i;
        endcase
    end

    function automatic logic writes(input logic [11:0] address,
                                    input logic        enable,
                                    input logic [11:0] target);
        return enable && (address == target);
    endfunction

    // Trap entry and MRET update mstatus/mepc/mcause/mtval and take priority over a
    // CSR write; the two never coincide because a trapping instruction is squashed.
    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            mie_global_q    <= 1'b0;
            mpie_q          <= 1'b0;
            msie_q          <= 1'b0;
            mtie_q          <= 1'b0;
            meie_q          <= 1'b0;
            mtvec_q         <= TRAP_ADDR;
            mscratch_q      <= 32'h0;
            mepc_q          <= '0;
            mcause_q        <= 32'h0;
            mtval_q         <= 32'h0;
            mcountinhibit_q <= 32'h0;
        end else begin
            if (writes(csr_addr_i, do_write, CSR_MSTATUS)) begin
                mie_global_q <= write_value[3];
                mpie_q       <= write_value[7];
            end
            if (IRQ_EN && writes(csr_addr_i, do_write, CSR_MIE)) begin
                msie_q <= write_value[3];
                mtie_q <= write_value[7];
                meie_q <= write_value[11];
            end
            if (writes(csr_addr_i, do_write, CSR_MTVEC))
                mtvec_q <= {write_value[31:2], 1'b0, write_value[0]};   // mode 2 and 3 are reserved
            if (writes(csr_addr_i, do_write, CSR_MSCRATCH))
                mscratch_q <= write_value;
            if (writes(csr_addr_i, do_write, CSR_MEPC))
                mepc_q <= write_value[31:2];                              // IALIGN = 32
            if (writes(csr_addr_i, do_write, CSR_MCAUSE))
                mcause_q <= write_value;
            if (writes(csr_addr_i, do_write, CSR_MTVAL))
                mtval_q <= write_value;
            if (writes(csr_addr_i, do_write, CSR_MCOUNTINHIBIT))
                mcountinhibit_q <= write_value & InhibitMask;

            if (exception_i) begin
                mcause_q     <= {exc_interrupt_i, 26'h0, exc_cause_i};
                mepc_q       <= exc_pc_i[31:2];
                mtval_q      <= exc_tval_i;
                mpie_q       <= mie_global_q;
                mie_global_q <= 1'b0;
            end

            if (mret_i) begin
                mie_global_q <= mpie_q;
                mpie_q       <= 1'b1;
            end
        end
    end

    // ------------------------------------------------------------------
    // Performance monitors
    // ------------------------------------------------------------------
    logic [63:0] mcycle_next;
    logic [63:0] minstret_next;

    always_comb begin
        mcycle_next   = mcycle_q + {63'b0, ZICNTR_EN && !mcountinhibit_q[0]};
        minstret_next = minstret_q + {63'b0, ZICNTR_EN && retire_i && !mcountinhibit_q[2]};
        if (writes(csr_addr_i, do_write, CSR_MCYCLE))    mcycle_next[31:0]    = write_value;
        if (writes(csr_addr_i, do_write, CSR_MCYCLEH))   mcycle_next[63:32]   = write_value;
        if (writes(csr_addr_i, do_write, CSR_MINSTRET))  minstret_next[31:0]  = write_value;
        if (writes(csr_addr_i, do_write, CSR_MINSTRETH)) minstret_next[63:32] = write_value;
    end

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            mcycle_q   <= 64'h0;
            minstret_q <= 64'h0;
        end else begin
            mcycle_q   <= mcycle_next;
            minstret_q <= minstret_next;
        end
    end

    for (genvar i = 0; i < HPM_COUNTERS; i++) begin : gen_hpm
        logic        counts;
        logic [63:0] counter_next;

        assign counts = (|(hpm_event_i & hpm_event_q[i])) && !mcountinhibit_q[3 + i];

        always_comb begin
            counter_next = hpm_counter_q[i] + {63'b0, counts};
            if (writes(csr_addr_i, do_write, CSR_MHPMCOUNTER_BASE + 12'd3 + 12'(i)))
                counter_next[31:0] = write_value;
            if (writes(csr_addr_i, do_write, CSR_MHPMCOUNTER_BASE + 12'h80 + 12'd3 + 12'(i)))
                counter_next[63:32] = write_value;
        end

        always_ff @(posedge clk_i or negedge arst_ni) begin
            if (!arst_ni) begin
                hpm_counter_q[i] <= 64'h0;
                hpm_event_q[i]   <= '0;
            end else begin
                hpm_counter_q[i] <= counter_next;
                if (writes(csr_addr_i, do_write, CSR_MHPMEVENT_BASE + 12'd3 + 12'(i)))
                    hpm_event_q[i] <= write_value[HPM_EVENTS-1:0] & EventMask[HPM_EVENTS-1:0];
            end
        end
    end

    // ------------------------------------------------------------------
    // Trap vector. mtvec[1:0] is the mode: 0 direct, 1 vectored (interrupts only).
    // ------------------------------------------------------------------
    always_comb begin
        trap_vector_o = {mtvec_q[31:2], 2'b00};
        if (mtvec_q[0] && exc_interrupt_i)
            trap_vector_o = {mtvec_q[31:2], 2'b00} + {25'h0, exc_cause_i, 2'b00};
    end

    // ------------------------------------------------------------------
    // Interrupt selection: pending and enabled, with mstatus.MIE set. Priority follows
    // the privileged specification: external, software, then timer.
    // ------------------------------------------------------------------
    always_comb begin
        logic [31:0] active;
        active = mip_value & mie_value;
        interrupt_pending_o = 1'b0;
        interrupt_code_o = 5'd0;
        if (IRQ_EN && mie_global_q) begin
            if (active[11]) begin
                interrupt_pending_o = 1'b1;
                interrupt_code_o = 5'd11;
            end else if (active[3]) begin
                interrupt_pending_o = 1'b1;
                interrupt_code_o = 5'd3;
            end else if (active[7]) begin
                interrupt_pending_o = 1'b1;
                interrupt_code_o = 5'd7;
            end
        end
    end

    assign wfi_armed_o = IRQ_EN && (mie_value != 32'h0);
    assign wfi_wake_o = IRQ_EN && ((mip_value & mie_value) != 32'h0);

    assign mepc_o = {mepc_q, 2'b00};

endmodule : csr_unit
