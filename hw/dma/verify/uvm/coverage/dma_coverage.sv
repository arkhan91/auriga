// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Functional coverage of the control port, the memory port and whole
// transfers. Control and memory items are sampled as they are observed;
// transfers are sampled when the scoreboard ends them.
class dma_coverage extends uvm_component;
    uvm_analysis_imp_ctrl #(dma_ctrl_item,     dma_coverage) ctrl_export;
    uvm_analysis_imp_mem  #(dma_mem_item,      dma_coverage) mem_export;
    uvm_analysis_imp_xfer #(dma_transfer_item, dma_coverage) xfer_export;

    covergroup ctrl_cg with function sample(
        dma_op_e op,
        bit [7:0] offset,
        bit [3:0] mask,
        bit [1:0] size,
        bit corrupt,
        bit denied,
        bit busy_status
    );
        register_cp: coverpoint offset {
            bins src = {DMA_REG_SRC};
            bins dst = {DMA_REG_DST};
            bins length = {DMA_REG_LENGTH};
            bins ctrl = {DMA_REG_CTRL};
            bins status = {DMA_REG_STATUS};
            bins remaining = {DMA_REG_REMAINING};
            bins aligned_unmapped = {[8'h18:8'hFC]} with (item % 4 == 0);
            bins misaligned = {[8'h01:8'hFF]} with (item % 4 != 0);
        }
        op_cp: coverpoint op {
            bins get = {DMA_OP_GET};
            bins put_full = {DMA_OP_PUT_FULL};
            bins put_partial = {DMA_OP_PUT_PARTIAL};
        }
        mask_cp: coverpoint mask {
            bins full = {4'hf};
            bins zero = {4'h0};
            bins lane0 = {4'h1};
            bins other_partial = default;
        }
        size_cp: coverpoint size {
            bins word = {2'd2};
            bins not_word = {2'd0, 2'd1, 2'd3};
        }
        corrupt_cp: coverpoint corrupt;
        denied_cp: coverpoint denied;
        busy_cp: coverpoint busy_status;
        register_by_op: cross register_cp, op_cp;
        denied_by_busy: cross denied_cp, busy_cp;
    endgroup

    covergroup mem_cg with function sample(
        bit is_write,
        int unsigned a_wait,
        int unsigned latency,
        bit denied,
        bit corrupt,
        bit protocol_error
    );
        direction_cp: coverpoint is_write {
            bins read = {1'b0};
            bins write = {1'b1};
        }
        a_wait_cp: coverpoint a_wait {
            bins none = {0};
            bins one = {1};
            bins few = {[2:4]};
            bins many = {[5:$]};
        }
        latency_cp: coverpoint latency {
            bins none = {0};
            bins one = {1};
            bins few = {[2:4]};
            bins many = {[5:$]};
        }
        denied_cp: coverpoint denied;
        corrupt_cp: coverpoint corrupt;
        protocol_cp: coverpoint protocol_error;
        direction_by_latency: cross direction_cp, latency_cp;
        direction_by_wait: cross direction_cp, a_wait_cp;
        direction_by_denied: cross direction_cp, denied_cp;
    endgroup

    covergroup xfer_cg with function sample(
        dma_outcome_e outcome,
        int unsigned length,
        bit src_fixed,
        bit dst_fixed,
        bit irq_enable,
        bit abort_requested,
        int unsigned abort_remaining
    );
        outcome_cp: coverpoint outcome {
            bins done = {DMA_OUT_DONE};
            bins config_error = {DMA_OUT_CONFIG_ERR};
            bins read_error = {DMA_OUT_READ_ERR};
            bins write_error = {DMA_OUT_WRITE_ERR};
            bins protocol_error = {DMA_OUT_PROTO_ERR};
            bins aborted = {DMA_OUT_ABORTED};
            bins reset = {DMA_OUT_RESET};
        }
        length_cp: coverpoint length {
            bins zero = {0};
            bins one_word = {4};
            bins two_words = {8};
            bins few_words = {[12:64]};
            bins many_words = {[65:$]};
            bins not_word_multiple = default;
        }
        src_fixed_cp: coverpoint src_fixed;
        dst_fixed_cp: coverpoint dst_fixed;
        irq_cp: coverpoint irq_enable;
        abort_cp: coverpoint abort_requested;
        abort_remaining_cp: coverpoint abort_remaining iff (abort_requested) {
            bins last_words = {[1:2]};
            bins middle = {[3:15]};
            bins early = {[16:$]};
        }
        outcome_by_irq: cross outcome_cp, irq_cp;
        outcome_by_fixed: cross outcome_cp, src_fixed_cp, dst_fixed_cp;
    endgroup

    `uvm_component_utils(dma_coverage)

    function new(string name, uvm_component parent);
        super.new(name, parent);
        ctrl_export = new("ctrl_export", this);
        mem_export = new("mem_export", this);
        xfer_export = new("xfer_export", this);
        ctrl_cg = new();
        mem_cg = new();
        xfer_cg = new();
    endfunction

    function void write_ctrl(dma_ctrl_item item);
        ctrl_cg.sample(item.op, item.offset, item.mask, item.size, item.corrupt,
                       item.rsp_denied, item.rsp_data[0] && item.offset == DMA_REG_STATUS);
    endfunction

    function void write_mem(dma_mem_item item);
        mem_cg.sample(item.is_write(), item.a_wait_cycles, item.latency_cycles,
                      item.rsp_denied, item.rsp_corrupt,
                      item.rsp_size != 2'd2 || item.rsp_source != item.source);
    endfunction

    function void write_xfer(dma_transfer_item item);
        xfer_cg.sample(item.outcome, item.length, item.src_fixed, item.dst_fixed,
                       item.irq_enable, item.abort_requested, item.abort_remaining);
    endfunction

    function void report_phase(uvm_phase phase);
        super.report_phase(phase);
        `uvm_info("DMA_COV", $sformatf(
            "Control cov=%0.1f%%; memory cov=%0.1f%%; transfer cov=%0.1f%%",
            ctrl_cg.get_inst_coverage(), mem_cg.get_inst_coverage(),
            xfer_cg.get_inst_coverage()), UVM_LOW)
    endfunction
endclass
