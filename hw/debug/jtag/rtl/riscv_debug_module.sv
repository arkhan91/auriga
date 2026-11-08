/*
MIT License

Copyright (c) 2020 arkhan91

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
SOFTWARE.
*/
module riscv_debug_module (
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
    output logic        hart_gpr_we_o,
    output logic [4:0]  hart_gpr_addr_o,
    output logic [31:0] hart_gpr_wdata_o,
    input  logic [31:0] hart_gpr_rdata_i
);
    localparam logic [6:0] DMI_DATA0      = 7'h10;
    localparam logic [6:0] DMI_ABSTRACTCS = 7'h16;
    localparam logic [6:0] DMI_COMMAND    = 7'h17;
    localparam logic [6:0] DMI_DMCONTROL  = 7'h20;
    localparam logic [6:0] DMI_DMSTATUS   = 7'h21;
    localparam logic [6:0] DMI_HARTINFO   = 7'h22;
    localparam logic [15:0] REGNO_DCSR    = 16'h07B0;
    localparam logic [15:0] REGNO_DPC     = 16'h07B1;
    localparam logic [15:0] REGNO_GPR0    = 16'h1000;
    localparam logic [15:0] REGNO_GPR31   = 16'h101F;

    logic dmactive_q;
    logic haltreq_q;
    logic resumeack_q;
    logic [31:0] data0_q;
    logic [2:0] cmderr_q;
    logic [31:0] dpc_q;
    logic hart_halted_prev_q;
    logic [4:0] gpr_addr_q;

    assign hart_halt_req_o = dmactive_q && haltreq_q;
    assign hart_resume_pc_o = dpc_q;
    assign hart_gpr_addr_o =
        (dmi_req_i && dmi_addr_i == DMI_COMMAND &&
         dmi_op_i == 2'b10 && dmi_data_i[16] &&
         dmi_data_i[15:0] >= REGNO_GPR0 &&
         dmi_data_i[15:0] <= REGNO_GPR31) ?
        dmi_data_i[4:0] : gpr_addr_q;

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            dmactive_q <= 1'b0;
            haltreq_q <= 1'b0;
            resumeack_q <= 1'b0;
            data0_q <= '0;
            cmderr_q <= '0;
            dpc_q <= '0;
            hart_halted_prev_q <= 1'b0;
            gpr_addr_q <= '0;
            hart_resume_o <= 1'b0;
            hart_gpr_we_o <= 1'b0;
            hart_gpr_wdata_o <= '0;
            dmi_resp_valid_o <= 1'b0;
            dmi_resp_op_o <= 2'b00;
            dmi_resp_data_o <= '0;
        end else begin
            hart_halted_prev_q <= hart_halted_i;
            hart_resume_o <= 1'b0;
            hart_gpr_we_o <= 1'b0;
            dmi_resp_valid_o <= 1'b0;

            if (hart_halted_i && !hart_halted_prev_q)
                dpc_q <= {hart_pc_i[31:2], 2'b00};
            if (hart_halted_i && haltreq_q)
                haltreq_q <= 1'b0;

            if (dmi_req_i) begin
                dmi_resp_valid_o <= 1'b1;
                dmi_resp_op_o <= 2'b00;
                dmi_resp_data_o <= '0;

                case (dmi_op_i)
                    2'b01: begin
                        case (dmi_addr_i)
                            DMI_DATA0: dmi_resp_data_o <= data0_q;
                            DMI_ABSTRACTCS: begin
                                dmi_resp_data_o <= 32'h0000_0001;
                                dmi_resp_data_o[10:8] <= cmderr_q;
                            end
                            DMI_COMMAND: dmi_resp_data_o <= '0;
                            DMI_DMCONTROL: begin
                                dmi_resp_data_o <= '0;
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
                            DMI_HARTINFO: dmi_resp_data_o <= 32'h0000_0001;
                            default: begin
                                dmi_resp_op_o <= 2'b10;
                            end
                        endcase
                    end
                    2'b10: begin
                        case (dmi_addr_i)
                            DMI_DATA0: data0_q <= dmi_data_i;
                            DMI_ABSTRACTCS: begin
                                if (dmi_data_i[10:8] != 3'b000)
                                    cmderr_q <= 3'b000;
                            end
                            DMI_COMMAND: begin
                                if (dmi_data_i[31:24] != 8'd0 ||
                                    dmi_data_i[23] ||
                                    dmi_data_i[22:20] != 3'd2 ||
                                    dmi_data_i[19] ||
                                    !dmi_data_i[17] ||
                                    dmi_data_i[18] ||
                                    !hart_halted_i) begin
                                    cmderr_q <= !hart_halted_i ? 3'd4 : 3'd2;
                                end else if (cmderr_q != 3'b000) begin
                                    cmderr_q <= cmderr_q;
                                end else if (dmi_data_i[15:0] >= REGNO_GPR0 &&
                                             dmi_data_i[15:0] <= REGNO_GPR31) begin
                                    gpr_addr_q <= dmi_data_i[4:0];
                                    if (dmi_data_i[16]) begin
                                        hart_gpr_we_o <= 1'b1;
                                        hart_gpr_wdata_o <= data0_q;
                                    end else begin
                                        data0_q <= hart_gpr_rdata_i;
                                    end
                                end else if (dmi_data_i[15:0] == REGNO_DPC) begin
                                    if (dmi_data_i[16])
                                        dpc_q <= {data0_q[31:2], 2'b00};
                                    else
                                        data0_q <= dpc_q;
                                end else if (dmi_data_i[15:0] == REGNO_DCSR &&
                                             !dmi_data_i[16]) begin
                                    data0_q <= 32'h4000_0000 |
                                               (hart_halted_i ? 32'h0000_00C0 : 32'b0) |
                                               (hart_halted_i ? 32'h0000_0003 : 32'b0);
                                end else begin
                                    cmderr_q <= 3'd2;
                                end
                            end
                            DMI_DMCONTROL: begin
                                dmactive_q <= dmi_data_i[0];
                                if (!dmi_data_i[0]) begin
                                    haltreq_q <= 1'b0;
                                    resumeack_q <= 1'b0;
                                    if (hart_halted_i)
                                        hart_resume_o <= 1'b1;
                                end else begin
                                    if (dmi_data_i[31])
                                        haltreq_q <= 1'b1;
                                    if (dmi_data_i[30]) begin
                                        if (hart_halted_i) begin
                                            hart_resume_o <= 1'b1;
                                            resumeack_q <= 1'b1;
                                        end
                                    end else begin
                                        resumeack_q <= 1'b0;
                                    end
                                end
                            end
                            default: dmi_resp_op_o <= 2'b10;
                        endcase
                    end
                    default: dmi_resp_op_o <= 2'b10;
                endcase
            end
        end
    end
endmodule
