// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Reference model of the DMA written from hw/dma/doc/TLUL_DMA_SPEC.md, not
// from the RTL. It is event driven: register accesses take effect on the cycle
// that accepts them and read the state before that cycle; memory responses take
// effect on the cycle that accepts them. When both hit one cycle the memory
// response is applied last, which is the documented tie-break (a completion is
// never lost to a status clear).
class dma_ref_model;
    // Programmed registers
    bit [31:0]  src;
    bit [31:0]  dst;
    bit [31:0]  length;
    bit         irq_enable;
    bit         src_fixed;
    bit         dst_fixed;
    // Status
    bit         busy;
    bit         done;
    bit         error;
    bit         aborted;
    bit [3:0]   error_code;
    bit [31:0]  remaining;
    // Transfer in progress
    bit [31:0]  cur_src;
    bit [31:0]  cur_dst;
    bit         expect_write;
    bit [31:0]  latched;
    bit         abort_pending;
    longint unsigned abort_cycle;
    dma_transfer_item current;

    bit [3:0]       source_id = 4'd2;
    dma_mem_model   mirror;               // expected memory contents
    bit [31:0]      inject_read_xor = 0;  // self-check of the scoreboard
    bit [31:0]      inject_put_xor = 0;

    // Findings and finished transfers, drained by the scoreboard.
    string            finding_ids[$];
    string            finding_msgs[$];
    dma_transfer_item finished[$];

    function new();
        reset();
    endfunction

    function void report(string id, string msg);
        finding_ids.push_back(id);
        finding_msgs.push_back(msg);
    endfunction

    function void reset();
        if (busy)
            finish(DMA_OUT_RESET);
        src = 0;
        dst = 0;
        length = 0;
        irq_enable = 0;
        src_fixed = 0;
        dst_fixed = 0;
        busy = 0;
        done = 0;
        error = 0;
        aborted = 0;
        error_code = 0;
        remaining = 0;
        abort_pending = 0;
        expect_write = 0;
    endfunction

    function bit irq();
        return irq_enable && (done || error || aborted);
    endfunction

    function bit [31:0] status_word();
        return {20'b0, error_code, 4'b0, aborted, error, done, busy};
    endfunction

    function void finish(dma_outcome_e outcome);
        if (current != null) begin
            current.outcome = outcome;
            finished.push_back(current);
            current = null;
        end
    endfunction

    // Register access, applied on the cycle the DUT accepted it.
    function void ctrl_access(dma_ctrl_item item);
        bit is_get = (item.op == DMA_OP_GET);
        bit is_full = (item.op == DMA_OP_PUT_FULL);
        bit is_part = (item.op == DMA_OP_PUT_PARTIAL);
        bit protocol_ok;
        bit reg_valid;
        bit exp_denied;
        bit [31:0] exp_data = 0;
        bit exp_irq = irq();

        protocol_ok = !item.corrupt && item.size == 2'd2 && item.offset[1:0] == 2'b00 &&
                      ((is_get && item.mask == 4'hf) || (is_full && item.mask == 4'hf) ||
                       (is_part && item.mask != 4'h0));
        reg_valid = item.offset inside {DMA_REG_SRC, DMA_REG_DST, DMA_REG_LENGTH,
                                        DMA_REG_CTRL, DMA_REG_STATUS, DMA_REG_REMAINING};
        exp_denied = !protocol_ok || !reg_valid;
        if (!exp_denied && !is_get) begin
            case (item.offset)
                DMA_REG_SRC, DMA_REG_DST, DMA_REG_LENGTH: exp_denied = busy;
                DMA_REG_CTRL: exp_denied = busy && !(item.mask[0] && item.data[4]);
                DMA_REG_REMAINING: exp_denied = 1'b1;
                default: ;
            endcase
        end
        if (!exp_denied && is_get)
            exp_data = read_register(item.offset) ^ inject_read_xor;

        if (item.irq_at_accept !== exp_irq)
            report("CTRL_IRQ", $sformatf("irq is %0b, expected %0b at cycle %0d (%s)",
                   item.irq_at_accept, exp_irq, item.accept_cycle, item.convert2string()));
        if (item.rsp_denied !== exp_denied)
            report("CTRL_DENIED", $sformatf("denied is %0b, expected %0b: %s",
                   item.rsp_denied, exp_denied, item.convert2string()));
        if (item.rsp_data !== exp_data)
            report("CTRL_RDATA", $sformatf("read data %08h, expected %08h: %s",
                   item.rsp_data, exp_data, item.convert2string()));
        if (item.rsp_opcode !== (is_get ? tlul_pkg::TL_D_ACCESS_ACK_DATA : tlul_pkg::TL_D_ACCESS_ACK) ||
            item.rsp_size !== item.size || item.rsp_source !== item.source ||
            item.rsp_corrupt)
            report("CTRL_RESP", $sformatf("response opcode/size/source/corrupt wrong: %s",
                   item.convert2string()));

        if (!exp_denied && !is_get)
            write_register(item);
    endfunction

    function bit [31:0] read_register(bit [7:0] offset);
        case (offset)
            DMA_REG_SRC:       return src;
            DMA_REG_DST:       return dst;
            DMA_REG_LENGTH:    return length;
            DMA_REG_CTRL:      return {28'b0, dst_fixed, src_fixed, irq_enable, 1'b0};
            DMA_REG_STATUS:    return status_word();
            DMA_REG_REMAINING: return remaining;
            default:           return 32'b0;
        endcase
    endfunction

    function void merge_lanes(ref bit [31:0] target, bit [31:0] data, bit [3:0] mask);
        for (int lane = 0; lane < 4; lane++)
            if (mask[lane])
                target[lane*8 +: 8] = data[lane*8 +: 8];
    endfunction

    function void write_register(dma_ctrl_item item);
        case (item.offset)
            DMA_REG_SRC:    merge_lanes(src, item.data, item.mask);
            DMA_REG_DST:    merge_lanes(dst, item.data, item.mask);
            DMA_REG_LENGTH: merge_lanes(length, item.data, item.mask);
            DMA_REG_CTRL: if (item.mask[0]) begin
                if (busy) begin
                    abort_pending = 1'b1;
                    abort_cycle = item.accept_cycle;
                    if (current != null && !current.abort_requested) begin
                        current.abort_requested = 1'b1;
                        current.abort_remaining = remaining;
                    end
                end else begin
                    irq_enable = item.data[1];
                    src_fixed = item.data[2];
                    dst_fixed = item.data[3];
                    if (item.data[0])
                        start_transfer();
                end
            end
            DMA_REG_STATUS: if (item.mask[0]) begin
                if (item.data[1]) done = 1'b0;
                if (item.data[2]) begin
                    error = 1'b0;
                    error_code = DMA_ERR_NONE;
                end
                if (item.data[3]) aborted = 1'b0;
            end
            default: ;
        endcase
    endfunction

    function void start_transfer();
        bit valid;
        bit [63:0] src_end = {32'b0, src} + {32'b0, length};
        bit [63:0] dst_end = {32'b0, dst} + {32'b0, length};

        done = 1'b0;
        aborted = 1'b0;
        abort_pending = 1'b0;
        valid = (length != 0) && length[1:0] == 2'b00 && src[1:0] == 2'b00 &&
                dst[1:0] == 2'b00 &&
                (src_fixed || src_end <= 64'h1_0000_0000) &&
                (dst_fixed || dst_end <= 64'h1_0000_0000);

        current = new("transfer");
        current.src = src;
        current.dst = dst;
        current.length = length;
        current.src_fixed = src_fixed;
        current.dst_fixed = dst_fixed;
        current.irq_enable = irq_enable;
        if (valid) begin
            busy = 1'b1;
            error = 1'b0;
            error_code = DMA_ERR_NONE;
            cur_src = src;
            cur_dst = dst;
            remaining = length >> 2;
            expect_write = 1'b0;
        end else begin
            busy = 1'b0;
            error = 1'b1;
            error_code = DMA_ERR_CONFIG;
            remaining = 0;
            finish(DMA_OUT_CONFIG_ERR);
        end
    endfunction

    // One request/response pair seen on the DMA host port.
    function void mem_event(dma_mem_item m);
        bit        proto_err;
        bit        resp_err;
        bit [31:0] expected_address;
        bit [2:0]  expected_opcode;
        bit [2:0]  expected_rsp_opcode;

        if (!busy) begin
            report("MEM_UNEXPECTED", $sformatf("request with no transfer running: %s",
                   m.convert2string()));
            return;
        end

        expected_opcode = expect_write ? tlul_pkg::TL_A_PUT_FULL : tlul_pkg::TL_A_GET;
        expected_address = expect_write ? cur_dst : cur_src;
        expected_rsp_opcode = expect_write ? tlul_pkg::TL_D_ACCESS_ACK
                                           : tlul_pkg::TL_D_ACCESS_ACK_DATA;
        if (m.opcode !== expected_opcode)
            report("MEM_OPCODE", $sformatf("opcode %0d, expected %0d: %s", m.opcode,
                   expected_opcode, m.convert2string()));
        if (m.address !== expected_address)
            report("MEM_ADDRESS", $sformatf("address %08h, expected %08h: %s", m.address,
                   expected_address, m.convert2string()));
        if (m.size !== 2'd2 || m.mask !== 4'hf || m.param !== 2'd0 || m.corrupt)
            report("MEM_FIELDS", $sformatf("size/mask/param/corrupt wrong: %s",
                   m.convert2string()));
        if (m.source !== source_id)
            report("MEM_SOURCE", $sformatf("source %0d, expected %0d", m.source, source_id));
        if (expect_write && m.data !== (latched ^ inject_put_xor))
            report("MEM_DATA", $sformatf("write data %08h, expected %08h: %s", m.data,
                   latched ^ inject_put_xor, m.convert2string()));

        proto_err = m.rsp_source !== m.source || m.rsp_size !== 2'd2 ||
                    m.rsp_opcode !== expected_rsp_opcode;
        resp_err = m.rsp_denied || m.rsp_corrupt;

        if (!expect_write) begin
            if (!proto_err && !resp_err && m.rsp_data !== mirror.read32(m.address))
                report("MEM_READ_DATA", $sformatf("memory returned %08h, expected %08h: %s",
                       m.rsp_data, mirror.read32(m.address), m.convert2string()));
            if (proto_err || resp_err) begin
                fail(proto_err ? DMA_ERR_PROTOCOL : DMA_ERR_READ, DMA_OUT_READ_ERR, proto_err);
            end else begin
                latched = m.rsp_data;
                expect_write = 1'b1;
            end
        end else begin
            if (!m.rsp_denied)
                mirror.write32(m.address, m.data);
            if (proto_err || resp_err) begin
                fail(proto_err ? DMA_ERR_PROTOCOL : DMA_ERR_WRITE, DMA_OUT_WRITE_ERR, proto_err);
            end else begin
                current.words_done++;
                if (remaining == 1) begin
                    busy = 1'b0;
                    done = 1'b1;
                    abort_pending = 1'b0;
                    remaining = 0;
                    finish(DMA_OUT_DONE);
                end else begin
                    if (!src_fixed) cur_src += 4;
                    if (!dst_fixed) cur_dst += 4;
                    remaining--;
                    if (abort_pending && abort_cycle < m.response_cycle) begin
                        busy = 1'b0;
                        aborted = 1'b1;
                        abort_pending = 1'b0;
                        finish(DMA_OUT_ABORTED);
                    end else begin
                        expect_write = 1'b0;
                    end
                end
            end
        end
    endfunction

    function void fail(dma_error_e code, dma_outcome_e outcome, bit protocol);
        busy = 1'b0;
        error = 1'b1;
        abort_pending = 1'b0;
        error_code = code;
        finish(protocol ? DMA_OUT_PROTO_ERR : outcome);
    endfunction
endclass
