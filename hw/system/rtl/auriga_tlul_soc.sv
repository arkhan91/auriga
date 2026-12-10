// SPDX-License-Identifier: MIT
// Copyright (c) 2026 arkhan91
module auriga_tlul_soc #(
    parameter int unsigned NUM_DMA_MASTERS = 1,
    parameter int unsigned NUM_DEVICES = 4,
    parameter int unsigned NUM_DMA_PORTS =
        (NUM_DMA_MASTERS == 0) ? 1 : NUM_DMA_MASTERS,
    parameter bit ENABLE_DCACHE = 1'b0,
    parameter int unsigned DCACHE_SIZE_BYTES = 256,
    parameter int unsigned DCACHE_LINE_WORDS = 4,
    parameter logic [31:0] CRU_BASE_ADDR = 32'hF000_0000,
    parameter logic [31:0] CRU_ADDR_MASK = 32'hFFFF_F000
) (
    input  logic                       clk_i,
    input  logic                       arst_ni,
    input  logic                       jtag_tck_i,
    input  logic                       jtag_tms_i,
    input  logic                       jtag_tdi_i,
    input  logic                       jtag_trst_ni,
    output logic                       jtag_tdo_o,
    output logic                       jtag_tdo_oe_o,
    output logic                       debug_halted_o,
    output logic                       system_reset_ni_o,
    output logic                       core_reset_ni_o,
    output logic                       peripheral_reset_ni_o,
    output logic                       peripheral_clock_enable_o,
    output logic                       instruction_access_error_o,
    output logic                       data_access_error_o,
    input  logic [31:0]                device_base_i [NUM_DEVICES],
    input  logic [31:0]                device_mask_i [NUM_DEVICES],
    input  tlul_pkg::tl_h2d_t          dma_host_i [NUM_DMA_PORTS],
    output tlul_pkg::tl_d2h_t          dma_host_o [NUM_DMA_PORTS],
    output tlul_pkg::tl_h2d_t          device_host_o [NUM_DEVICES],
    input  tlul_pkg::tl_d2h_t          device_host_i [NUM_DEVICES]
);
    localparam int unsigned NUM_HOSTS = NUM_DMA_MASTERS + 2;
    localparam int unsigned NUM_FABRIC_DEVICES = NUM_DEVICES + 1;

    logic inst_req;
    logic inst_grant;
    logic [31:0] inst_addr;
    logic [31:0] inst_data;
    logic inst_valid;
    logic inst_error;

    logic data_req;
    logic data_grant;
    logic [31:0] data_addr;
    logic [31:0] data_rdata;
    logic [31:0] data_wdata;
    logic [3:0] data_wstrb;
    logic data_valid;
    logic data_read;
    logic data_write;
    logic data_error;

    tlul_pkg::tl_h2d_t inst_tl;
    tlul_pkg::tl_d2h_t inst_tl_rsp;
    tlul_pkg::tl_h2d_t direct_data_tl;
    tlul_pkg::tl_d2h_t direct_data_rsp;
    tlul_pkg::tl_h2d_t cache_tl;
    tlul_pkg::tl_d2h_t cache_tl_rsp;
    tlul_pkg::tl_h2d_t host_i [NUM_HOSTS];
    tlul_pkg::tl_d2h_t host_o [NUM_HOSTS];
    tlul_pkg::tl_h2d_t fabric_device_host [NUM_FABRIC_DEVICES];
    tlul_pkg::tl_d2h_t fabric_device_rsp [NUM_FABRIC_DEVICES];
    logic [31:0] fabric_device_base [NUM_FABRIC_DEVICES];
    logic [31:0] fabric_device_mask [NUM_FABRIC_DEVICES];
    tlul_pkg::tl_h2d_t cru_host;
    tlul_pkg::tl_d2h_t cru_rsp;
    logic cache_ready;
    logic cache_error;
    logic [31:0] cache_rdata;
    logic [31:0] bridge_data_addr;
    logic [31:0] bridge_data_wdata;
    logic [3:0] bridge_data_wstrb;
    logic bridge_data_req;
    logic bridge_data_read;
    logic bridge_data_write;
    logic bridge_data_grant;
    logic [31:0] bridge_data_rdata;
    logic bridge_data_error;
    logic inst_tl_busy;
    logic debug_halt_req;
    logic debug_resume;
    logic [31:0] debug_resume_pc;
    logic debug_gpr_we;
    logic [4:0] debug_gpr_addr;
    logic [31:0] debug_gpr_wdata;
    logic [31:0] debug_gpr_rdata;
    logic [31:0] debug_pc;

    core u_core (
        .clk_i(clk_i),
        .arst_ni(core_reset_ni_o),
        .debug_halt_req_i(debug_halt_req),
        .debug_resume_i(debug_resume),
        .debug_resume_pc_i(debug_resume_pc),
        .debug_fetch_busy_i(inst_tl_busy),
        .debug_halted_o(debug_halted_o),
        .debug_pc_o(debug_pc),
        .debug_gpr_we_i(debug_gpr_we),
        .debug_gpr_addr_i(debug_gpr_addr),
        .debug_gpr_wdata_i(debug_gpr_wdata),
        .debug_gpr_rdata_o(debug_gpr_rdata),
        .inst_req_o(inst_req),
        .inst_grnt_i(inst_grant),
        .inst_addr_o(inst_addr),
        .inst_data_i(inst_data),
        .inst_valid_i(inst_valid),
        .data_mem_req_o(data_req),
        .data_mem_grnt_i(data_grant),
        .data_mem_addr_o(data_addr),
        .data_mem_rdata_i(data_rdata),
        .data_mem_wdata_o(data_wdata),
        .data_mem_wstrb_o(data_wstrb),
        .data_mem_valid_o(data_valid),
        .data_mem_ren_o(data_read),
        .data_mem_wen_o(data_write)
    );

    tlul_core_bridge u_core_bridge (
        .clk_i(clk_i),
        .arst_ni(core_reset_ni_o),
        .inst_req_i(core_reset_ni_o && inst_req),
        .inst_addr_i(inst_addr),
        .inst_busy_o(inst_tl_busy),
        .inst_grant_o(inst_grant),
        .inst_data_o(inst_data),
        .inst_valid_o(inst_valid),
        .inst_error_o(inst_error),
        .inst_tl_o(inst_tl),
        .inst_tl_i(inst_tl_rsp),
        .data_req_i(core_reset_ni_o && bridge_data_req),
        .data_addr_i(data_addr),
        .data_wdata_i(data_wdata),
        .data_wstrb_i(data_wstrb),
        .data_read_i(bridge_data_read),
        .data_write_i(bridge_data_write),
        .data_grant_o(bridge_data_grant),
        .data_rdata_o(bridge_data_rdata),
        .data_error_o(bridge_data_error),
        .data_tl_o(direct_data_tl),
        .data_tl_i(direct_data_rsp)
    );

    auriga_jtag_debug u_jtag_debug (
        .clk_i(clk_i),
        .arst_ni(system_reset_ni_o),
        .jtag_tck_i(jtag_tck_i),
        .jtag_tms_i(jtag_tms_i),
        .jtag_tdi_i(jtag_tdi_i),
        .jtag_trst_ni(jtag_trst_ni),
        .jtag_tdo_o(jtag_tdo_o),
        .jtag_tdo_oe_o(jtag_tdo_oe_o),
        .hart_halted_i(debug_halted_o),
        .hart_pc_i(debug_pc),
        .hart_halt_req_o(debug_halt_req),
        .hart_resume_o(debug_resume),
        .hart_resume_pc_o(debug_resume_pc),
        .hart_gpr_we_o(debug_gpr_we),
        .hart_gpr_addr_o(debug_gpr_addr),
        .hart_gpr_wdata_o(debug_gpr_wdata),
        .hart_gpr_rdata_i(debug_gpr_rdata)
    );

    generate
        if (ENABLE_DCACHE) begin : gen_dcache
            tlul_cache #(
                .CACHE_SIZE_BYTES(DCACHE_SIZE_BYTES),
                .LINE_WORDS(DCACHE_LINE_WORDS)
            ) u_dcache (
                .clk_i(clk_i),
                .arst_ni(core_reset_ni_o),
                .core_req_i(core_reset_ni_o && data_req),
                .core_we_i(data_write),
                .core_addr_i(data_addr),
                .core_wdata_i(data_wdata),
                .core_byte_en_i(data_wstrb),
                .core_ready_o(cache_ready),
                .core_error_o(cache_error),
                .core_rdata_o(cache_rdata),
                .tl_o(cache_tl),
                .tl_i(cache_tl_rsp)
            );
            assign bridge_data_req = 1'b0;
            assign bridge_data_read = 1'b0;
            assign bridge_data_write = 1'b0;
            assign bridge_data_addr = '0;
            assign bridge_data_wdata = '0;
            assign bridge_data_wstrb = '0;
            assign direct_data_rsp = '0;
            assign cache_tl_rsp = host_o[1];
            assign data_grant = cache_ready;
            assign data_rdata = cache_rdata;
            assign data_error = cache_error;
        end else begin : gen_no_dcache
            assign bridge_data_req = data_req;
            assign bridge_data_read = data_read;
            assign bridge_data_write = data_write;
            assign bridge_data_addr = data_addr;
            assign bridge_data_wdata = data_wdata;
            assign bridge_data_wstrb = data_wstrb;
            assign direct_data_rsp = host_o[1];
            assign data_grant = bridge_data_grant;
            assign data_rdata = bridge_data_rdata;
            assign data_error = bridge_data_error;
            assign cache_tl = '0;
            assign cache_tl_rsp = '0;
            assign cache_ready = 1'b0;
            assign cache_error = 1'b0;
            assign cache_rdata = '0;
        end
    endgenerate

    always_comb begin
        for (int host = 0; host < NUM_HOSTS; host++)
            host_i[host] = '0;
        host_i[0] = inst_tl;
        if (ENABLE_DCACHE)
            host_i[1] = cache_tl;
        else
            host_i[1] = direct_data_tl;
        for (int dma = 0; dma < int'(NUM_DMA_MASTERS); dma++)
            host_i[dma + 2] = dma_host_i[dma];

        inst_tl_rsp = host_o[0];
        instruction_access_error_o = inst_error;
        data_access_error_o = data_error;
        for (int dma = 0; dma < int'(NUM_DMA_MASTERS); dma++)
            dma_host_o[dma] = host_o[dma + 2];

        fabric_device_base[0] = CRU_BASE_ADDR;
        fabric_device_mask[0] = CRU_ADDR_MASK;
        cru_host = fabric_device_host[0];
        fabric_device_rsp[0] = cru_rsp;
        for (int device = 0; device < NUM_DEVICES; device++) begin
            fabric_device_base[device + 1] = device_base_i[device];
            fabric_device_mask[device + 1] = device_mask_i[device];
            device_host_o[device] = fabric_device_host[device + 1];
            fabric_device_rsp[device + 1] = device_host_i[device];
        end
    end

    auriga_cru #(
        .BASE_ADDR(CRU_BASE_ADDR)
    ) u_cru (
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .host_i(cru_host),
        .device_o(cru_rsp),
        .system_reset_ni_o(system_reset_ni_o),
        .core_reset_ni_o(core_reset_ni_o),
        .peripheral_reset_ni_o(peripheral_reset_ni_o),
        .peripheral_clock_enable_o(peripheral_clock_enable_o)
    );

    tlul_interconnect #(
        .NUM_MASTERS(NUM_HOSTS),
        .NUM_SLAVES(NUM_FABRIC_DEVICES)
    ) u_tlul_interconnect (
        .clk_i(clk_i),
        .arst_ni(system_reset_ni_o),
        .slave_base_i(fabric_device_base),
        .slave_mask_i(fabric_device_mask),
        .host_i(host_i),
        .host_o(host_o),
        .device_o(fabric_device_host),
        .device_i(fabric_device_rsp)
    );
endmodule
