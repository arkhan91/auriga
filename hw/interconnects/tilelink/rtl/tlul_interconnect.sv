// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// TileLink-UL crossbar.
//
// Each host decodes its own address against the device windows. Every device has
// an independent round-robin arbiter, so transfers from different hosts to
// different devices proceed in parallel. The fabric keeps the single-beat,
// single-outstanding profile used by every Auriga host and device:
//
//   * a host has at most one request in flight; it is stalled until its
//     response has been accepted, so responses return in order;
//   * a device has at most one request in flight; it is not granted again until
//     its response has been accepted by the owning host;
//   * a request whose address matches no device, or more than one device, is
//     answered by the fabric with a denied response and never reaches a device.
//
// Request and data paths are combinational pass-through; the fabric adds no
// pipeline latency. It assumes `a_ready` of a device does not depend on `a_valid`.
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

    initial begin
        if (NUM_MASTERS < 1 || NUM_MASTERS > 16)
            $fatal(1, "TileLink fabric supports 1 to 16 masters");
        if (NUM_SLAVES < 1 || NUM_SLAVES > 16)
            $fatal(1, "TileLink fabric supports 1 to 16 devices");
    end

    // Host-side decode results, consumed by the device arbiters.
    logic [NUM_SLAVES-1:0]         m_select [NUM_MASTERS]; // host wants exactly this device
    logic [NUM_MASTERS-1:0]        m_to_error;             // unmapped or ambiguous address
    logic [NUM_MASTERS-1:0]        m_busy;                 // host owns an outstanding request
    logic [NUM_MASTERS-1:0]        m_accept;               // request accepted this cycle

    // Device-side arbitration results, consumed by the hosts.
    logic [NUM_SLAVES-1:0]         d_grant_valid;
    logic [MASTER_INDEX_WIDTH-1:0] d_grant_index [NUM_SLAVES];
    logic [NUM_SLAVES-1:0]         d_grant_to [NUM_MASTERS]; // device d granted this host
    logic [NUM_SLAVES-1:0]         d_a_ready;
    logic [NUM_SLAVES-1:0]         d_busy;
    logic [MASTER_INDEX_WIDTH-1:0] d_owner [NUM_SLAVES];

    for (genvar device = 0; device < NUM_SLAVES; device++) begin : gen_device_view
        assign d_a_ready[device] = device_i[device].a_ready;
    end

    // ------------------------------------------------------------------
    // Hosts: address decode, error responder, response routing
    // ------------------------------------------------------------------
    for (genvar master = 0; master < NUM_MASTERS; master++) begin : gen_host
        logic [NUM_SLAVES-1:0]         match;
        logic [DEVICE_INDEX_WIDTH-1:0] target;
        logic                          single_hit;
        logic                          request;
        logic                          busy_q;
        logic                          error_q;
        logic [DEVICE_INDEX_WIDTH-1:0] device_q;
        tl_d_chan_t                    error_resp_d;
        tl_d_chan_t                    error_resp_q;
        logic                          granted_ready;
        logic                          a_ready;

        always_comb begin
            int unsigned hits;
            hits = 0;
            target = '0;
            match = '0;
            for (int device = 0; device < NUM_SLAVES; device++) begin
                match[device] =
                    (host_i[master].a.address & slave_mask_i[device]) ==
                    (slave_base_i[device] & slave_mask_i[device]);
                if (match[device]) begin
                    if (hits == 0)
                        target = DEVICE_INDEX_WIDTH'(device);
                    hits++;
                end
            end
            single_hit = (hits == 1);
        end

        assign request = host_i[master].a_valid && !busy_q;
        assign m_select[master] = (request && single_hit) ? match : '0;
        assign m_to_error[master] = request && !single_hit;
        assign m_busy[master] = busy_q;

        // Requests that reach no device are answered with a denied response.
        always_comb begin
            error_resp_d = '0;
            error_resp_d.opcode = (host_i[master].a.opcode == TL_A_GET) ?
                                  TL_D_ACCESS_ACK_DATA : TL_D_ACCESS_ACK;
            error_resp_d.size = host_i[master].a.size;
            error_resp_d.source = host_i[master].a.source;
            error_resp_d.denied = 1'b1;
        end

        always_comb begin
            granted_ready = 1'b0;
            for (int device = 0; device < NUM_SLAVES; device++)
                if (d_grant_to[master][device] && d_a_ready[device])
                    granted_ready = 1'b1;
        end

        assign a_ready = granted_ready || m_to_error[master];
        assign m_accept[master] = host_i[master].a_valid && a_ready;

        always_comb begin
            host_o[master] = '0;
            host_o[master].a_ready = a_ready;
            if (busy_q) begin
                if (error_q) begin
                    host_o[master].d_valid = 1'b1;
                    host_o[master].d = error_resp_q;
                end else begin
                    host_o[master].d_valid = device_i[device_q].d_valid;
                    host_o[master].d = device_i[device_q].d;
                end
            end
        end

        always_ff @(posedge clk_i or negedge arst_ni) begin
            if (!arst_ni) begin
                busy_q <= 1'b0;
                error_q <= 1'b0;
                device_q <= '0;
                error_resp_q <= '0;
            end else if (m_accept[master]) begin
                busy_q <= 1'b1;
                error_q <= m_to_error[master];
                device_q <= target;
                error_resp_q <= error_resp_d;
            end else if (busy_q && host_o[master].d_valid && host_i[master].d_ready) begin
                busy_q <= 1'b0;
                error_q <= 1'b0;
            end
        end
    end

    // ------------------------------------------------------------------
    // Devices: round-robin arbitration, request forwarding, ownership
    // ------------------------------------------------------------------
    for (genvar device = 0; device < NUM_SLAVES; device++) begin : gen_device
        logic [NUM_MASTERS-1:0]        request;
        logic [MASTER_INDEX_WIDTH-1:0] grant_index;
        logic                          grant_valid;
        logic                          accept;
        logic                          busy_q;
        logic                          lock_q;
        logic [MASTER_INDEX_WIDTH-1:0] owner_q;
        logic [MASTER_INDEX_WIDTH-1:0] lock_index_q;
        logic [MASTER_INDEX_WIDTH-1:0] rr_q;

        for (genvar master = 0; master < NUM_MASTERS; master++) begin : gen_request
            assign request[master] = m_select[master][device];
            assign d_grant_to[master][device] =
                grant_valid && (grant_index == MASTER_INDEX_WIDTH'(master));
        end

        // A grant that was not accepted is held so the request seen by the
        // device stays stable until its a_ready arrives.
        always_comb begin
            int unsigned candidate;
            logic        found;
            grant_valid = 1'b0;
            grant_index = '0;
            found = 1'b0;
            candidate = 0;
            if (!busy_q) begin
                if (lock_q && request[lock_index_q]) begin
                    grant_valid = 1'b1;
                    grant_index = lock_index_q;
                end else begin
                    for (int offset = 0; offset < NUM_MASTERS; offset++) begin
                        candidate = (int'(rr_q) + offset) % NUM_MASTERS;
                        if (!found && request[candidate]) begin
                            found = 1'b1;
                            grant_valid = 1'b1;
                            grant_index = MASTER_INDEX_WIDTH'(candidate);
                        end
                    end
                end
            end
        end

        assign accept = grant_valid && d_a_ready[device];
        assign d_grant_valid[device] = grant_valid;
        assign d_grant_index[device] = grant_index;
        assign d_busy[device] = busy_q;
        assign d_owner[device] = owner_q;

        always_comb begin
            device_o[device] = '0;
            device_o[device].a_valid = grant_valid;
            if (grant_valid)
                device_o[device].a = host_i[grant_index].a;
            if (busy_q)
                device_o[device].d_ready = host_i[owner_q].d_ready;
        end

        always_ff @(posedge clk_i or negedge arst_ni) begin
            if (!arst_ni) begin
                busy_q <= 1'b0;
                lock_q <= 1'b0;
                owner_q <= '0;
                lock_index_q <= '0;
                rr_q <= '0;
            end else if (accept) begin
                busy_q <= 1'b1;
                lock_q <= 1'b0;
                owner_q <= grant_index;
                rr_q <= MASTER_INDEX_WIDTH'(
                    (int'(grant_index) == NUM_MASTERS - 1) ? 0 : int'(grant_index) + 1);
            end else begin
                if (busy_q && device_i[device].d_valid && device_o[device].d_ready)
                    busy_q <= 1'b0;
                lock_q <= grant_valid;
                lock_index_q <= grant_index;
            end
        end
    end
endmodule : tlul_interconnect
