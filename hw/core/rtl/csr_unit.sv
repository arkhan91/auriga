/*
MIT License

Copyright (c) 2026 arkhan91

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE..
*/

/***************************************************************************************
File name     : csr_unit.sv
Project       : Auriga
Language      : SystemVerilog
Description   : Control and Status Register (CSR) unit for RISC-V RV32IMCS processor.
                - Implements Machine-mode and Supervisor-mode CSRs
                - Handles CSR read/write operations
                - Manages privilege levels and trap handling
***************************************************************************************/

import core_pkg::*;

module csr_unit (
    input  logic         clk_i,
    input  logic         arst_ni,

    // CSR access interface
    input  logic         csr_en_i,
    input  csr_op_t      csr_op_i,
    input  logic [11:0]  csr_addr_i,
    input  logic [31:0]  csr_wdata_i,
    output logic [31:0]  csr_rdata_o,
    output logic         csr_valid_o,

    // Exception/Trap interface
    input  logic         exception_i,
    input  logic         exc_interrupt_i,    // The trap is an interrupt (mcause[31])
    input  exc_cause_t   exc_cause_i,
    input  logic [31:0]  exc_pc_i,
    input  logic [31:0]  exc_tval_i,
    input  logic         mret_i,
    input  logic         sret_i,

    // Privilege level
    output priv_level_t  priv_level_o,

    // Trap vector output and trap-return target
    output logic [31:0]  trap_vector_o,
    output logic [31:0]  mepc_o,

    // Machine interrupt that can be taken now, and its cause code
    output logic         interrupt_pending_o,
    output logic [4:0]   interrupt_code_o,

    // Interrupt signals
    input  logic         ext_interrupt_i,
    input  logic         timer_interrupt_i,
    input  logic         sw_interrupt_i
);

    // CSR Registers
    logic [31:0] mstatus_q, mstatus_d;
    logic [31:0] misa_q, misa_d;
    logic [31:0] mie_q, mie_d;
    logic [31:0] mtvec_q, mtvec_d;
    logic [31:0] mscratch_q, mscratch_d;
    logic [31:0] mepc_q, mepc_d;
    logic [31:0] mcause_q, mcause_d;
    logic [31:0] mtval_q, mtval_d;
    logic [31:0] mip_q, mip_d;
    logic [63:0] mcycle_q, mcycle_d;
    logic [63:0] minstret_q, minstret_d;

    // Supervisor CSRs
    logic [31:0] sstatus_q, sstatus_d;
    logic [31:0] sie_q, sie_d;
    logic [31:0] stvec_q, stvec_d;
    logic [31:0] sscratch_q, sscratch_d;
    logic [31:0] sepc_q, sepc_d;
    logic [31:0] scause_q, scause_d;
    logic [31:0] stval_q, stval_d;
    logic [31:0] sip_q, sip_d;
    logic [31:0] satp_q, satp_d;

    // Privilege level
    priv_level_t priv_level_q, priv_level_d;

    // MISA register: RV32IM. Only extensions that are actually implemented are
    // advertised; the C (compressed) decoder is not integrated and no S/U privilege
    // enforcement exists, so those bits stay clear.
    localparam logic [31:0] MisaValue = 32'b01000000_00000000_00000000_00000000 |
                                         (1 << 8)  | // I - Base Integer
                                         (1 << 12);  // M - Multiply/Divide

    // Initialize CSRs
    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            // Machine CSRs
            mstatus_q   <= 32'h0;
            misa_q      <= MisaValue;
            mie_q       <= 32'h0;
            mtvec_q     <= 32'h0;
            mscratch_q  <= 32'h0;
            mepc_q      <= 32'h0;
            mcause_q    <= 32'h0;
            mtval_q     <= 32'h0;
            mip_q       <= 32'h0;
            mcycle_q    <= 64'h0;
            minstret_q  <= 64'h0;

            // Supervisor CSRs
            sstatus_q   <= 32'h0;
            sie_q       <= 32'h0;
            stvec_q     <= 32'h0;
            sscratch_q  <= 32'h0;
            sepc_q      <= 32'h0;
            scause_q    <= 32'h0;
            stval_q     <= 32'h0;
            sip_q       <= 32'h0;
            satp_q      <= 32'h0;

            priv_level_q <= PRIV_M; // Start in Machine mode
        end else begin
            mstatus_q   <= mstatus_d;
            misa_q      <= misa_d;
            mie_q       <= mie_d;
            mtvec_q     <= mtvec_d;
            mscratch_q  <= mscratch_d;
            mepc_q      <= mepc_d;
            mcause_q    <= mcause_d;
            mtval_q     <= mtval_d;
            mip_q       <= mip_d;
            mcycle_q    <= mcycle_d;
            minstret_q  <= minstret_d;

            sstatus_q   <= sstatus_d;
            sie_q       <= sie_d;
            stvec_q     <= stvec_d;
            sscratch_q  <= sscratch_d;
            sepc_q      <= sepc_d;
            scause_q    <= scause_d;
            stval_q     <= stval_d;
            sip_q       <= sip_d;
            satp_q      <= satp_d;

            priv_level_q <= priv_level_d;
        end
    end

    // Performance counters
    always_comb begin
        mcycle_d = mcycle_q + 1;
        minstret_d = minstret_q; // TODO: increment on instruction retirement
    end

    // Interrupt pending register
    always_comb begin
        mip_d = mip_q;
        mip_d[11] = ext_interrupt_i;    // MEIP
        mip_d[7]  = timer_interrupt_i;  // MTIP
        mip_d[3]  = sw_interrupt_i;      // MSIP
        // Supervisor interrupts mirror machine interrupts for now
        sip_d = sip_q;
        sip_d[9]  = ext_interrupt_i;     // SEIP
        sip_d[5]  = timer_interrupt_i;   // STIP
        sip_d[1]  = sw_interrupt_i;       // SSIP
    end

    // CSR Read Logic
    always_comb begin
        csr_rdata_o = 32'h0;
        csr_valid_o = 1'b0;

        if (csr_en_i) begin
            case (csr_addr_i)
                // Machine CSRs
                CSR_MSTATUS:  begin csr_rdata_o = mstatus_q; csr_valid_o = 1'b1; end
                CSR_MISA:     begin csr_rdata_o = misa_q; csr_valid_o = 1'b1; end
                CSR_MIE:      begin csr_rdata_o = mie_q; csr_valid_o = 1'b1; end
                CSR_MTVEC:    begin csr_rdata_o = mtvec_q; csr_valid_o = 1'b1; end
                CSR_MSCRATCH: begin csr_rdata_o = mscratch_q; csr_valid_o = 1'b1; end
                CSR_MEPC:     begin csr_rdata_o = mepc_q; csr_valid_o = 1'b1; end
                CSR_MCAUSE:   begin csr_rdata_o = mcause_q; csr_valid_o = 1'b1; end
                CSR_MTVAL:    begin csr_rdata_o = mtval_q; csr_valid_o = 1'b1; end
                CSR_MIP:      begin csr_rdata_o = mip_q; csr_valid_o = 1'b1; end
                CSR_MCYCLE:   begin csr_rdata_o = mcycle_q[31:0]; csr_valid_o = 1'b1; end
                CSR_MINSTRET: begin csr_rdata_o = minstret_q[31:0]; csr_valid_o = 1'b1; end
                CSR_MHARTID:  begin csr_rdata_o = 32'h0; csr_valid_o = 1'b1; end

                // Supervisor CSRs
                CSR_SSTATUS:  begin csr_rdata_o = sstatus_q; csr_valid_o = 1'b1; end
                CSR_SIE:      begin csr_rdata_o = sie_q; csr_valid_o = 1'b1; end
                CSR_STVEC:    begin csr_rdata_o = stvec_q; csr_valid_o = 1'b1; end
                CSR_SSCRATCH: begin csr_rdata_o = sscratch_q; csr_valid_o = 1'b1; end
                CSR_SEPC:     begin csr_rdata_o = sepc_q; csr_valid_o = 1'b1; end
                CSR_SCAUSE:   begin csr_rdata_o = scause_q; csr_valid_o = 1'b1; end
                CSR_STVAL:    begin csr_rdata_o = stval_q; csr_valid_o = 1'b1; end
                CSR_SIP:      begin csr_rdata_o = sip_q; csr_valid_o = 1'b1; end
                CSR_SATP:     begin csr_rdata_o = satp_q; csr_valid_o = 1'b1; end

                default: begin
                    csr_rdata_o = 32'h0;
                    csr_valid_o = 1'b0; // Invalid CSR
                end
            endcase
        end
    end

    // CSR Write Logic
    always_comb begin
        // Default: keep current values
        mstatus_d   = mstatus_q;
        misa_d      = misa_q;
        mie_d       = mie_q;
        mtvec_d     = mtvec_q;
        mscratch_d  = mscratch_q;
        mepc_d      = mepc_q;
        mcause_d    = mcause_q;
        mtval_d     = mtval_q;
        // mip_d handled in interrupt block

        sstatus_d   = sstatus_q;
        sie_d       = sie_q;
        stvec_d     = stvec_q;
        sscratch_d  = sscratch_q;
        sepc_d      = sepc_q;
        scause_d    = scause_q;
        stval_d     = stval_q;
        // sip_d handled in interrupt block
        satp_d      = satp_q;

        priv_level_d = priv_level_q;

        if (csr_en_i && csr_valid_o) begin
            case (csr_op_i)
                CSRRW: begin
                    case (csr_addr_i)
                        CSR_MSTATUS:  mstatus_d  = csr_wdata_i;
                        CSR_MISA:     misa_d     = csr_wdata_i;
                        CSR_MIE:      mie_d      = csr_wdata_i;
                        CSR_MTVEC:    mtvec_d    = csr_wdata_i;
                        CSR_MSCRATCH: mscratch_d = csr_wdata_i;
                        CSR_MEPC:     mepc_d     = csr_wdata_i;
                        CSR_MCAUSE:   mcause_d   = csr_wdata_i;
                        CSR_MTVAL:    mtval_d    = csr_wdata_i;

                        CSR_SSTATUS:  sstatus_d  = csr_wdata_i;
                        CSR_SIE:      sie_d      = csr_wdata_i;
                        CSR_STVEC:    stvec_d    = csr_wdata_i;
                        CSR_SSCRATCH: sscratch_d = csr_wdata_i;
                        CSR_SEPC:     sepc_d     = csr_wdata_i;
                        CSR_SCAUSE:   scause_d   = csr_wdata_i;
                        CSR_STVAL:    stval_d    = csr_wdata_i;
                        CSR_SATP:     satp_d     = csr_wdata_i;
                        default: begin
                        end
                    endcase
                end

                CSRRS: begin
                    case (csr_addr_i)
                        CSR_MSTATUS:  mstatus_d  = mstatus_q  | csr_wdata_i;
                        CSR_MIE:      mie_d      = mie_q      | csr_wdata_i;
                        CSR_SSTATUS:  sstatus_d  = sstatus_q  | csr_wdata_i;
                        CSR_SIE:      sie_d      = sie_q      | csr_wdata_i;
                        default: begin
                        end
                    endcase
                end

                CSRRC: begin
                    case (csr_addr_i)
                        CSR_MSTATUS:  mstatus_d  = mstatus_q  & ~csr_wdata_i;
                        CSR_MIE:      mie_d      = mie_q      & ~csr_wdata_i;
                        CSR_SSTATUS:  sstatus_d  = sstatus_q  & ~csr_wdata_i;
                        CSR_SIE:      sie_d      = sie_q      & ~csr_wdata_i;
                        default: begin
                        end
                    endcase
                end

                CSRRWI: begin
                    case (csr_addr_i)
                        CSR_MSTATUS:  mstatus_d  = {27'h0, csr_wdata_i[4:0]};
                        CSR_MISA:     misa_d     = {27'h0, csr_wdata_i[4:0]};
                        CSR_MIE:      mie_d      = {27'h0, csr_wdata_i[4:0]};
                        CSR_MTVEC:    mtvec_d    = {27'h0, csr_wdata_i[4:0]};
                        CSR_MSCRATCH: mscratch_d = {27'h0, csr_wdata_i[4:0]};
                        CSR_MEPC:     mepc_d     = {27'h0, csr_wdata_i[4:0]};
                        CSR_MCAUSE:   mcause_d   = {27'h0, csr_wdata_i[4:0]};
                        CSR_MTVAL:    mtval_d    = {27'h0, csr_wdata_i[4:0]};

                        CSR_SSTATUS:  sstatus_d  = {27'h0, csr_wdata_i[4:0]};
                        CSR_SIE:      sie_d      = {27'h0, csr_wdata_i[4:0]};
                        CSR_STVEC:    stvec_d    = {27'h0, csr_wdata_i[4:0]};
                        CSR_SSCRATCH: sscratch_d = {27'h0, csr_wdata_i[4:0]};
                        CSR_SEPC:     sepc_d     = {27'h0, csr_wdata_i[4:0]};
                        CSR_SCAUSE:   scause_d   = {27'h0, csr_wdata_i[4:0]};
                        CSR_STVAL:    stval_d    = {27'h0, csr_wdata_i[4:0]};
                        CSR_SATP:     satp_d     = {27'h0, csr_wdata_i[4:0]};
                        default: begin
                        end
                    endcase
                end

                CSRRSI: begin
                    case (csr_addr_i)
                        CSR_MSTATUS:  mstatus_d  = mstatus_q  | {27'h0, csr_wdata_i[4:0]};
                        CSR_MIE:      mie_d      = mie_q      | {27'h0, csr_wdata_i[4:0]};
                        CSR_SSTATUS:  sstatus_d  = sstatus_q  | {27'h0, csr_wdata_i[4:0]};
                        CSR_SIE:      sie_d      = sie_q      | {27'h0, csr_wdata_i[4:0]};
                        default: begin
                        end
                    endcase
                end

                CSRRCI: begin
                    case (csr_addr_i)
                        CSR_MSTATUS:  mstatus_d  = mstatus_q  & ~{27'h0, csr_wdata_i[4:0]};
                        CSR_MIE:      mie_d      = mie_q      & ~{27'h0, csr_wdata_i[4:0]};
                        CSR_SSTATUS:  sstatus_d  = sstatus_q  & ~{27'h0, csr_wdata_i[4:0]};
                        CSR_SIE:      sie_d      = sie_q      & ~{27'h0, csr_wdata_i[4:0]};
                        default: begin
                        end
                    endcase
                end
                default: begin
                end
            endcase
        end

        // Exception and interrupt entry. Every trap is taken in machine mode;
        // supervisor and user entry are delegated to it. For an interrupt the
        // cause carries the interrupt flag in bit 31.
        if (exception_i) begin
            mcause_d = {exc_interrupt_i, 26'h0, exc_cause_i};
            mepc_d   = exc_pc_i;
            mtval_d  = exc_tval_i;
            mstatus_d[12:11] = priv_level_q; // MPP
            mstatus_d[7] = mstatus_q[3];     // MPIE = MIE
            mstatus_d[3] = 1'b0;             // MIE = 0
            priv_level_d = PRIV_M;
        end

        // MRET handling
        if (mret_i) begin
            priv_level_d = priv_level_t'(mstatus_q[12:11]); // MPP
            mstatus_d[3] = mstatus_q[7];     // MIE = MPIE
            mstatus_d[7] = 1'b1;             // MPIE = 1
            mstatus_d[12:11] = PRIV_U;       // MPP = U
        end

        // SRET handling
        if (sret_i) begin
            // For now, delegate to M-mode
            priv_level_d = priv_level_t'(mstatus_q[12:11]);
            mstatus_d[3] = mstatus_q[7];
            mstatus_d[7] = 1'b1;
            mstatus_d[12:11] = PRIV_U;
        end
    end

    // Trap vector. mtvec[1:0] is the mode: 0 direct, 1 vectored (interrupts only).
    // Traps are always taken in machine mode.
    always_comb begin
        trap_vector_o = {mtvec_q[31:2], 2'b00};
        if (mtvec_q[0] && exc_interrupt_i)
            trap_vector_o = {mtvec_q[31:2], 2'b00} + {25'h0, exc_cause_i, 2'b00};
    end

    // Machine interrupts that are pending, enabled and globally enabled. Priority
    // follows the privileged specification: external, software, then timer.
    always_comb begin
        logic [31:0] active;
        active = mip_d & mie_q;
        interrupt_pending_o = 1'b0;
        interrupt_code_o = 5'd0;
        if (priv_level_q != PRIV_M || mstatus_q[3]) begin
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

    assign mepc_o = mepc_q;
    assign priv_level_o = priv_level_q;

endmodule : csr_unit
