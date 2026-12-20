// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
`timescale 1ns/1ps

// auriga_core_tcm: directed timing tests and a randomized test against a reference
// memory. A cycle is: drive the inputs just after a falling edge, sample the (combinational)
// outputs 1 ns later - these are the values the next rising edge acts on.
module tb_auriga_core_tcm;
    import tlul_pkg::*;

    localparam int unsigned WORDS = 64;
    localparam logic [31:0] BASE = 32'h1000_0000;
    localparam logic [31:0] LAST = BASE + WORDS * 4 - 4;

    logic clk = 1'b0;
    logic rst_n = 1'b0;
    always #5 clk = ~clk;

    logic        i_req = 1'b0;
    logic [31:0] i_addr = '0;
    logic        i_hit;
    logic        i_grant;
    logic [31:0] i_rdata;
    logic        d_req = 1'b0;
    logic [31:0] d_addr = '0;
    logic        d_write = 1'b0;
    logic [31:0] d_wdata = '0;
    logic [3:0]  d_wstrb = '0;
    logic        d_hit;
    logic        d_grant;
    logic [31:0] d_rdata;
    tl_h2d_t     dbg_h = '0;
    tl_d2h_t     dbg_d;
    logic        dbg_hit;

    auriga_core_tcm #(.WORDS(WORDS), .BASE_ADDR(BASE)) dut (
        .clk_i(clk), .arst_ni(rst_n),
        .i_req_i(i_req), .i_addr_i(i_addr), .i_hit_o(i_hit), .i_grant_o(i_grant), .i_rdata_o(i_rdata),
        .d_req_i(d_req), .d_addr_i(d_addr), .d_write_i(d_write), .d_wdata_i(d_wdata),
        .d_wstrb_i(d_wstrb), .d_hit_o(d_hit), .d_grant_o(d_grant), .d_rdata_o(d_rdata),
        .dbg_host_i(dbg_h), .dbg_device_o(dbg_d), .dbg_hit_o(dbg_hit)
    );

    // ---- second instance without an instruction port (a data-only TCM) ----
    logic        n_i_hit;
    logic        n_i_grant;
    logic        n_d_hit;
    logic        n_d_grant;
    logic [31:0] n_d_rdata;
    auriga_core_tcm #(.WORDS(WORDS), .BASE_ADDR(BASE), .ENABLE_IPORT(1'b0)) dut_data_only (
        .clk_i(clk), .arst_ni(rst_n),
        .i_req_i(i_req), .i_addr_i(i_addr), .i_hit_o(n_i_hit), .i_grant_o(n_i_grant), .i_rdata_o(),
        .d_req_i(d_req), .d_addr_i(d_addr), .d_write_i(d_write), .d_wdata_i(d_wdata),
        .d_wstrb_i(d_wstrb), .d_hit_o(n_d_hit), .d_grant_o(n_d_grant), .d_rdata_o(n_d_rdata),
        .dbg_host_i('0), .dbg_device_o(), .dbg_hit_o()
    );

    int unsigned errors = 0;
    logic [31:0] model [WORDS];

    task automatic fail(input string message);
        errors++;
        $display("FAIL @%0t: %s", $time, message);
    endtask

    task automatic expect32(input string what, input logic [31:0] got, input logic [31:0] want);
        if (got !== want) fail($sformatf("%s: got %08h, want %08h", what, got, want));
    endtask

    task automatic expect1(input string what, input logic got, input logic want);
        if (got !== want) fail($sformatf("%s: got %0b, want %0b", what, got, want));
    endtask

    task automatic next();
        @(negedge clk);
    endtask

    function automatic int unsigned index_of(input logic [31:0] address);
        return int'((address - BASE) >> 2);
    endfunction

    // Core data port: store (no wait cycle) and load (one wait cycle)
    task automatic dstore(input logic [31:0] address, input logic [31:0] data, input logic [3:0] strobe);
        d_req = 1'b1; d_write = 1'b1; d_addr = address; d_wdata = data; d_wstrb = strobe;
        #1;
        expect1("store grant in the request cycle", d_grant, 1'b1);
        for (int lane = 0; lane < 4; lane++)
            if (strobe[lane]) model[index_of(address)][lane*8 +: 8] = data[lane*8 +: 8];
        next();
        d_req = 1'b0; d_write = 1'b0;
    endtask

    task automatic dload(input logic [31:0] address, output logic [31:0] data, output int unsigned waits);
        d_req = 1'b1; d_write = 1'b0; d_addr = address; d_wstrb = 4'b0;
        waits = 0;
        #1;
        while (!d_grant) begin
            waits++;
            next();
            #1;
            if (waits > 3) begin fail("data load never granted"); break; end
        end
        data = d_rdata;
        next();
        d_req = 1'b0;
    endtask

    // Debug port: one TileLink request and its response. The response is taken after
    // `response_delay` extra cycles (d_ready low); it must stay unchanged meanwhile.
    task automatic dbg_op(input logic [2:0] opcode, input logic [1:0] size, input logic [31:0] address,
                          input logic [3:0] mask, input logic [31:0] data,
                          input int unsigned response_delay,
                          output logic denied, output logic [31:0] rdata);
        int unsigned guard;
        logic [31:0] first_data;
        dbg_h.a_valid = 1'b1;
        dbg_h.a.opcode = opcode;
        dbg_h.a.size = size;
        dbg_h.a.source = 4'd9;
        dbg_h.a.address = address;
        dbg_h.a.mask = mask;
        dbg_h.a.data = data;
        dbg_h.a.corrupt = 1'b0;
        dbg_h.d_ready = 1'b0;
        #1;
        expect1("debug port is ready when idle", dbg_d.a_ready, 1'b1);
        next();
        dbg_h.a_valid = 1'b0;
        guard = 0;
        #1;
        while (!dbg_d.d_valid) begin
            next(); #1;
            guard++;
            if (guard > 4) begin fail("debug response never arrived"); break; end
        end
        first_data = dbg_d.d.data;
        for (int k = 0; k < response_delay; k++) begin
            next(); #1;
            expect1("debug response stays valid", dbg_d.d_valid, 1'b1);
            expect32("debug response data stays", dbg_d.d.data, first_data);
            expect1("debug port is busy until the response is taken", dbg_d.a_ready, 1'b0);
        end
        expect32("debug response source", {28'd0, dbg_d.d.source}, 32'd9);
        expect32("debug response size", {30'd0, dbg_d.d.size}, {30'd0, size});
        expect32("debug response opcode", {29'd0, dbg_d.d.opcode},
                 {29'd0, (opcode == TL_A_GET) ? TL_D_ACCESS_ACK_DATA : TL_D_ACCESS_ACK});
        denied = dbg_d.d.denied;
        rdata = dbg_d.d.data;
        dbg_h.d_ready = 1'b1;
        next();
        dbg_h.d_ready = 1'b0;
    endtask

    logic [31:0] value;
    int unsigned waits;
    int unsigned grants;
    int unsigned cycles_used;

    initial begin
        for (int word = 0; word < WORDS; word++) model[word] = 32'h0;
        repeat (3) @(negedge clk);
        rst_n = 1'b1;
        next();

        // ---------------- window decode ----------------
        d_addr = BASE;                 #1; expect1("first word hit", d_hit, 1'b1);
        d_addr = LAST;                 #1; expect1("last word hit", d_hit, 1'b1);
        d_addr = LAST + 32'd4;         #1; expect1("word after the window", d_hit, 1'b0);
        d_addr = BASE - 32'd4;         #1; expect1("word before the window", d_hit, 1'b0);
        i_addr = BASE + 32'd8;         #1; expect1("instruction hit", i_hit, 1'b1);
        expect1("data-only TCM has no instruction hit", n_i_hit, 1'b0);
        d_addr = BASE;                 #1; expect1("data-only TCM data hit", n_d_hit, 1'b1);
        next();                        // back in step with the clock for the cycle-based tests

        // ---------------- data port: stores, byte strobes, loads ----------------
        for (int word = 0; word < WORDS; word++)
            dstore(BASE + word * 4, 32'hA5000000 + word * 32'h0101 + word, 4'b1111);
        dstore(BASE + 32'd4, 32'h0000_00FF, 4'b0001);
        dstore(BASE + 32'd8, 32'hEE00_0000, 4'b1000);
        dstore(BASE + 32'd12, 32'h1234_5678, 4'b0110);
        for (int word = 0; word < WORDS; word++) begin
            dload(BASE + word * 4, value, waits);
            expect32($sformatf("load word %0d", word), value, model[word]);
            expect1("load has exactly one wait cycle", waits == 1, 1'b1);
        end

        // ---------------- instruction port: straight line runs one word per cycle ----------------
        // Preload a known program through the data port, then fetch it.
        for (int word = 0; word < WORDS; word++)
            dstore(BASE + word * 4, 32'hC0DE0000 + word, 4'b1111);
        i_req = 1'b1;
        i_addr = BASE;
        grants = 0;
        cycles_used = 0;
        for (int cycle = 0; cycle < 100 && grants < WORDS; cycle++) begin
            #1;
            cycles_used++;
            if (i_grant) begin
                expect32($sformatf("fetch word %0d", grants), i_rdata, model[grants]);
                grants++;
                i_addr = BASE + grants * 4;
            end
            next();
        end
        expect1("straight-line fetch finished", grants == WORDS, 1'b1);
        expect1("straight-line fetch: one wait cycle, then one word per cycle",
                cycles_used == WORDS + 1, 1'b1);
        $display("straight-line fetch of %0d words took %0d cycles", WORDS, cycles_used);

        // ---------------- a jump costs one wait cycle ----------------
        i_addr = BASE + 32'd40;
        waits = 0;
        #1;
        while (!i_grant) begin waits++; next(); #1; if (waits > 3) begin fail("jump never granted"); break; end end
        expect32("jump target", i_rdata, model[10]);
        expect1("jump: one wait cycle", waits == 1, 1'b1);
        next();

        // ---------------- a stalled core: the grant repeats with the same data ----------------
        i_addr = BASE + 32'd20;
        #1; while (!i_grant) begin next(); #1; end
        expect32("stalled fetch, first grant", i_rdata, model[5]);
        for (int hold = 0; hold < 6; hold++) begin
            next(); #1;
            expect1("stalled fetch keeps the grant", i_grant, 1'b1);
            expect32("stalled fetch keeps the data", i_rdata, model[5]);
        end
        // ...and then continues without a gap
        i_addr = BASE + 32'd24;
        next(); #1;
        expect1("sequential fetch after a stall: no wait", i_grant, 1'b1);
        expect32("sequential fetch after a stall", i_rdata, model[6]);
        next();

        // ---------------- a store invalidates read-ahead (self-modifying code) ----------------
        i_addr = BASE + 32'd32;
        #1; while (!i_grant) begin next(); #1; end
        next();                                   // the word after it is now being read ahead
        dstore(BASE + 32'd36, 32'hBADC0DE5, 4'b1111);
        i_addr = BASE + 32'd36;
        #1; waits = 0;
        while (!i_grant) begin waits++; next(); #1; if (waits > 3) begin fail("no grant after store"); break; end end
        expect32("fetch sees the stored word", i_rdata, 32'hBADC0DE5);
        next();
        i_addr = BASE + 32'd36;
        #1; expect32("repeated fetch sees the stored word", i_rdata, 32'hBADC0DE5);
        i_req = 1'b0;
        next();

        // ---------------- hold register: fetch a word, rewrite it, fetch it again ----------------
        i_req = 1'b1; i_addr = BASE + 32'd48;
        #1; while (!i_grant) begin next(); #1; end
        next();                                   // the word is now in the hold register
        dstore(BASE + 32'd48, 32'h5555AAAA, 4'b1111);
        i_addr = BASE + 32'd48;
        #1; waits = 0;
        while (!i_grant) begin waits++; next(); #1; if (waits > 3) begin fail("no grant after rewrite"); break; end end
        expect32("a rewritten word is not served from the hold register", i_rdata, 32'h5555AAAA);
        next();
        i_req = 1'b0;

        // ---------------- debug port ----------------
        begin
            logic denied;
            logic [31:0] got;
            dbg_op(TL_A_PUT_FULL, 2'd2, BASE + 32'd8, 4'hF, 32'h1357_9BDF, 0, denied, got);
            expect1("debug word write is not denied", denied, 1'b0);
            model[2] = 32'h1357_9BDF;
            dload(BASE + 32'd8, value, waits);
            expect32("core load sees the debug write", value, 32'h1357_9BDF);

            dbg_op(TL_A_PUT_FULL, 2'd0, BASE + 32'd9, 4'b0010, 32'h0000_AA00, 0, denied, got);
            expect1("debug byte write is not denied", denied, 1'b0);
            model[2][15:8] = 8'hAA;
            dbg_op(TL_A_PUT_PARTIAL, 2'd1, BASE + 32'd10, 4'b1000, 32'h7700_0000, 0, denied, got);
            expect1("debug partial write is not denied", denied, 1'b0);
            model[2][31:24] = 8'h77;
            dbg_op(TL_A_GET, 2'd2, BASE + 32'd8, 4'hF, 32'h0, 0, denied, got);
            expect1("debug read is not denied", denied, 1'b0);
            expect32("debug read of a written word", got, model[2]);
            // a store by the core, read back by the debugger, with the response held up
            dstore(BASE + 32'd16, 32'hFACE_B00C, 4'b1111);
            dbg_op(TL_A_GET, 2'd2, BASE + 32'd16, 4'hF, 32'h0, 4, denied, got);
            expect32("debug read of a core store, response held", got, 32'hFACE_B00C);

            // denied: misaligned, wrong mask, unsupported size; memory is not changed
            dbg_op(TL_A_PUT_FULL, 2'd2, BASE + 32'd18, 4'hF, 32'hDEAD_BEEF, 0, denied, got);
            expect1("misaligned debug write is denied", denied, 1'b1);
            dbg_op(TL_A_PUT_FULL, 2'd2, BASE + 32'd20, 4'b0011, 32'hDEAD_BEEF, 0, denied, got);
            expect1("debug write with the wrong mask is denied", denied, 1'b1);
            dbg_op(TL_A_GET, 2'd3, BASE + 32'd24, 4'hF, 32'h0, 0, denied, got);
            expect1("debug access of an unsupported size is denied", denied, 1'b1);
            dbg_op(3'b010, 2'd2, BASE + 32'd24, 4'hF, 32'h0, 0, denied, got);
            expect1("debug access with an unsupported opcode is denied", denied, 1'b1);
            dbg_op(TL_A_GET, 2'd2, BASE + 32'd20, 4'hF, 32'h0, 0, denied, got);
            expect32("denied debug writes changed nothing", got, model[5]);

            // a debug write invalidates the read-ahead and hold registers
            i_req = 1'b1; i_addr = BASE + 32'd60;
            #1; while (!i_grant) begin next(); #1; end
            next();
            dbg_op(TL_A_PUT_FULL, 2'd2, BASE + 32'd60, 4'hF, 32'hC0FF_EE01, 0, denied, got);
            model[15] = 32'hC0FF_EE01;
            i_addr = BASE + 32'd60;
            #1; waits = 0;
            while (!i_grant) begin waits++; next(); #1; if (waits > 3) begin fail("no grant after debug write"); break; end end
            expect32("fetch sees the debug write", i_rdata, 32'hC0FF_EE01);
            next();
            i_req = 1'b0;
        end

        // ---------------- outside the window: no grant on either port ----------------
        i_req = 1'b1; i_addr = LAST + 32'd4;
        d_req = 1'b1; d_write = 1'b0; d_addr = BASE + WORDS * 4;
        #1;
        expect1("instruction request outside the window", i_grant, 1'b0);
        expect1("data request outside the window", d_grant, 1'b0);
        expect1("data-only TCM, outside the window", n_d_grant, 1'b0);
        next();
        i_req = 1'b0; d_req = 1'b0;

        // ---------------- data-only TCM never serves instruction fetches ----------------
        i_req = 1'b1; i_addr = BASE; #1;
        expect1("data-only TCM: no instruction grant", n_i_grant, 1'b0);
        next(); i_req = 1'b0;

        run_random();

        if (errors == 0) $display("AURIGA_CORE_TCM_PASS");
        else $fatal(1, "AURIGA_CORE_TCM_FAIL: %0d errors", errors);
        $finish;
    end

    // ---------------- randomized: both ports at once against a reference memory ----------------
    // Each port keeps its request and address until it is granted, as the core does. The
    // instruction port accepts a grant only sometimes (the core stalls) and jumps now and then.
    task automatic run_random();
        logic [31:0] ref_mem [WORDS];
        logic        i_pending, d_pending;
        logic [31:0] next_i_addr;
        logic [31:0] expected;
        logic [31:0] new_value;
        int unsigned ops_i, ops_d;
        logic        i_accept;
        logic [31:0] stored;
        int unsigned dbg_state;            // 0 idle, 1 request offered, 2 waiting for the response
        logic [31:0] dbg_exp_data;
        logic        dbg_exp_denied;
        logic        dbg_is_get;
        logic [31:0] dbg_address;
        logic [1:0]  dbg_size;
        logic [3:0]  dbg_mask;
        logic [2:0]  dbg_opcode;
        logic        dbg_bad;
        logic [3:0]  dbg_expected_mask;
        int unsigned ops_dbg;
        logic        dbg_apply;
        logic        dbg_fired;
        logic [31:0] dbg_new_word;
        for (int word = 0; word < WORDS; word++) begin
            ref_mem[word] = model[word];
        end
        i_pending = 1'b0;
        d_pending = 1'b0;
        next_i_addr = BASE;
        ops_i = 0;
        ops_d = 0;
        ops_dbg = 0;
        dbg_state = 0;
        dbg_apply = 1'b0;
        i_req = 1'b0;
        d_req = 1'b0;

        for (int cycle = 0; cycle < 30000; cycle++) begin
            // New instruction request when the last one was taken
            if (!i_pending) begin
                i_pending = ($urandom_range(0, 9) != 0);
                i_req = i_pending;
                i_addr = next_i_addr;
            end
            // New data request when the last one was granted
            if (!d_pending) begin
                d_pending = ($urandom_range(0, 2) == 0);
                d_req = d_pending;
                d_write = ($urandom_range(0, 2) == 0);
                d_addr = BASE + 4 * $urandom_range(0, WORDS - 1) + $urandom_range(0, 3);
                d_wdata = $urandom();
                d_wstrb = d_write ? 4'($urandom_range(1, 15)) : 4'b0;
            end
            // Debugger: a new request now and then, response taken after a random delay
            if (dbg_state == 0 && $urandom_range(0, 14) == 0) begin
                dbg_address = BASE + 4 * $urandom_range(0, WORDS - 1);
                case ($urandom_range(0, 5))
                    0: begin dbg_opcode = TL_A_GET; dbg_size = 2'd2; dbg_mask = 4'hF; end
                    1: begin dbg_opcode = TL_A_PUT_FULL; dbg_size = 2'd2; dbg_mask = 4'hF; end
                    2: begin
                        dbg_opcode = TL_A_PUT_FULL; dbg_size = 2'd0;
                        dbg_address = dbg_address + $urandom_range(0, 3);
                        dbg_mask = 4'b0001 << dbg_address[1:0];
                    end
                    3: begin
                        dbg_opcode = TL_A_PUT_PARTIAL; dbg_size = 2'd2;
                        dbg_mask = 4'($urandom_range(1, 15));
                    end
                    4: begin dbg_opcode = TL_A_GET; dbg_size = 2'd2; dbg_mask = 4'hF;
                        dbg_address = dbg_address + 2; end                          // misaligned: denied
                    default: begin dbg_opcode = TL_A_PUT_FULL; dbg_size = 2'd2; dbg_mask = 4'b0101; end  // bad mask
                endcase
                dbg_h.a_valid = 1'b1;
                dbg_h.a.opcode = dbg_opcode;
                dbg_h.a.size = dbg_size;
                dbg_h.a.source = 4'($urandom_range(0, 15));
                dbg_h.a.address = dbg_address;
                dbg_h.a.mask = dbg_mask;
                dbg_h.a.data = $urandom();
                dbg_state = 1;
            end
            dbg_h.d_ready = (dbg_state == 2) && ($urandom_range(0, 2) == 0);
            #1;

            // Debug port: the offer is accepted when a_ready is high
            if (dbg_state == 1 && dbg_d.a_ready) begin
                dbg_expected_mask = (dbg_size == 2'd2) ? 4'hF :
                                    (dbg_size == 2'd1) ? (4'b0011 << {dbg_address[1], 1'b0}) :
                                                         (4'b0001 << dbg_address[1:0]);
                dbg_bad = (dbg_size == 2'd2 && dbg_address[1:0] != 2'b00);
                if (dbg_opcode == TL_A_PUT_PARTIAL)
                    dbg_bad |= (dbg_mask & ~dbg_expected_mask) != 4'b0000;
                else
                    dbg_bad |= (dbg_mask != dbg_expected_mask);
                dbg_exp_denied = dbg_bad;
                dbg_is_get = (dbg_opcode == TL_A_GET);
                dbg_exp_data = ref_mem[index_of(dbg_address)];
                dbg_apply = !dbg_bad && !dbg_is_get;
                dbg_new_word = ref_mem[index_of(dbg_address)];
                for (int lane = 0; lane < 4; lane++)
                    if (dbg_mask[lane]) dbg_new_word[lane*8 +: 8] = dbg_h.a.data[lane*8 +: 8];
            end

            // Instruction port check
            if (i_req && i_grant) begin
                expected = ref_mem[index_of(i_addr)];
                if (i_rdata !== expected)
                    fail($sformatf("random: fetch %08h got %08h want %08h", i_addr, i_rdata, expected));
            end
            // Data port check
            if (d_req && d_grant && !d_write) begin
                expected = ref_mem[index_of(d_addr)];
                if (d_rdata !== expected)
                    fail($sformatf("random: load %08h got %08h want %08h", d_addr, d_rdata, expected));
            end
            // The reference memory changes at the clock edge
            if (d_req && d_grant && d_write) begin
                stored = ref_mem[index_of(d_addr)];
                for (int lane = 0; lane < 4; lane++)
                    if (d_wstrb[lane]) stored[lane*8 +: 8] = d_wdata[lane*8 +: 8];
                ref_mem[index_of(d_addr)] = stored;
            end
            if (dbg_apply) begin
                ref_mem[index_of(dbg_address)] = dbg_new_word;
                dbg_apply = 1'b0;
            end

            // Retire the requests
            i_accept = ($urandom_range(0, 3) != 0);
            if (i_req && i_grant) begin
                ops_i++;
                if (i_accept) begin
                    i_pending = 1'b0;
                    case ($urandom_range(0, 7))
                        0: next_i_addr = BASE + 4 * $urandom_range(0, WORDS - 1);   // jump
                        default: next_i_addr = (i_addr == LAST) ? BASE : i_addr + 4; // sequential
                    endcase
                end
            end
            if (d_req && d_grant) begin
                ops_d++;
                d_pending = 1'b0;
            end
            // Debug response
            if (dbg_state == 2 && dbg_d.d_valid && dbg_h.d_ready) begin
                if (dbg_d.d.denied !== dbg_exp_denied)
                    fail($sformatf("random: debug denied=%0b, want %0b (addr %08h)", dbg_d.d.denied,
                                   dbg_exp_denied, dbg_address));
                if (dbg_is_get && !dbg_exp_denied && dbg_d.d.data !== dbg_exp_data)
                    fail($sformatf("random: debug read %08h got %08h want %08h", dbg_address,
                                   dbg_d.d.data, dbg_exp_data));
                ops_dbg++;
                dbg_state = 0;
            end
            dbg_fired = (dbg_state == 1 && dbg_d.a_ready);
            if (dbg_fired) dbg_state = 2;
            next();
            if (dbg_fired) dbg_h.a_valid = 1'b0;
            if (!d_pending) begin d_req = 1'b0; d_write = 1'b0; end
            if (!i_pending) i_req = 1'b0;
        end
        $display("random test: %0d instruction grants, %0d data grants, %0d debug accesses",
                 ops_i, ops_d, ops_dbg);
        if (ops_i < 5000 || ops_d < 2000 || ops_dbg < 500) fail("random test made too little progress");
    endtask

    initial begin
        #50_000_000;
        $fatal(1, "AURIGA_CORE_TCM_FAIL: timeout");
    end
endmodule
