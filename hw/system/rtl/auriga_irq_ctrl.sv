// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Platform interrupt controller (PLIC-style) with one output for the core's
// machine external interrupt.
//
// Sources are numbered 1..NUM_SOURCES; source n is bit n-1 of every bit-vector
// register and `sources_i[n-1]`. Each source has a gateway:
//
//   level    pending is set while the line is high and the source is not being
//            serviced; after COMPLETE, a line that is still high pends again.
//   edge     pending is set on every rising edge of the line, also while the
//            source is being serviced, so no event is lost.
//
// The output is high while an enabled source is pending with a priority above
// the threshold. CLAIM returns the highest-priority such source (lowest number
// on a tie), clears its pending bit and marks it in service; the handler writes
// the number back to COMPLETE when done. A claim that returns 0 means nothing
// is pending, which a handler must tolerate (for example after a late acknowledge).
//
// Register map (offsets are the source of truth for hw/auriga/data/auriga_soc.json):
//
//   0x000 PENDING      RO    pending sources
//   0x004 ENABLE       RW    enabled sources (resets to 0)
//   0x008 TRIGGER      RW    1 = edge-triggered, 0 = level-triggered (resets to 0)
//   0x00C THRESHOLD    RW    [3:0], sources need priority > threshold (resets to 0)
//   0x010 CLAIM        R     claim: source number or 0
//                      W     complete: source number (out-of-range values are ignored)
//   0x014 ACTIVE       RO    sources claimed and not yet completed
//   0x018 PENDING_SET  WO    write 1 to pend sources from software
//   0x080 + 4*(n-1)    PRIORITY[n]  RW  [3:0], resets to 1; 0 disables the source
//
// Writes to read-only registers and accesses to unmapped offsets are denied.
module auriga_irq_ctrl #(
    parameter int unsigned NUM_SOURCES = 8
) (
    input  logic                    clk_i,
    input  logic                    arst_ni,
    input  tlul_pkg::tl_h2d_t       host_i,
    output tlul_pkg::tl_d2h_t       device_o,
    input  logic [NUM_SOURCES-1:0]  sources_i,
    output logic                    irq_o
);
    localparam logic [11:0] OFF_PENDING     = 12'h000;
    localparam logic [11:0] OFF_ENABLE      = 12'h004;
    localparam logic [11:0] OFF_TRIGGER     = 12'h008;
    localparam logic [11:0] OFF_THRESHOLD   = 12'h00C;
    localparam logic [11:0] OFF_CLAIM       = 12'h010;
    localparam logic [11:0] OFF_ACTIVE      = 12'h014;
    localparam logic [11:0] OFF_PENDING_SET = 12'h018;
    localparam logic [11:0] OFF_PRIORITY    = 12'h080;

    initial begin
        if (NUM_SOURCES < 1 || NUM_SOURCES > 31)
            $fatal(1, "auriga_irq_ctrl supports 1 to 31 sources");
    end

    localparam int unsigned IndexWidth = (NUM_SOURCES <= 1) ? 1 : $clog2(NUM_SOURCES);

    logic        reg_we;
    logic        reg_re;
    logic [11:0] reg_addr;
    logic [31:0] reg_wdata;
    logic [3:0]  reg_be;
    logic [31:0] reg_rdata;
    logic        reg_error;

    logic [NUM_SOURCES-1:0] pending_q;
    logic [NUM_SOURCES-1:0] active_q;
    logic [NUM_SOURCES-1:0] enable_q;
    logic [NUM_SOURCES-1:0] edge_mode_q;
    logic [NUM_SOURCES-1:0] source_q;
    logic [3:0]             threshold_q;
    logic [3:0]             priority_q [NUM_SOURCES];

    logic [NUM_SOURCES-1:0] candidate;
    logic [NUM_SOURCES-1:0] claim_mask;
    logic [NUM_SOURCES-1:0] gateway_set;
    logic [NUM_SOURCES-1:0] software_pend;
    logic [NUM_SOURCES-1:0] pending_d;
    logic                   claim_valid;
    logic [4:0]             claim_id;
    logic [3:0]             claim_priority;

    logic                   priority_index_valid;
    logic [IndexWidth-1:0]  priority_index;
    logic [IndexWidth-1:0]  claim_index;
    logic [IndexWidth-1:0]  complete_index;
    logic                   claim_fire;
    logic                   complete_fire;
    logic                   write_ok;

    tlul_reg_adapter #(
        .ADDR_WIDTH(12)
    ) u_adapter (
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .host_i(host_i),
        .device_o(device_o),
        .reg_we_o(reg_we),
        .reg_re_o(reg_re),
        .reg_addr_o(reg_addr),
        .reg_wdata_o(reg_wdata),
        .reg_be_o(reg_be),
        .reg_rdata_i(reg_rdata),
        .reg_error_i(reg_error)
    );

    // Sources that may interrupt now, and the best of them.
    always_comb begin
        for (int source = 0; source < NUM_SOURCES; source++)
            candidate[source] = pending_q[source] && enable_q[source] &&
                                (priority_q[source] > threshold_q);

        claim_valid = 1'b0;
        claim_id = 5'd0;
        claim_priority = 4'd0;
        for (int source = 0; source < NUM_SOURCES; source++) begin
            if (candidate[source] && (!claim_valid || priority_q[source] > claim_priority)) begin
                claim_valid = 1'b1;
                claim_id = 5'(source + 1);
                claim_priority = priority_q[source];
            end
        end
    end

    assign claim_index = IndexWidth'(claim_id - 5'd1);
    assign complete_index = IndexWidth'(reg_wdata[4:0] - 5'd1);
    assign irq_o = |candidate;

    // Priority register index decode: OFF_PRIORITY + 4 * (n - 1)
    always_comb begin
        priority_index_valid = 1'b0;
        priority_index = '0;
        if (reg_addr >= OFF_PRIORITY &&
            reg_addr < OFF_PRIORITY + 12'(4 * NUM_SOURCES)) begin
            priority_index_valid = 1'b1;
            priority_index = IndexWidth'((reg_addr - OFF_PRIORITY) >> 2);
        end
    end

    always_comb begin
        reg_rdata = 32'b0;
        reg_error = 1'b0;
        if (priority_index_valid) begin
            reg_rdata[3:0] = priority_q[priority_index];
        end else begin
            case (reg_addr)
                OFF_PENDING: begin
                    reg_rdata[NUM_SOURCES-1:0] = pending_q;
                    reg_error = reg_we;
                end
                OFF_ENABLE: reg_rdata[NUM_SOURCES-1:0] = enable_q;
                OFF_TRIGGER: reg_rdata[NUM_SOURCES-1:0] = edge_mode_q;
                OFF_THRESHOLD: reg_rdata[3:0] = threshold_q;
                OFF_CLAIM: reg_rdata[4:0] = claim_valid ? claim_id : 5'd0;
                OFF_ACTIVE: begin
                    reg_rdata[NUM_SOURCES-1:0] = active_q;
                    reg_error = reg_we;
                end
                OFF_PENDING_SET: reg_error = reg_re;
                default: reg_error = 1'b1;
            endcase
        end
    end

    assign write_ok = reg_we && !reg_error;
    assign claim_fire = reg_re && !reg_error && (reg_addr == OFF_CLAIM) && claim_valid;
    assign complete_fire = write_ok && (reg_addr == OFF_CLAIM) && reg_be[0];

    // Gateways and pending update. A level source being claimed in this cycle does
    // not pend again; an edge arriving in the claim cycle is kept for the next claim.
    always_comb begin
        claim_mask = '0;
        if (claim_fire)
            claim_mask[claim_index] = 1'b1;
        software_pend = '0;
        if (write_ok && reg_addr == OFF_PENDING_SET && reg_be[0])
            software_pend = reg_wdata[NUM_SOURCES-1:0];
        for (int source = 0; source < NUM_SOURCES; source++) begin
            if (edge_mode_q[source])
                gateway_set[source] = sources_i[source] && !source_q[source];
            else
                gateway_set[source] = sources_i[source] && !active_q[source] &&
                                      !claim_mask[source];
        end
        pending_d = (pending_q & ~claim_mask) | gateway_set | software_pend;
    end

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            pending_q <= '0;
            active_q <= '0;
            enable_q <= '0;
            edge_mode_q <= '0;
            source_q <= '0;
            threshold_q <= '0;
            for (int source = 0; source < NUM_SOURCES; source++)
                priority_q[source] <= 4'd1;
        end else begin
            source_q <= sources_i;
            pending_q <= pending_d;

            // Claim moves a source into service; complete returns it
            if (claim_fire)
                active_q[claim_index] <= 1'b1;
            if (complete_fire && reg_wdata[4:0] >= 5'd1 &&
                reg_wdata[4:0] <= 5'(NUM_SOURCES))
                active_q[complete_index] <= 1'b0;

            if (write_ok && reg_be[0]) begin
                case (reg_addr)
                    OFF_ENABLE: enable_q <= reg_wdata[NUM_SOURCES-1:0];
                    OFF_TRIGGER: edge_mode_q <= reg_wdata[NUM_SOURCES-1:0];
                    OFF_THRESHOLD: threshold_q <= reg_wdata[3:0];
                    default: if (priority_index_valid)
                        priority_q[priority_index] <= reg_wdata[3:0];
                endcase
            end
        end
    end
endmodule : auriga_irq_ctrl
