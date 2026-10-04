module arbiter #(
    parameter int NUM_MASTERS = 2
)(
    input  logic [NUM_MASTERS-1:0] request,
    output logic [NUM_MASTERS-1:0] grant
);

    // Simple round-robin arbiter
    integer last_grant = 0;

    always_comb begin
        grant = '0; // Default no grants
        for (int i = 0; i < NUM_MASTERS; i++) begin
            if (request[(last_grant + i) % NUM_MASTERS]) begin
                grant[(last_grant + i) % NUM_MASTERS] = 1'b1;
                last_grant = (last_grant + i) % NUM_MASTERS;
                break;
            end
        end
    end

endmodule
