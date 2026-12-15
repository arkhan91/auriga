// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Reactive TileLink-UL device on the DMA host port, backed by dma_mem_model.
// It accepts one request at a time, answers after the configured latency and
// can corrupt the response as dma_mem_cfg directs. A write reaches the memory
// when its response is accepted, so a reset in flight leaves it untouched.
class dma_mem_responder extends uvm_component;
    typedef enum {RESP_IDLE, RESP_LATENCY, RESP_VALID} resp_state_e;

    virtual dma_uvm_if vif;
    dma_mem_model      model;
    dma_mem_cfg        cfg;

    `uvm_component_utils(dma_mem_responder)

    function new(string name, uvm_component parent);
        super.new(name, parent);
    endfunction

    function void build_phase(uvm_phase phase);
        super.build_phase(phase);
        if (!uvm_config_db#(virtual dma_uvm_if)::get(this, "", "vif", vif))
            `uvm_fatal("DMA_MEM_RSP", "Virtual DMA interface was not configured")
    endfunction

    task run_phase(uvm_phase phase);
        resp_state_e   state = RESP_IDLE;
        tl_a_chan_t    request;
        tl_d_chan_t    response;
        bit            write_enable = 1'b0;
        int unsigned   a_target = 0;
        int unsigned   a_seen = 0;
        int unsigned   latency_left = 0;

        vif.dma_device = '0;
        forever begin
            @(posedge vif.clk_i);
            if (!vif.arst_ni) begin
                state = RESP_IDLE;
                a_seen = 0;
            end else begin
                case (state)
                    RESP_IDLE: begin
                        if (vif.dma_host.a_valid && vif.dma_device.a_ready) begin
                            request = vif.dma_host.a;
                            build_response(request, response, write_enable);
                            latency_left = cfg.pick(cfg.latency_min, cfg.latency_max);
                            state = RESP_LATENCY;
                            a_seen = 0;
                        end
                    end
                    RESP_VALID: begin
                        if (vif.dma_device.d_valid && vif.dma_host.d_ready) begin
                            if (write_enable)
                                model.write32(request.address, request.data, request.mask);
                            state = RESP_IDLE;
                            a_seen = 0;
                        end
                    end
                    default: ;
                endcase
            end

            @(negedge vif.clk_i);
            vif.dma_device.d_valid = 1'b0;
            vif.dma_device.d = '0;
            vif.dma_device.a_ready = 1'b0;
            if (vif.arst_ni) begin
                case (state)
                    RESP_IDLE: begin
                        if (a_seen == 0)
                            a_target = cfg.pick(cfg.a_wait_min, cfg.a_wait_max);
                        if (cfg.a_ready_idle ||
                            (vif.dma_host.a_valid && a_seen >= a_target))
                            vif.dma_device.a_ready = 1'b1;
                        else if (vif.dma_host.a_valid)
                            a_seen++;
                    end
                    RESP_LATENCY: begin
                        if (latency_left == 0) begin
                            state = RESP_VALID;
                        end else begin
                            latency_left--;
                        end
                    end
                    default: ;
                endcase
                if (state == RESP_VALID) begin
                    vif.dma_device.d_valid = 1'b1;
                    vif.dma_device.d = response;
                end
            end
        end
    endtask

    // The response to one request, and whether the memory takes the write.
    function void build_response(tl_a_chan_t request, output tl_d_chan_t response,
                                 output bit write_enable);
        bit         is_get = (request.opcode == tlul_pkg::TL_A_GET);
        dma_fault_e fault = cfg.take_fault(request.address, !is_get);
        bit         mapped = model.is_mapped(request.address);

        response = '0;
        response.opcode = is_get ? tlul_pkg::TL_D_ACCESS_ACK_DATA : tlul_pkg::TL_D_ACCESS_ACK;
        response.size = request.size;
        response.source = request.source;
        response.denied = !mapped || (fault == DMA_FAULT_DENIED);
        write_enable = !is_get && !response.denied;
        if (is_get && !response.denied)
            response.data = model.read32(request.address);

        case (fault)
            DMA_FAULT_CORRUPT:    response.corrupt = 1'b1;
            DMA_FAULT_BAD_OPCODE: response.opcode = is_get ? tlul_pkg::TL_D_ACCESS_ACK
                                                           : tlul_pkg::TL_D_ACCESS_ACK_DATA;
            DMA_FAULT_BAD_SIZE:   response.size = request.size + 2'd1;
            DMA_FAULT_BAD_SOURCE: response.source = request.source ^ 4'h1;
            default: ;
        endcase
    endfunction
endclass
