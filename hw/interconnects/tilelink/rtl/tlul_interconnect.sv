// SPDX-License-Identifier: MIT
// Copyright (c) 2026 arkhan91
module tlul_interconnect #(
    parameter int unsigned NUM_MASTERS = 2,
    parameter int unsigned NUM_SLAVES = 4
) (
    input  logic                         clk_i,
    input  logic                         arst_ni,
    input  logic [31:0]                  slave_base_i [NUM_SLAVES],
    input  logic [31:0]                  slave_mask_i [NUM_SLAVES],
    input  tlul_pkg::tl_h2d_t            host_i [NUM_MASTERS],
    output tlul_pkg::tl_d2h_t            host_o [NUM_MASTERS],
    output tlul_pkg::tl_h2d_t            device_o [NUM_SLAVES],
    input  tlul_pkg::tl_d2h_t            device_i [NUM_SLAVES]
);
    import tlul_pkg::*;

    localparam int unsigned MASTER_INDEX_WIDTH =
        (NUM_MASTERS <= 1) ? 1 : $clog2(NUM_MASTERS);
    localparam int unsigned DEVICE_INDEX_WIDTH =
        (NUM_SLAVES <= 1) ? 1 : $clog2(NUM_SLAVES);

    logic busy_q;
    logic error_q;
    logic [MASTER_INDEX_WIDTH-1:0] rr_master_q;
    logic [MASTER_INDEX_WIDTH-1:0] owner_master_q;
    logic [DEVICE_INDEX_WIDTH-1:0] owner_device_q;
    tl_d_chan_t error_response_q;
    integer selected_master;
    integer selected_device;
    integer match_count;
    integer candidate;
    logic master_found;
    logic address_found;
    logic selected_a_ready;

    initial begin
        if (NUM_MASTERS < 1 || NUM_MASTERS > 16)
            $fatal(1, "TileLink fabric supports 1 to 16 masters");
        if (NUM_SLAVES < 1 || NUM_SLAVES > 16)
            $fatal(1, "TileLink fabric supports 1 to 16 devices");
    end

    always_comb begin
        selected_master = 0;
        master_found = 1'b0;
        for (int offset = 0; offset < NUM_MASTERS; offset++) begin
            candidate = (int'(rr_master_q) + offset) % NUM_MASTERS;
            if (!master_found && host_i[candidate].a_valid) begin
                selected_master = candidate;
                master_found = 1'b1;
            end
        end

        selected_device = 0;
        match_count = 0;
        address_found = 1'b0;
        if (master_found) begin
            for (int device_index = 0; device_index < NUM_SLAVES; device_index++) begin
                if ((host_i[selected_master].a.address & slave_mask_i[device_index]) ==
                    (slave_base_i[device_index] & slave_mask_i[device_index])) begin
                    if (!address_found)
                        selected_device = device_index;
                    address_found = 1'b1;
                    match_count++;
                end
            end
        end

        selected_a_ready = 1'b0;
        for (int master_index = 0; master_index < NUM_MASTERS; master_index++)
            host_o[master_index] = '0;
        for (int device_index = 0; device_index < NUM_SLAVES; device_index++)
            device_o[device_index] = '0;

        if (!busy_q && master_found) begin
            if (match_count == 1) begin
                device_o[selected_device].a_valid = host_i[selected_master].a_valid;
                device_o[selected_device].a = host_i[selected_master].a;
                selected_a_ready = device_i[selected_device].a_ready;
            end else begin
                selected_a_ready = 1'b1;
            end
            host_o[selected_master].a_ready = selected_a_ready;
        end

        if (busy_q) begin
            if (error_q) begin
                host_o[owner_master_q].d_valid = 1'b1;
                host_o[owner_master_q].d = error_response_q;
            end else begin
                host_o[owner_master_q].d_valid = device_i[owner_device_q].d_valid;
                host_o[owner_master_q].d = device_i[owner_device_q].d;
                device_o[owner_device_q].d_ready = host_i[owner_master_q].d_ready;
            end
        end
    end

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            busy_q <= 1'b0;
            error_q <= 1'b0;
            rr_master_q <= '0;
            owner_master_q <= '0;
            owner_device_q <= '0;
            error_response_q <= '0;
        end else begin
            if (!busy_q && master_found && selected_a_ready) begin
                busy_q <= 1'b1;
                error_q <= (match_count != 1);
                owner_master_q <= MASTER_INDEX_WIDTH'(selected_master);
                owner_device_q <= DEVICE_INDEX_WIDTH'(selected_device);
                rr_master_q <= MASTER_INDEX_WIDTH'(
                    (selected_master == NUM_MASTERS - 1) ? 0 : selected_master + 1
                );
                if (match_count != 1) begin
                    error_response_q <= '0;
                    error_response_q.opcode <= (host_i[selected_master].a.opcode == TL_A_GET) ?
                                                TL_D_ACCESS_ACK_DATA : TL_D_ACCESS_ACK;
                    error_response_q.size <= host_i[selected_master].a.size;
                    error_response_q.source <= host_i[selected_master].a.source;
                    error_response_q.denied <= 1'b1;
                end
            end else if (busy_q && host_o[owner_master_q].d_valid &&
                         host_i[owner_master_q].d_ready) begin
                busy_q <= 1'b0;
                error_q <= 1'b0;
            end
        end
    end
endmodule
