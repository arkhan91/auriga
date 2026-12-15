// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Checks the DMA against dma_ref_model. Register accesses are checked at the
// cycle that accepted them; memory events are queued (cloned) and applied in
// cycle order just before the next register access or reset, and by flush().
// In negative mode mismatches are counted instead of reported, so a test can
// prove the checker detects an injected error.
class dma_scoreboard extends uvm_component;
    uvm_analysis_imp_ctrl  #(dma_ctrl_item,    dma_scoreboard) ctrl_export;
    uvm_analysis_imp_mem   #(dma_mem_item,     dma_scoreboard) mem_export;
    uvm_analysis_imp_reset #(longint unsigned, dma_scoreboard) reset_export;
    uvm_analysis_port      #(dma_transfer_item)                transfer_ap;

    dma_ref_model ref_model;
    dma_mem_model mirror;       // expected memory contents
    dma_mem_model memory;       // the responder's memory
    bit           negative_mode;

    int unsigned ctrl_items;
    int unsigned ctrl_denied;
    int unsigned mem_items;
    int unsigned outcomes[dma_outcome_e];
    int unsigned detected[string];

    dma_mem_item mem_q[$];

    `uvm_component_utils(dma_scoreboard)

    function new(string name, uvm_component parent);
        super.new(name, parent);
        ctrl_export = new("ctrl_export", this);
        mem_export = new("mem_export", this);
        reset_export = new("reset_export", this);
        transfer_ap = new("transfer_ap", this);
        ref_model = new();
    endfunction

    function void build_phase(uvm_phase phase);
        int unsigned source_id;
        super.build_phase(phase);
        if (uvm_config_db#(int unsigned)::get(this, "", "source_id", source_id))
            ref_model.source_id = source_id[3:0];
    endfunction

    function void connect_phase(uvm_phase phase);
        super.connect_phase(phase);
        ref_model.mirror = mirror;
    endfunction

    function void write_ctrl(dma_ctrl_item item);
        ctrl_items++;
        if (item.rsp_denied)
            ctrl_denied++;
        drain_mem(item.accept_cycle);
        ref_model.ctrl_access(item);
        collect();
    endfunction

    function void write_mem(dma_mem_item item);
        dma_mem_item copy;
        mem_items++;
        if (!$cast(copy, item.clone()))
            `uvm_fatal("DMA_SCB", "Memory item clone failed")
        mem_q.push_back(copy);
    endfunction

    function void write_reset(longint unsigned cycle);
        drain_mem(cycle);
        ref_model.reset();
        collect();
    endfunction

    // Applies queued memory events that completed before the given cycle.
    function void drain_mem(longint unsigned limit_cycle);
        while (mem_q.size() != 0 && mem_q[0].response_cycle < limit_cycle)
            ref_model.mem_event(mem_q.pop_front());
        collect();
    endfunction

    // Applies every queued memory event; call when no register access is pending.
    function void flush();
        drain_mem(64'hFFFF_FFFF_FFFF_FFFF);
    endfunction

    function void collect();
        while (ref_model.finding_ids.size() != 0)
            mismatch(ref_model.finding_ids.pop_front(), ref_model.finding_msgs.pop_front());
        while (ref_model.finished.size() != 0) begin
            dma_transfer_item transfer = ref_model.finished.pop_front();
            outcomes[transfer.outcome]++;
            transfer_ap.write(transfer);
        end
    endfunction

    function void mismatch(string id, string msg);
        if (negative_mode) begin
            detected[id]++;
            `uvm_info("DMA_SCB", $sformatf("Detected injected mismatch %s: %s", id, msg), UVM_HIGH)
        end else begin
            `uvm_error({"DMA_SCB_", id}, msg)
        end
    endfunction

    function int unsigned outcome_count(dma_outcome_e outcome);
        return outcomes.exists(outcome) ? outcomes[outcome] : 0;
    endfunction

    function int unsigned detected_count(string id);
        return detected.exists(id) ? detected[id] : 0;
    endfunction

    function void compare_memory();
        string why;
        if (!mirror.same_contents(memory, why))
            mismatch("MEM_CONTENT", {"final memory differs from the expected copy: ", why});
    endfunction

    function void check_phase(uvm_phase phase);
        super.check_phase(phase);
        flush();
        if (mem_q.size() != 0)
            mismatch("MEM_LEFTOVER", $sformatf("%0d memory events were not consumed", mem_q.size()));
        if (ref_model.busy)
            mismatch("XFER_UNFINISHED", "a transfer was still running at the end of the test");
        compare_memory();
        if (ctrl_items == 0 && !negative_mode)
            `uvm_error("DMA_SCB", "No register access was observed")
    endfunction

    function void report_phase(uvm_phase phase);
        super.report_phase(phase);
        `uvm_info("DMA_SCB", $sformatf(
            "register accesses=%0d (denied %0d) memory requests=%0d transfers: done=%0d config=%0d read=%0d write=%0d protocol=%0d aborted=%0d reset=%0d",
            ctrl_items, ctrl_denied, mem_items, outcome_count(DMA_OUT_DONE),
            outcome_count(DMA_OUT_CONFIG_ERR), outcome_count(DMA_OUT_READ_ERR),
            outcome_count(DMA_OUT_WRITE_ERR), outcome_count(DMA_OUT_PROTO_ERR),
            outcome_count(DMA_OUT_ABORTED), outcome_count(DMA_OUT_RESET)), UVM_LOW)
    endfunction
endclass
