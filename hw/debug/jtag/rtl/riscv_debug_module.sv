// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// RISC-V Debug Module (specification 0.13), single hart, register-access abstract
// commands plus system bus access.
//
// DMI register map (standard 0.13 addresses):
//
//   0x04 data0        abstract command data
//   0x10 dmcontrol    haltreq [31], resumereq [30], dmactive [0]
//   0x11 dmstatus     version 2, halted / running / resumeack
//   0x12 hartinfo     0 (no scratch or data registers mapped into the hart)
//   0x16 abstractcs   cmderr [10:8] (write 1 to clear), datacount 1, progbufsize 0
//   0x17 command      access register: x0-x31 (0x1000-0x101F), CSRs (0x0000-0x0FFF);
//                     dcsr (0x7B0) and dpc (0x7B1) are implemented here
//   0x38 sbcs         system bus access control and status
//   0x39 sbaddress0   system bus address
//   0x3C sbdata0      system bus data
//   0x40 haltsum0     bit 0: the hart is halted
//
// Every other address reads as zero and ignores writes, as the specification
// requires for unimplemented registers.
//
// System bus access (SBA) makes the DM a TileLink host, so a debugger can read and
// write memory and every peripheral register while the core runs or is halted. It
// supports 8, 16 and 32 bit accesses, auto-increment, read-on-address and
// read-on-data. A denied response sets sberror = 2 (bad address).
module riscv_debug_module #(
    parameter bit         ENABLE_SBA    = 1'b1,
    parameter logic [3:0] SBA_SOURCE_ID = 4'd3
) (
    input  logic        clk_i,
    input  logic        arst_ni,
    input  logic        dmi_req_i,
    input  logic [6:0]  dmi_addr_i,
    input  logic [1:0]  dmi_op_i,
    input  logic [31:0] dmi_data_i,
    output logic        dmi_resp_valid_o,
    output logic [1:0]  dmi_resp_op_o,
    output logic [31:0] dmi_resp_data_o,
    input  logic        hart_halted_i,
    input  logic [31:0] hart_pc_i,
    output logic        hart_halt_req_o,
    output logic        hart_resume_o,
    output logic [31:0] hart_resume_pc_o,
    output logic        hart_step_o,
    output logic        hart_ebreakm_o,
    output logic        hart_gpr_we_o,
    output logic [4:0]  hart_gpr_addr_o,
    output logic [31:0] hart_gpr_wdata_o,
    input  logic [31:0] hart_gpr_rdata_i,
    output logic        hart_csr_req_o,
    output logic        hart_csr_we_o,
    output logic [11:0] hart_csr_addr_o,
    output logic [31:0] hart_csr_wdata_o,
    input  logic [31:0] hart_csr_rdata_i,
    input  logic        hart_csr_exists_i,
    output tlul_pkg::tl_h2d_t sba_tl_o,
    input  tlul_pkg::tl_d2h_t sba_tl_i
);
    import tlul_pkg::*;

    localparam logic [6:0] DMI_DATA0       = 7'h04;
    localparam logic [6:0] DMI_DMCONTROL   = 7'h10;
    localparam logic [6:0] DMI_DMSTATUS    = 7'h11;
    localparam logic [6:0] DMI_HARTINFO    = 7'h12;
    localparam logic [6:0] DMI_ABSTRACTCS  = 7'h16;
    localparam logic [6:0] DMI_COMMAND     = 7'h17;
    localparam logic [6:0] DMI_SBCS        = 7'h38;
    localparam logic [6:0] DMI_SBADDRESS0  = 7'h39;
    localparam logic [6:0] DMI_SBDATA0     = 7'h3C;
    localparam logic [6:0] DMI_HALTSUM0    = 7'h40;

    localparam logic [15:0] REGNO_DCSR  = 16'h07B0;
    localparam logic [15:0] REGNO_DPC   = 16'h07B1;
    localparam logic [15:0] REGNO_GPR0  = 16'h1000;
    localparam logic [15:0] REGNO_GPR31 = 16'h101F;

    localparam logic [2:0] CMDERR_NONE        = 3'd0;
    localparam logic [2:0] CMDERR_UNSUPPORTED = 3'd2;
    localparam logic [2:0] CMDERR_HALT_RESUME = 3'd4;

    localparam logic [2:0] DCSR_CAUSE_EBREAK = 3'd1;
    localparam logic [2:0] DCSR_CAUSE_HALTREQ = 3'd3;
    localparam logic [2:0] DCSR_CAUSE_STEP   = 3'd4;

    localparam logic [2:0] SBERROR_NONE      = 3'd0;
    localparam logic [2:0] SBERROR_BAD_ADDR  = 3'd2;
    localparam logic [2:0] SBERROR_ALIGNMENT = 3'd3;
    localparam logic [2:0] SBERROR_SIZE      = 3'd4;
    localparam logic [2:0] SBERROR_OTHER     = 3'd7;

    // ------------------------------------------------------------------
    // State
    // ------------------------------------------------------------------
    logic        dmactive_q;
    logic        haltreq_q;
    logic        resumeack_q;
    logic [31:0] data0_q;
    logic [2:0]  cmderr_q;
    logic [31:0] dpc_q;
    logic        hart_halted_prev_q;
    logic [4:0]  gpr_addr_q;
    logic [11:0] csr_addr_q;
    logic        step_q;            // dcsr.step
    logic        ebreakm_q;         // dcsr.ebreakm
    logic [2:0]  cause_q;           // dcsr.cause of the current halt
    logic        step_resume_q;     // the last resume was a single step

    typedef enum logic [1:0] {
        SBA_IDLE,
        SBA_REQUEST,
        SBA_RESPONSE
    } sba_state_t;

    sba_state_t  sba_state_q;
    logic [31:0] sbaddress_q;
    logic [31:0] sbdata_q;
    logic        sbreadonaddr_q;
    logic        sbautoincrement_q;
    logic        sbreadondata_q;
    logic [2:0]  sbaccess_q;
    logic [2:0]  sberror_q;
    logic        sbbusyerror_q;
    logic        sba_write_q;       // direction of the access in flight
    logic [1:0]  sba_size_q;        // log2 of its width in bytes
    logic        sba_abort_q;       // the DM was reset while the access was in flight

    // ------------------------------------------------------------------
    // Abstract command decode (a write to `command` in this cycle)
    // ------------------------------------------------------------------
    logic        command_write;
    logic [15:0] regno;
    logic        regno_gpr;
    logic        regno_csr;         // a CSR the hart implements (not dcsr/dpc)
    logic        command_format_ok;
    logic        csr_probe;

    assign command_write = dmi_req_i && dmi_addr_i == DMI_COMMAND && dmi_op_i == 2'b10;
    assign regno = dmi_data_i[15:0];
    assign regno_gpr = regno >= REGNO_GPR0 && regno <= REGNO_GPR31;
    assign regno_csr = regno[15:12] == 4'h0;
    // cmdtype 0 (access register), 32-bit access, no post-increment or post-exec.
    assign command_format_ok = dmi_data_i[31:24] == 8'd0 &&
                               !dmi_data_i[23] &&
                               dmi_data_i[22:20] == 3'd2 &&
                               !dmi_data_i[19] &&
                               !dmi_data_i[18];
    assign csr_probe = command_write && regno_csr;

    assign hart_halt_req_o = dmactive_q && haltreq_q;
    assign hart_resume_pc_o = dpc_q;
    assign hart_step_o = step_q;
    assign hart_ebreakm_o = ebreakm_q;

    // The register number of a GPR command is presented in the cycle the command
    // arrives. A read samples hart_gpr_rdata_i in that same cycle, so the address
    // must switch for reads as well as writes. A CSR command works the same way: the
    // probe cycle returns the value and whether the CSR exists, and a write follows
    // as a one-cycle request once that is known.
    assign hart_gpr_addr_o = (command_write && regno_gpr) ? dmi_data_i[4:0] : gpr_addr_q;
    assign hart_csr_req_o = csr_probe || hart_csr_we_o;
    assign hart_csr_addr_o = csr_probe ? regno[11:0] : csr_addr_q;

    // ------------------------------------------------------------------
    // System bus access
    // ------------------------------------------------------------------
    logic        sba_busy;
    logic [31:0] sba_cmd_addr;
    logic        sba_cmd_misaligned;
    logic        sba_cmd_bad_size;
    logic [31:0] sba_lane_data;
    logic [3:0]  sba_mask;

    assign sba_busy = ENABLE_SBA && sba_state_q != SBA_IDLE;
    // A write to sbaddress0 starts a read-on-address access at the new address.
    assign sba_cmd_addr = (dmi_addr_i == DMI_SBADDRESS0 && dmi_op_i == 2'b10) ?
                          dmi_data_i : sbaddress_q;
    assign sba_cmd_bad_size = sbaccess_q > 3'd2;
    assign sba_cmd_misaligned = (sbaccess_q == 3'd1 && sba_cmd_addr[0]) ||
                                (sbaccess_q == 3'd2 && sba_cmd_addr[1:0] != 2'b00);

    always_comb begin
        unique case (sba_size_q)
            2'd0:    sba_mask = 4'b0001 << sbaddress_q[1:0];
            2'd1:    sba_mask = 4'b0011 << {sbaddress_q[1], 1'b0};
            default: sba_mask = 4'b1111;
        endcase
    end

    // Data moves on the byte lanes selected by the low address bits.
    always_comb begin
        sba_tl_o = '0;
        sba_tl_o.a_valid = sba_state_q == SBA_REQUEST;
        sba_tl_o.a.opcode = !sba_write_q ? TL_A_GET :
                            (sba_size_q == 2'd2) ? TL_A_PUT_FULL : TL_A_PUT_PARTIAL;
        sba_tl_o.a.size = sba_size_q;
        sba_tl_o.a.source = SBA_SOURCE_ID;
        sba_tl_o.a.address = sbaddress_q;
        sba_tl_o.a.mask = sba_mask;
        unique case (sba_size_q)
            2'd0:    sba_tl_o.a.data = {4{sbdata_q[7:0]}};
            2'd1:    sba_tl_o.a.data = {2{sbdata_q[15:0]}};
            default: sba_tl_o.a.data = sbdata_q;
        endcase
        sba_tl_o.d_ready = sba_state_q == SBA_RESPONSE;

        unique case (sba_size_q)
            2'd0:    sba_lane_data = {24'b0, sba_tl_i.d.data[8*sbaddress_q[1:0] +: 8]};
            2'd1:    sba_lane_data = {16'b0, sba_tl_i.d.data[16*sbaddress_q[1] +: 16]};
            default: sba_lane_data = sba_tl_i.d.data;
        endcase
    end

    logic [31:0] sbcs_value;

    always_comb begin
        sbcs_value = '0;
        if (ENABLE_SBA) begin
            sbcs_value[31:29] = 3'd1;                  // sbversion
            sbcs_value[22]    = sbbusyerror_q;
            sbcs_value[21]    = sba_busy;
            sbcs_value[20]    = sbreadonaddr_q;
            sbcs_value[19:17] = sbaccess_q;
            sbcs_value[16]    = sbautoincrement_q;
            sbcs_value[15]    = sbreadondata_q;
            sbcs_value[14:12] = sberror_q;
            sbcs_value[11:5]  = 7'd32;                 // sbasize
            sbcs_value[2:0]   = 3'b111;                // 32, 16 and 8 bit accesses
        end
    end

    // ------------------------------------------------------------------
    // dcsr as seen by the debugger: debugver 4, prv M, plus the fields below
    // ------------------------------------------------------------------
    logic [31:0] dcsr_value;

    always_comb begin
        dcsr_value = 32'h4000_0003;
        dcsr_value[15]   = ebreakm_q;
        dcsr_value[8:6]  = cause_q;
        dcsr_value[2]    = step_q;
    end

    // ------------------------------------------------------------------
    // Registers
    // ------------------------------------------------------------------
    // An access starts from a write to sbaddress0 (read-on-address), a write to sbdata0
    // or a read of sbdata0 (read-on-data), unless one is already in flight.
    logic sba_trigger_read;
    logic sba_trigger_write;

    assign sba_trigger_read = ENABLE_SBA && dmi_req_i && !sba_busy &&
                              ((dmi_op_i == 2'b01 && dmi_addr_i == DMI_SBDATA0 && sbreadondata_q) ||
                               (dmi_op_i == 2'b10 && dmi_addr_i == DMI_SBADDRESS0 && sbreadonaddr_q));
    assign sba_trigger_write = ENABLE_SBA && dmi_req_i && !sba_busy &&
                               dmi_op_i == 2'b10 && dmi_addr_i == DMI_SBDATA0;
    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            dmactive_q <= 1'b0;
            haltreq_q <= 1'b0;
            resumeack_q <= 1'b0;
            data0_q <= '0;
            cmderr_q <= CMDERR_NONE;
            dpc_q <= '0;
            hart_halted_prev_q <= 1'b0;
            gpr_addr_q <= '0;
            csr_addr_q <= '0;
            step_q <= 1'b0;
            ebreakm_q <= 1'b0;
            cause_q <= DCSR_CAUSE_HALTREQ;
            step_resume_q <= 1'b0;
            hart_resume_o <= 1'b0;
            hart_gpr_we_o <= 1'b0;
            hart_gpr_wdata_o <= '0;
            hart_csr_we_o <= 1'b0;
            hart_csr_wdata_o <= '0;
            dmi_resp_valid_o <= 1'b0;
            dmi_resp_op_o <= 2'b00;
            dmi_resp_data_o <= '0;
            sba_state_q <= SBA_IDLE;
            sbaddress_q <= '0;
            sbdata_q <= '0;
            sbreadonaddr_q <= 1'b0;
            sbautoincrement_q <= 1'b0;
            sbreadondata_q <= 1'b0;
            sbaccess_q <= 3'd2;
            sberror_q <= SBERROR_NONE;
            sbbusyerror_q <= 1'b0;
            sba_write_q <= 1'b0;
            sba_size_q <= 2'd2;
            sba_abort_q <= 1'b0;
        end else begin
            hart_halted_prev_q <= hart_halted_i;
            hart_resume_o <= 1'b0;
            hart_gpr_we_o <= 1'b0;
            hart_csr_we_o <= 1'b0;
            dmi_resp_valid_o <= 1'b0;

            if (hart_halted_i && !hart_halted_prev_q) begin
                dpc_q <= {hart_pc_i[31:2], 2'b00};
                step_resume_q <= 1'b0;
                cause_q <= step_resume_q ? DCSR_CAUSE_STEP :
                           haltreq_q     ? DCSR_CAUSE_HALTREQ : DCSR_CAUSE_EBREAK;
            end
            if (hart_halted_i && haltreq_q)
                haltreq_q <= 1'b0;

            // ----------------------------------------------------------
            // System bus access state machine
            // ----------------------------------------------------------
            if (ENABLE_SBA) begin
                case (sba_state_q)
                    SBA_REQUEST: begin
                        if (sba_tl_i.a_ready)
                            sba_state_q <= SBA_RESPONSE;
                    end
                    SBA_RESPONSE: begin
                        if (sba_tl_i.d_valid) begin
                            sba_state_q <= SBA_IDLE;
                            sba_abort_q <= 1'b0;
                            if (!sba_abort_q) begin
                                if (sba_tl_i.d.denied) begin
                                    sberror_q <= SBERROR_BAD_ADDR;
                                end else if (sba_tl_i.d.corrupt) begin
                                    sberror_q <= SBERROR_OTHER;
                                end else begin
                                    if (!sba_write_q)
                                        sbdata_q <= sba_lane_data;
                                    if (sbautoincrement_q)
                                        sbaddress_q <= sbaddress_q + (32'd1 << sba_size_q);
                                end
                            end
                        end
                    end
                    default: ;
                endcase
            end

            if (dmi_req_i) begin
                dmi_resp_valid_o <= 1'b1;
                dmi_resp_op_o <= 2'b00;
                dmi_resp_data_o <= '0;

                case (dmi_op_i)
                    2'b01: begin
                        case (dmi_addr_i)
                            DMI_DATA0: dmi_resp_data_o <= data0_q;
                            DMI_ABSTRACTCS: begin
                                dmi_resp_data_o[3:0] <= 4'd1;
                                dmi_resp_data_o[10:8] <= cmderr_q;
                            end
                            DMI_DMCONTROL: begin
                                dmi_resp_data_o[0] <= dmactive_q;
                                dmi_resp_data_o[31] <= haltreq_q;
                            end
                            DMI_DMSTATUS: begin
                                dmi_resp_data_o[3:0] <= 4'd2;
                                dmi_resp_data_o[7] <= 1'b1;
                                dmi_resp_data_o[8] <= hart_halted_i;
                                dmi_resp_data_o[9] <= hart_halted_i;
                                dmi_resp_data_o[10] <= !hart_halted_i;
                                dmi_resp_data_o[11] <= !hart_halted_i;
                                dmi_resp_data_o[16] <= resumeack_q;
                                dmi_resp_data_o[17] <= resumeack_q;
                            end
                            DMI_HALTSUM0: dmi_resp_data_o[0] <= hart_halted_i;
                            DMI_SBCS: dmi_resp_data_o <= sbcs_value;
                            DMI_SBADDRESS0: dmi_resp_data_o <= ENABLE_SBA ? sbaddress_q : '0;
                            DMI_SBDATA0: begin
                                dmi_resp_data_o <= ENABLE_SBA ? sbdata_q : '0;
                                if (ENABLE_SBA && sba_busy)
                                    sbbusyerror_q <= 1'b1;
                            end
                            default: ;
                        endcase
                    end
                    2'b10: begin
                        case (dmi_addr_i)
                            DMI_DATA0: data0_q <= dmi_data_i;
                            DMI_ABSTRACTCS:
                                cmderr_q <= cmderr_q & ~dmi_data_i[10:8];
                            DMI_COMMAND: begin
                                if (cmderr_q != CMDERR_NONE) begin
                                    // Commands are ignored until cmderr is cleared.
                                end else if (!hart_halted_i) begin
                                    cmderr_q <= CMDERR_HALT_RESUME;
                                end else if (!command_format_ok) begin
                                    cmderr_q <= CMDERR_UNSUPPORTED;
                                end else if (!dmi_data_i[17]) begin
                                    // transfer = 0: nothing to do
                                end else if (regno_gpr) begin
                                    gpr_addr_q <= dmi_data_i[4:0];
                                    if (dmi_data_i[16]) begin
                                        hart_gpr_we_o <= 1'b1;
                                        hart_gpr_wdata_o <= data0_q;
                                    end else begin
                                        data0_q <= hart_gpr_rdata_i;
                                    end
                                end else if (regno == REGNO_DPC) begin
                                    if (dmi_data_i[16])
                                        dpc_q <= {data0_q[31:2], 2'b00};
                                    else
                                        data0_q <= dpc_q;
                                end else if (regno == REGNO_DCSR) begin
                                    if (dmi_data_i[16]) begin
                                        step_q <= data0_q[2];
                                        ebreakm_q <= data0_q[15];
                                    end else begin
                                        data0_q <= dcsr_value;
                                    end
                                end else if (regno_csr) begin
                                    // Read-only CSRs (address bits 11:10 = 2'b11) cannot be written.
                                    if (!hart_csr_exists_i || (dmi_data_i[16] && regno[11:10] == 2'b11)) begin
                                        cmderr_q <= CMDERR_UNSUPPORTED;
                                    end else if (dmi_data_i[16]) begin
                                        csr_addr_q <= regno[11:0];
                                        hart_csr_we_o <= 1'b1;
                                        hart_csr_wdata_o <= data0_q;
                                    end else begin
                                        data0_q <= hart_csr_rdata_i;
                                    end
                                end else begin
                                    cmderr_q <= CMDERR_UNSUPPORTED;
                                end
                            end
                            DMI_DMCONTROL: begin
                                dmactive_q <= dmi_data_i[0];
                                if (!dmi_data_i[0]) begin
                                    // Resetting the DM: stop debug requests and drop its state.
                                    haltreq_q <= 1'b0;
                                    resumeack_q <= 1'b0;
                                    data0_q <= '0;
                                    cmderr_q <= CMDERR_NONE;
                                    step_q <= 1'b0;
                                    ebreakm_q <= 1'b0;
                                    sbaddress_q <= '0;
                                    sbdata_q <= '0;
                                    sbreadonaddr_q <= 1'b0;
                                    sbautoincrement_q <= 1'b0;
                                    sbreadondata_q <= 1'b0;
                                    sbaccess_q <= 3'd2;
                                    sberror_q <= SBERROR_NONE;
                                    sbbusyerror_q <= 1'b0;
                                    if (sba_busy)
                                        sba_abort_q <= 1'b1;
                                    if (hart_halted_i)
                                        hart_resume_o <= 1'b1;
                                end else begin
                                    haltreq_q <= dmi_data_i[31];
                                    if (dmi_data_i[30]) begin
                                        if (hart_halted_i) begin
                                            hart_resume_o <= 1'b1;
                                            resumeack_q <= 1'b1;
                                            step_resume_q <= step_q;
                                        end
                                    end else begin
                                        resumeack_q <= 1'b0;
                                    end
                                end
                            end
                            DMI_SBCS: begin
                                if (ENABLE_SBA) begin
                                    // Error flags clear by writing 1, whatever the bus is doing.
                                    if (dmi_data_i[22])
                                        sbbusyerror_q <= 1'b0;
                                    sberror_q <= sberror_q & ~dmi_data_i[14:12];
                                    if (!sba_busy) begin
                                        sbreadonaddr_q <= dmi_data_i[20];
                                        sbaccess_q <= dmi_data_i[19:17];
                                        sbautoincrement_q <= dmi_data_i[16];
                                        sbreadondata_q <= dmi_data_i[15];
                                    end
                                end
                            end
                            DMI_SBADDRESS0: begin
                                if (ENABLE_SBA) begin
                                    if (sba_busy) begin
                                        sbbusyerror_q <= 1'b1;
                                    end else begin
                                        sbaddress_q <= dmi_data_i;
                                    end
                                end
                            end
                            DMI_SBDATA0: begin
                                if (ENABLE_SBA) begin
                                    if (sba_busy) begin
                                        sbbusyerror_q <= 1'b1;
                                    end else begin
                                        sbdata_q <= dmi_data_i;
                                    end
                                end
                            end
                            default: ;
                        endcase
                    end
                    default: dmi_resp_op_o <= 2'b10;
                endcase
            end

            // An access starts only when no error is pending; a bad size or
            // alignment is itself an error and starts nothing.
            if (ENABLE_SBA && (sba_trigger_read || sba_trigger_write) &&
                sberror_q == SBERROR_NONE && !sbbusyerror_q) begin
                if (sba_cmd_bad_size) begin
                    sberror_q <= SBERROR_SIZE;
                end else if (sba_cmd_misaligned) begin
                    sberror_q <= SBERROR_ALIGNMENT;
                end else begin
                    sba_state_q <= SBA_REQUEST;
                    sba_write_q <= sba_trigger_write;
                    sba_size_q <= sbaccess_q[1:0];
                end
            end
        end
    end
endmodule
