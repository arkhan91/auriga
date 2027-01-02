// Checks the access semantics of the register block generated from sem_regs.json.
module tb_reggen_sem;
    import tlul_pkg::*;
    import sem_reg_pkg::*;

    logic        clk = 1'b0;
    logic        rst_n = 1'b0;
    tl_h2d_t     h2d = '0;
    tl_d2h_t     d2h;
    sem_reg2hw_t reg2hw;
    sem_hw2reg_t hw2reg = '0;
    sem_hw2reg_t during = '0;   // applied only in the accept cycle of a write
    int          errors = 0;
    int          kick_cycles = 0;
    int          en_qe_cycles = 0;

    always #5 clk = ~clk;

    sem_reg_tlul dut (
        .clk_i(clk), .arst_ni(rst_n), .host_i(h2d), .device_o(d2h),
        .reg2hw_o(reg2hw), .hw2reg_i(hw2reg)
    );

    always @(posedge clk) begin
        if (reg2hw.ctrl_kick) kick_cycles++;
        if (reg2hw.ctrl_en_qe) en_qe_cycles++;
    end

    task automatic access(input logic write, input logic [31:0] addr, input logic [31:0] data,
                          input logic [3:0] mask, output logic [31:0] rdata, output logic denied);
        sem_hw2reg_t idle;
        @(negedge clk);
        idle = hw2reg;
        h2d.a_valid = 1'b1;
        h2d.a.opcode = !write ? TL_A_GET : (mask == 4'hF ? TL_A_PUT_FULL : TL_A_PUT_PARTIAL);
        h2d.a.size = 2'd2;
        h2d.a.address = addr;
        h2d.a.mask = mask;
        h2d.a.data = data;
        h2d.d_ready = 1'b1;
        hw2reg = hw2reg | during;
        @(negedge clk);
        h2d.a_valid = 1'b0;
        hw2reg = idle;
        during = '0;
        if (!d2h.d_valid) begin
            $error("no response for %h", addr);
            errors++;
        end
        rdata = d2h.d.data;
        denied = d2h.d.denied;
        @(negedge clk);
    endtask

    task automatic wr(input logic [31:0] addr, input logic [31:0] data, input logic [3:0] mask = 4'hF);
        logic [31:0] rdata;
        logic denied;
        access(1'b1, addr, data, mask, rdata, denied);
        if (denied) begin
            $error("write %h denied", addr);
            errors++;
        end
    endtask

    task automatic expect_read(input logic [31:0] addr, input logic [31:0] want, input string what);
        logic [31:0] rdata;
        logic denied;
        access(1'b0, addr, '0, 4'hF, rdata, denied);
        if (denied || rdata !== want) begin
            $error("%s: read %h = %h (denied %b), want %h", what, addr, rdata, denied, want);
            errors++;
        end
    endtask

    task automatic expect_denied(input logic write, input logic [31:0] addr, input string what);
        logic [31:0] rdata;
        logic denied;
        access(write, addr, 32'hFFFF_FFFF, 4'hF, rdata, denied);
        if (!denied) begin
            $error("%s: access to %h was not denied", what, addr);
            errors++;
        end
    endtask

    task automatic check(input logic ok, input string what);
        if (!ok) begin
            $error("%s", what);
            errors++;
        end
    endtask

    task automatic pulse_hw(input sem_hw2reg_t value);
        @(negedge clk);
        hw2reg = value;
        @(negedge clk);
        hw2reg = '0;
    endtask

    initial begin
        sem_hw2reg_t h;
        repeat (3) @(negedge clk);
        rst_n = 1'b1;

        expect_read(32'h00, 32'h0000_A500, "CTRL reset");
        expect_read(32'h08, 32'h0000_000F, "IRQ_TEST reset");
        expect_read(32'h28, 32'h0000_0011, "SCRATCH[1] reset");

        wr(32'h00, 32'h0000_0003);
        expect_read(32'h00, 32'h0000_0001, "WO reads 0, RW stores");
        check(kick_cycles == 1, "WO field must pulse for exactly one cycle");
        check(en_qe_cycles == 1, "qe must pulse once per write");
        wr(32'h00, 32'h0000_3C00, 4'b0010);
        expect_read(32'h00, 32'h0000_3C01, "partial write touches only its lane");
        check(en_qe_cycles == 1, "qe must not pulse for an untouched lane");
        check(reg2hw.ctrl_mode == 8'h3C && reg2hw.ctrl_en, "reg2hw values");

        h = '0;
        h.irq_state_done_set = 1'b1;
        h.irq_state_err_set = 8'hFF;
        pulse_hw(h);
        expect_read(32'h04, 32'h0000_FF01, "W1C set by hardware");
        wr(32'h04, 32'h0000_0000);
        expect_read(32'h04, 32'h0000_FF01, "W1C ignores writing 0");
        wr(32'h04, 32'h0000_0F01);
        expect_read(32'h04, 32'h0000_F000, "W1C clears the written ones");
        wr(32'h04, 32'h0000_FF00, 4'b0001);
        expect_read(32'h04, 32'h0000_F000, "W1C respects byte enables");
        during.irq_state_done_set = 1'b1;
        wr(32'h04, 32'h0000_0001);
        expect_read(32'h04, 32'h0000_F001, "W1C hardware set wins over clear");
        hw2reg.irq_state_busy = 1'b1;
        expect_read(32'h04, 32'h8000_F001, "RO field in a W1C register");

        wr(32'h08, 32'h0000_0005);
        expect_read(32'h08, 32'h0000_000A, "RW1C clears the written ones");

        wr(32'h0C, 32'h0000_0005);
        wr(32'h0C, 32'h0000_0002);
        wr(32'h0C, 32'h0000_0000);
        expect_read(32'h0C, 32'h0000_0007, "W1S accumulates ones");
        h = '0;
        h.enable_set_data_clr = 32'h1;
        pulse_hw(h);
        expect_read(32'h0C, 32'h0000_0006, "W1S cleared by hardware");
        during.enable_set_data_clr = 32'h2;
        wr(32'h0C, 32'h0000_0002);
        expect_read(32'h0C, 32'h0000_0006, "W1S software set wins over clear");

        hw2reg.id_data = 32'hCAFE_F00D;
        expect_read(32'h10, 32'hCAFE_F00D, "RO register");
        expect_denied(1'b1, 32'h10, "write to RO");
        expect_denied(1'b0, 32'h14, "unmapped read");
        expect_denied(1'b1, 32'h100, "unmapped write");
        expect_denied(1'b0, 32'h24, "gap between array elements");

        wr(32'h30, 32'h1234_5678);
        expect_read(32'h30, 32'h1234_5678, "SCRATCH[2]");
        expect_read(32'h20, 32'h0000_0011, "SCRATCH[0] unchanged");
        check(reg2hw.scratch_data[2] == 32'h1234_5678, "array reg2hw");

        if (errors != 0)
            $fatal(1, "REGGEN_SEM_FAILED: %0d errors", errors);
        $display("REGGEN_SEM_PASSED");
        $finish;
    end
endmodule
