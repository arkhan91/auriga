// SPDX-License-Identifier: MIT
// Copyright (c) 2026 arkhan91
/*
FIRST in FIRST OUT.
SAME CLK DOMAIN
*/

module fifo_scd  #(
    parameter int unsigned WIDTH = 32,
    parameter int unsigned DEPTH = 16,
    parameter int unsigned ALMOST_FULL  = DEPTH - 1,
    parameter int unsigned ALMOST_EMTPY = 1
)(
    input  logic               wclk_i,
    input  logic               warst_ni,
    input  logic  [WIDTH-1:0]  wdata_i,
    input  logic               wen_i,
    output logic               full_o,
    output logic               fifo_almost_full_o,  
    output logic               overflow_o,  

       
    input  logic               rclk_i,
    input  logic               rarst_ni,
    input  logic               ren_i,
    output logic  [WIDTH-1:0]  rdata_o,
    output logic               empty_o,
    output logic               fifo_almost_empty_o,
    output logic               underflow_o
);

/*
Gray counter converision
ASYNC FF
*/ 
logic [DEPTH-1:0] rptr,wptr;
typedef enum logic [1:0] { stEmpty,stFull,stStill_free} state_t;
state_t cstate,nstate;
logic wptr_en,rptr_en;


always_ff @(posedge wclk_i or negedge warst_ni) begin
    if (!warst_ni) begin
        cstate <= stEmpty;
    end else begin
        cstate <= nstate;
    end
end


always_comb begin
    nstate = cstate;
    wptr_en = 1'b0;
    rptr_en = 1'b0;
    case (cstate)
        stEmpty: begin
            if (wen_i) begin
                nstate = stStill_free;
                wptr_en = 1'b1;
            end
        end
        stStill_free: begin
            wptr_en = wen_i;
            rptr_en = ren_i;
            if (wptr == $unsigned(DEPTH-1))
                nstate = stFull;
            else if (rptr == $unsigned(DEPTH-1))
                nstate = stEmpty;
        end
        stFull: begin
            if (ren_i)
                nstate = stStill_free;
        end
    endcase
end

always_ff @(posedge wclk_i or negedge warst_ni) begin
    if (!warst_ni) begin
        wptr <= '0;
        rptr <= '0;
    end else begin
        rptr <= (rptr_en && rptr == $unsigned(DEPTH-1)) ? '0 : (rptr_en ? rptr + 1 : rptr);
        wptr <= (wptr_en && wptr == $unsigned(DEPTH-1)) ? '0 : (wptr_en ? wptr + 1 : wptr);
    end
end

assign full_o = cstate == stFull;
assign empty_o = cstate == stEmpty;
endmodule