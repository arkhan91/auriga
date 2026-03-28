// File: gpio.sv
module gpio (
    input logic clk,
    input logic reset,
    apb_if apb_if,
    output logic [31:0] gpio_out
);

    logic [31:0] gpio_reg;

    always_ff @(posedge clk or posedge reset) begin
        if (reset) begin
            gpio_reg <= 32'b0;
            apb_if.pready <= 1'b1;
        end else if (apb_if.psel && apb_if.penable && apb_if.pwrite) begin
            gpio_reg <= apb_if.pwdata;
            apb_if.pready <= 1'b1;
        end else begin
            apb_if.pready <= 1'b1;
        end
    end

    assign apb_if.prdata = gpio_reg;
    assign gpio_out = gpio_reg;

endmodule
