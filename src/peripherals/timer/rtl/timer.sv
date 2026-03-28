// File: timer.sv
module timer (
    input logic clk,
    input logic reset,
    apb_if apb_if,
    output logic timer_interrupt
);

    logic [31:0] timer_count;
    logic [31:0] timer_compare;
    logic timer_enable;

    always_ff @(posedge clk or posedge reset) begin
        if (reset) begin
            timer_count <= 32'b0;
            timer_compare <= 32'b0;
            timer_enable <= 1'b0;
            timer_interrupt <= 1'b0;
            apb_if.pready <= 1'b1;
        end else begin
            if (apb_if.psel && apb_if.penable && apb_if.pwrite) begin
                case (apb_if.paddr)
                    32'h0000_2000: timer_count <= apb_if.pwdata;
                    32'h0000_2004: timer_compare <= apb_if.pwdata;
                    32'h0000_2008: timer_enable <= apb_if.pwdata[0];
                endcase
                apb_if.pready <= 1'b1;
            end else begin
                apb_if.pready <= 1'b1;
            end
            if (timer_enable) begin
                timer_count <= timer_count + 1;
                if (timer_count == timer_compare)
                    timer_interrupt <= 1'b1;
                else
                    timer_interrupt <= 1'b0;
            end
        end
    end

    assign apb_if.prdata = (apb_if.paddr == 32'h0000_2000) ? timer_count :
                          (apb_if.paddr == 32'h0000_2004) ? timer_compare :
                          (apb_if.paddr == 32'h0000_2008) ? {31'b0, timer_enable} : 32'b0;

endmodule
