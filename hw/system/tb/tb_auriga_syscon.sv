// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
`timescale 1ns/1ps

module tb_auriga_syscon;
    import tlul_pkg::*;

    localparam logic [31:0] BASE = 32'hF000_0000;
    localparam logic [31:0] REG_STATUS      = BASE + 32'h00;
    localparam logic [31:0] REG_RESET_CTRL  = BASE + 32'h04;
    localparam logic [31:0] REG_CLOCK_CTRL  = BASE + 32'h08;
    localparam logic [31:0] REG_RESET_CAUSE = BASE + 32'h0C;
    localparam logic [31:0] REG_SOC_ID      = BASE + 32'h10;
    localparam logic [31:0] REG_SOC_VERSION = BASE + 32'h14;
    localparam logic [31:0] REG_SOC_CONFIG  = BASE + 32'h18;
    localparam logic [31:0] REG_SW_IRQ      = BASE + 32'h1C;
    localparam logic [31:0] REG_SCRATCH0    = BASE + 32'h20;
    localparam logic [31:0] REG_SCRATCH1    = BASE + 32'h24;
    localparam logic [31:0] REG_CLOCK_EN      = BASE + 32'h40;
    localparam logic [31:0] REG_RESET_HOLD    = BASE + 32'h44;
    localparam logic [31:0] REG_DOMAIN_STATUS = BASE + 32'h48;

    // Domains of this bench: 0 automatic, 1 software, 2 peripheral (register bit d+1).
    localparam int unsigned NUM_CLOCK_DOMAINS = 3;

    logic clk = 1'b0;
    logic arst_n = 1'b0;
    tl_h2d_t host;
    tl_d2h_t device;
    logic system_reset_n;
    logic core_reset_n;
    logic peripheral_reset_n;
    logic peripheral_clock_enable;
    logic software_irq;
    logic debug_halted = 1'b0;
    logic response_denied;
    logic [31:0] response_data;
    logic [2:0] response_opcode;
    logic [3:0] source_counter = 4'd0;

    logic core_sleep = 1'b0;
    logic core_busy = 1'b0;
    logic core_clk;
    logic core_isolate;
    logic [NUM_CLOCK_DOMAINS-1:0] domain_busy = '0;
    logic [NUM_CLOCK_DOMAINS-1:0] domain_active = '0;
    logic [NUM_CLOCK_DOMAINS-1:0] domain_clk;
    logic [NUM_CLOCK_DOMAINS-1:0] domain_reset_n;
    logic [NUM_CLOCK_DOMAINS-1:0] domain_isolate;

    always #5 clk = ~clk;

    // Rising edges seen on each gated clock
    int unsigned core_edges = 0;
    int unsigned domain_edges [NUM_CLOCK_DOMAINS] = '{default: 0};
    always @(posedge core_clk) core_edges++;
    for (genvar d = 0; d < NUM_CLOCK_DOMAINS; d++) begin : gen_edges
        always @(posedge domain_clk[d]) domain_edges[d]++;
    end

    // Over `cycles` root-clock cycles a gated clock either follows it or stays still.
    task automatic expect_clocks(input logic core_runs,
                                 input logic [NUM_CLOCK_DOMAINS-1:0] domains_run,
                                 input string what);
        int unsigned core_start;
        int unsigned start [NUM_CLOCK_DOMAINS];
        repeat (2) @(negedge clk);
        core_start = core_edges;
        start = domain_edges;
        repeat (4) @(negedge clk);
        if (core_edges - core_start != (core_runs ? 4 : 0))
            $fatal(1, "%s: core clock gave %0d edges", what, core_edges - core_start);
        for (int d = 0; d < NUM_CLOCK_DOMAINS; d++) begin
            if (domain_edges[d] - start[d] != (domains_run[d] ? 4 : 0))
                $fatal(1, "%s: domain %0d clock gave %0d edges", what, d,
                       domain_edges[d] - start[d]);
        end
    endtask

    // Debug window stub: only 0x028 and 0x100 exist.
    logic [11:0] debug_reg_addr;
    logic        debug_reg_we;
    logic [31:0] debug_reg_wdata;
    logic        debug_write_seen = 1'b0;
    logic [31:0] debug_write_data;

    auriga_syscon #(
        .SOC_VERSION(32'h0002_0304),
        .NUM_IRQ_SOURCES(6),
        .NUM_HOSTS(4),
        .NUM_DEVICES(9),
        .NUM_DMA_MASTERS(2),
        .SOFT_RESET_CYCLES(2),
        .NUM_CLOCK_DOMAINS(NUM_CLOCK_DOMAINS),
        .AUTO_DOMAIN_MASK(3'b001),
        .PERIPHERAL_DOMAIN_MASK(3'b100)
    ) u_syscon (
        .clk_i(clk),
        .arst_ni(arst_n),
        .host_i(host),
        .device_o(device),
        .debug_halted_i(debug_halted),
        .system_reset_ni_o(system_reset_n),
        .core_reset_ni_o(core_reset_n),
        .peripheral_reset_ni_o(peripheral_reset_n),
        .peripheral_clock_enable_o(peripheral_clock_enable),
        .software_irq_o(software_irq),
        .core_sleep_i(core_sleep),
        .core_busy_i(core_busy),
        .core_clk_o(core_clk),
        .core_isolate_o(core_isolate),
        .domain_busy_i(domain_busy),
        .domain_active_i(domain_active),
        .domain_clk_o(domain_clk),
        .domain_reset_no(domain_reset_n),
        .domain_isolate_o(domain_isolate),
        .debug_reg_addr_o(debug_reg_addr),
        .debug_reg_we_o(debug_reg_we),
        .debug_reg_wdata_o(debug_reg_wdata),
        .debug_reg_rdata_i(32'hD0D0_0000 | {20'b0, debug_reg_addr}),
        .debug_reg_error_i(debug_reg_addr != 12'h028 && debug_reg_addr != 12'h100)
    );

    always @(posedge clk) begin
        if (debug_reg_we) begin
            debug_write_seen <= 1'b1;
            debug_write_data <= debug_reg_wdata;
        end
    end

    task automatic access(
        input logic [2:0] opcode,
        input logic [31:0] address,
        input logic [31:0] data,
        input logic [3:0] mask,
        output logic denied,
        output logic [31:0] read_data
    );
        @(negedge clk);
        host.a_valid = 1'b1;
        host.a = '0;
        host.a.opcode = opcode;
        host.a.size = 2'd2;
        host.a.source = source_counter;
        host.a.address = address;
        host.a.mask = mask;
        host.a.data = data;
        host.d_ready = 1'b0;

        @(posedge clk);
        if (!device.a_ready)
            $fatal(1, "System controller did not accept an idle request");

        @(negedge clk);
        host.a_valid = 1'b0;
        host.d_ready = 1'b1;
        if (!device.d_valid)
            $fatal(1, "System controller did not return a response");
        denied = device.d.denied;
        read_data = device.d.data;
        response_opcode = device.d.opcode;
        if (device.d.source != source_counter)
            $fatal(1, "System controller did not preserve the TileLink source");

        @(posedge clk);
        @(negedge clk);
        host.d_ready = 1'b0;
        source_counter++;
    endtask

    task automatic read32(input logic [31:0] address, output logic [31:0] value);
        logic denied;
        access(TL_A_GET, address, '0, 4'b1111, denied, value);
        if (denied)
            $fatal(1, "Read of %08h was denied", address);
    endtask

    task automatic write32(input logic [31:0] address, input logic [31:0] value);
        logic denied;
        logic [31:0] ignored;
        access(TL_A_PUT_FULL, address, value, 4'b1111, denied, ignored);
        if (denied)
            $fatal(1, "Write of %08h was denied", address);
    endtask

    // Release order after the external reset: system, then the device domains, then the core.
    task automatic expect_ordered_release(input string what);
        @(posedge clk);
        #1;
        if (system_reset_n || core_reset_n || peripheral_reset_n || |domain_reset_n)
            $fatal(1, "%s: reset was released before the synchronizer completed", what);
        @(posedge clk);
        #1;
        if (!system_reset_n || core_reset_n || peripheral_reset_n || |domain_reset_n)
            $fatal(1, "%s: only the system reset should release first", what);
        @(posedge clk);
        #1;
        if (core_reset_n || !peripheral_reset_n || !(&domain_reset_n))
            $fatal(1, "%s: the device domains should release second", what);
        @(posedge clk);
        #1;
        if (!core_reset_n || !peripheral_clock_enable)
            $fatal(1, "%s: the core should release last", what);
    endtask

    logic denied;
    logic [31:0] data;
    logic [31:0] ignored;

    initial begin
        host = '0;
        repeat (2) @(posedge clk);
        @(negedge clk);
        arst_n = 1'b1;
        expect_ordered_release("power-on");

        // Identification
        read32(REG_SOC_ID, data);
        if (data != 32'h4155_5247)
            $fatal(1, "Wrong SoC ID %08h", data);
        read32(REG_SOC_VERSION, data);
        if (data != 32'h0002_0304)
            $fatal(1, "Wrong SoC version %08h", data);
        read32(REG_SOC_CONFIG, data);
        if (data != {12'b0, 4'd2, 4'd9, 4'd4, 8'd6})
            $fatal(1, "Wrong SoC configuration %08h", data);

        read32(REG_STATUS, data);
        if (data[0] != 1'b1 || data[3] != 1'b1 || data[4] || data[5])
            $fatal(1, "Wrong status %08h", data);
        debug_halted = 1'b1;
        read32(REG_STATUS, data);
        if (!data[4])
            $fatal(1, "Status does not show the debug halt");
        debug_halted = 1'b0;

        // Peripheral clock enable and reset hold
        write32(REG_CLOCK_CTRL, 32'b0);
        if (peripheral_clock_enable)
            $fatal(1, "Peripheral clock enable could not be disabled");
        write32(REG_CLOCK_CTRL, 32'b1);
        if (!peripheral_clock_enable)
            $fatal(1, "Peripheral clock enable could not be restored");

        write32(REG_RESET_CTRL, 32'h2);
        if (peripheral_reset_n || peripheral_clock_enable)
            $fatal(1, "Peripheral reset could not be asserted");
        read32(REG_STATUS, data);
        if (data[2] != 1'b1)
            $fatal(1, "Status did not report the peripheral reset");
        write32(REG_RESET_CTRL, 32'h0);
        if (!peripheral_reset_n)
            $fatal(1, "Peripheral reset could not be released");

        // Reset cause: the power-on reset is recorded, and clearing it sticks
        read32(REG_RESET_CAUSE, data);
        if (data != 32'h1)
            $fatal(1, "Reset cause after power-on should be external only: %08h", data);
        write32(REG_RESET_CAUSE, 32'h1);
        read32(REG_RESET_CAUSE, data);
        if (data != 32'h0)
            $fatal(1, "Reset cause did not clear: %08h", data);

        // Scratch registers, including byte lanes, and the software interrupt
        write32(REG_SCRATCH0, 32'hA5A5_5A5A);
        write32(REG_SCRATCH1, 32'h1234_5678);
        access(TL_A_PUT_PARTIAL, REG_SCRATCH0, 32'h0000_EE00, 4'b0010, denied, ignored);
        if (denied)
            $fatal(1, "Partial scratch write was denied");
        read32(REG_SCRATCH0, data);
        if (data != 32'hA5A5_EE5A)
            $fatal(1, "Byte-enable scratch write failed: %08h", data);
        write32(REG_SW_IRQ, 32'h1);
        if (!software_irq)
            $fatal(1, "Software interrupt did not assert");
        read32(REG_STATUS, data);
        if (!data[5])
            $fatal(1, "Status did not report the software interrupt");
        write32(REG_SW_IRQ, 32'h0);
        if (software_irq)
            $fatal(1, "Software interrupt did not clear");

        // The reset must wait for the response: hold the response off and check
        // that nothing happens until it is accepted.
        @(negedge clk);
        host.a_valid = 1'b1;
        host.a = '0;
        host.a.opcode = TL_A_PUT_FULL;
        host.a.size = 2'd2;
        host.a.source = 4'd9;
        host.a.address = REG_RESET_CTRL;
        host.a.mask = 4'b1111;
        host.a.data = 32'h1;
        host.d_ready = 1'b0;
        @(negedge clk);
        host.a_valid = 1'b0;
        repeat (4) begin
            @(negedge clk);
            if (!core_reset_n)
                $fatal(1, "Core reset started before the response was accepted");
        end
        if (!device.d_valid)
            $fatal(1, "Reset control response disappeared");
        host.d_ready = 1'b1;
        @(posedge clk);
        #1;
        host.d_ready = 1'b0;
        if (core_reset_n)
            $fatal(1, "Core reset did not start once the response was accepted");
        repeat (3) @(negedge clk);
        write32(REG_RESET_CAUSE, 32'h2);

        // Core soft reset: starts after the response, lasts two cycles, clears itself,
        // is recorded, and leaves scratch and cause alone.
        access(TL_A_PUT_FULL, REG_RESET_CTRL, 32'h1, 4'b1111, denied, ignored);
        if (denied)
            $fatal(1, "Core reset request was denied");
        #1;
        if (core_reset_n)
            $fatal(1, "Core reset did not start after the response");
        @(negedge clk);
        #1;
        if (core_reset_n)
            $fatal(1, "Core reset ended before two cycles");
        @(negedge clk);
        #1;
        if (!core_reset_n)
            $fatal(1, "Core reset did not self-clear");
        if (!system_reset_n || !peripheral_reset_n)
            $fatal(1, "Core soft reset disturbed other reset domains");
        read32(REG_RESET_CAUSE, data);
        if (data != 32'h2)
            $fatal(1, "Reset cause after soft reset should be software only: %08h", data);
        read32(REG_SCRATCH1, data);
        if (data != 32'h1234_5678)
            $fatal(1, "Scratch did not survive the core reset");
        write32(REG_RESET_CAUSE, 32'h2);
        read32(REG_RESET_CAUSE, data);
        if (data != 32'h0)
            $fatal(1, "Software reset cause did not clear");

        // Denied accesses leave no side effects
        access(TL_A_PUT_FULL, REG_STATUS, 32'hFFFF_FFFF, 4'b1111, denied, ignored);
        if (!denied)
            $fatal(1, "Write to a read-only register was not denied");
        access(TL_A_PUT_FULL, REG_SOC_ID, 32'h0, 4'b1111, denied, ignored);
        if (!denied)
            $fatal(1, "Write to SOC_ID was not denied");
        access(TL_A_GET, BASE + 32'h34, '0, 4'b1111, denied, data);
        if (!denied || data != 32'b0)
            $fatal(1, "Unmapped register was not denied");
        access(TL_A_PUT_FULL, BASE + 32'h34, 32'h1, 4'b1111, denied, ignored);
        if (!denied)
            $fatal(1, "Write to an unmapped register was not denied");

        // The debug window is forwarded; offsets the monitor rejects are denied.
        read32(BASE + 32'h28, data);
        if (data != 32'hD0D0_0028)
            $fatal(1, "Debug status read was not forwarded: %08h", data);
        read32(BASE + 32'h100, data);
        if (data != 32'hD0D0_0100)
            $fatal(1, "Debug monitor read was not forwarded: %08h", data);
        access(TL_A_GET, BASE + 32'h30, '0, 4'b1111, denied, data);
        if (!denied || data != 32'b0)
            $fatal(1, "Debug offset rejected by the monitor was not denied");
        if (debug_write_seen)
            $fatal(1, "A debug write was seen before any was issued");
        write32(BASE + 32'h28, 32'hCAFE_F00D);
        if (!debug_write_seen || debug_write_data != 32'hCAFE_F00D)
            $fatal(1, "Debug write was not forwarded");
        access(TL_A_GET, REG_SCRATCH0 + 32'h2, '0, 4'b1111, denied, data);
        if (!denied)
            $fatal(1, "Misaligned access was not denied");
        read32(REG_SCRATCH0, data);
        if (data != 32'hA5A5_EE5A)
            $fatal(1, "A denied access changed state");

        // External reset: asynchronous assertion, synchronous release
        @(negedge clk);
        arst_n = 1'b0;
        #1;
        if (system_reset_n || core_reset_n || peripheral_reset_n || |domain_reset_n)
            $fatal(1, "External reset was not asserted asynchronously");
        repeat (2) @(posedge clk);
        @(negedge clk);
        arst_n = 1'b1;
        expect_ordered_release("external reset");
        read32(REG_RESET_CAUSE, data);
        if (data != 32'h1)
            $fatal(1, "External reset not recorded: %08h", data);
        read32(REG_SCRATCH0, data);
        if (data != 32'h0)
            $fatal(1, "Scratch survived an external reset");

        // Domain registers: core and automatic domains are fixed, the rest are enabled.
        read32(REG_CLOCK_EN, data);
        if (data != 32'hF)
            $fatal(1, "CLOCK_EN reset value %08h", data);
        write32(REG_CLOCK_EN, 32'h0);
        read32(REG_CLOCK_EN, data);
        if (data != 32'h3)
            $fatal(1, "Core or automatic domain could be disabled: %08h", data);
        write32(REG_RESET_HOLD, 32'h3);
        read32(REG_RESET_HOLD, data);
        if (data != 32'h0 || !domain_reset_n[0] || !core_reset_n)
            $fatal(1, "Core or automatic domain could be held in reset: %08h", data);
        access(TL_A_PUT_FULL, REG_DOMAIN_STATUS, 32'h0, 4'b1111, denied, ignored);
        if (!denied)
            $fatal(1, "Write to DOMAIN_STATUS was not denied");

        // Disabled domains stop and are isolated; the automatic one runs only with work.
        if (domain_isolate != 3'b110)
            $fatal(1, "Disabled domains are not isolated: %b", domain_isolate);
        expect_clocks(1'b1, 3'b000, "all domains disabled and idle");
        domain_active = 3'b111;
        expect_clocks(1'b1, 3'b111, "outstanding bus work keeps the clocks running");
        domain_active = 3'b000;
        write32(REG_CLOCK_EN, 32'hF);
        expect_clocks(1'b1, 3'b110, "software domains enabled");
        if (domain_isolate != 3'b000)
            $fatal(1, "Enabled domains stayed isolated: %b", domain_isolate);

        // A reset hold is isolated at once but waits for the outstanding request.
        domain_busy = 3'b010;
        domain_active = 3'b010;
        write32(REG_RESET_HOLD, 32'h4);
        repeat (3) @(negedge clk);
        if (!domain_reset_n[1] || !domain_isolate[1])
            $fatal(1, "Domain reset did not wait for its bus request");
        read32(REG_DOMAIN_STATUS, data);
        if (data != 32'h0000_000D)
            $fatal(1, "Domain status while draining: %08h", data);
        domain_busy = '0;
        domain_active = '0;
        repeat (2) @(negedge clk);
        if (domain_reset_n != 3'b101)
            $fatal(1, "Domain reset was not taken after the drain: %b", domain_reset_n);
        expect_clocks(1'b1, 3'b100, "held domain stops its clock");
        read32(REG_DOMAIN_STATUS, data);
        if (data != 32'h0004_0009)
            $fatal(1, "Domain status while held: %08h", data);
        write32(REG_RESET_HOLD, 32'h0);
        if (!domain_reset_n[1] || domain_isolate[1])
            $fatal(1, "Domain reset did not release");

        // CLOCK_CTRL and the peripheral hold act on the peripheral domain only.
        write32(REG_CLOCK_CTRL, 32'h0);
        expect_clocks(1'b1, 3'b010, "peripheral clocks disabled");
        write32(REG_CLOCK_CTRL, 32'h1);
        write32(REG_RESET_CTRL, 32'h2);
        repeat (2) @(negedge clk);
        if (domain_reset_n != 3'b011 || peripheral_reset_n)
            $fatal(1, "Peripheral hold reset the wrong domains: %b", domain_reset_n);
        write32(REG_RESET_CTRL, 32'h0);

        // The core clock stops while it sleeps, and runs during a core reset.
        core_sleep = 1'b1;
        expect_clocks(1'b0, 3'b110, "core asleep");
        read32(REG_STATUS, data);
        if (!data[6])
            $fatal(1, "Status does not show the sleeping core");
        core_sleep = 1'b0;
        expect_clocks(1'b1, 3'b110, "core awake");

        // A core reset waits for the core's outstanding bus request.
        core_busy = 1'b1;
        write32(REG_RESET_CTRL, 32'h1);
        core_sleep = 1'b1;
        repeat (4) @(negedge clk);
        if (!core_reset_n || !core_isolate)
            $fatal(1, "Core reset did not wait for the bus request");
        read32(REG_STATUS, data);
        if (!data[1])
            $fatal(1, "Status does not show the pending core reset");
        core_busy = 1'b0;
        @(posedge clk);
        #1;
        if (core_reset_n)
            $fatal(1, "Core reset was not taken after the drain");
        @(posedge core_clk);        // a sleeping core is clocked during its reset
        core_sleep = 1'b0;
        repeat (3) @(negedge clk);
        if (!core_reset_n || core_isolate)
            $fatal(1, "Core reset did not complete");

        $display("PASS: Auriga system controller");
        $finish;
    end

    initial begin
        #200000;
        $fatal(1, "Auriga system controller test timed out");
    end
endmodule
