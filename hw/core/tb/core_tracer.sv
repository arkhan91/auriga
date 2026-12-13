// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
`timescale 1ns/1ps

// Simulation-only instruction trace printer for the core's `trace_o` port.
//
// Instantiate it next to a core built with TRACE_EN = 1. One line is written per
// trace record:
//
//   <cycle> <pc> (<insn>) <disassembly>  [x<rd> <= <value>] [mem ...] [trap|irq <cause>]
//
// Plusargs
//   +tracefile=<file>   write the log to a file (otherwise nothing is printed)
//   +tracestdout        print the log to the simulator output
module core_tracer (
    input logic                 clk_i,
    input logic                 arst_ni,
    input core_pkg::trace_t     trace_i
);
    import core_pkg::*;

    int unsigned cycle_q;
    int          log_fd;
    bit          to_stdout;
    string       log_name;

    initial begin
        log_fd = 0;
        to_stdout = $test$plusargs("tracestdout");
        if ($value$plusargs("tracefile=%s", log_name))
            log_fd = $fopen(log_name, "w");
    end

    function automatic string xr(input logic [4:0] r);
        return $sformatf("x%0d", r);
    endfunction

    // Text form of one 32-bit instruction.
    function automatic string disasm(input logic [31:0] i);
        logic [6:0]  op;
        logic [2:0]  f3;
        logic [6:0]  f7;
        logic [4:0]  rd, rs1, rs2;
        int          imm_i, imm_s, imm_b, imm_j;
        string       name;

        op  = i[6:0];
        f3  = i[14:12];
        f7  = i[31:25];
        rd  = i[11:7];
        rs1 = i[19:15];
        rs2 = i[24:20];
        imm_i = $signed({{20{i[31]}}, i[31:20]});
        imm_s = $signed({{20{i[31]}}, i[31:25], i[11:7]});
        imm_b = $signed({{19{i[31]}}, i[31], i[7], i[30:25], i[11:8], 1'b0});
        imm_j = $signed({{11{i[31]}}, i[31], i[19:12], i[20], i[30:21], 1'b0});

        case (op)
            7'b0110111: return $sformatf("lui %s, 0x%0x", xr(rd), i[31:12]);
            7'b0010111: return $sformatf("auipc %s, 0x%0x", xr(rd), i[31:12]);
            7'b1101111: return $sformatf("jal %s, %0d", xr(rd), imm_j);
            7'b1100111: return $sformatf("jalr %s, %0d(%s)", xr(rd), imm_i, xr(rs1));
            7'b1100011: begin
                case (f3)
                    3'b000: name = "beq";   3'b001: name = "bne";
                    3'b100: name = "blt";   3'b101: name = "bge";
                    3'b110: name = "bltu";  3'b111: name = "bgeu";
                    default: return "illegal";
                endcase
                return $sformatf("%s %s, %s, %0d", name, xr(rs1), xr(rs2), imm_b);
            end
            7'b0000011: begin
                case (f3)
                    3'b000: name = "lb";  3'b001: name = "lh";  3'b010: name = "lw";
                    3'b100: name = "lbu"; 3'b101: name = "lhu";
                    default: return "illegal";
                endcase
                return $sformatf("%s %s, %0d(%s)", name, xr(rd), imm_i, xr(rs1));
            end
            7'b0100011: begin
                case (f3)
                    3'b000: name = "sb";  3'b001: name = "sh";  3'b010: name = "sw";
                    default: return "illegal";
                endcase
                return $sformatf("%s %s, %0d(%s)", name, xr(rs2), imm_s, xr(rs1));
            end
            7'b0010011: begin
                case (f3)
                    3'b000: name = "addi";  3'b010: name = "slti";  3'b011: name = "sltiu";
                    3'b100: name = "xori";  3'b110: name = "ori";   3'b111: name = "andi";
                    3'b001: return $sformatf("slli %s, %s, %0d", xr(rd), xr(rs1), rs2);
                    3'b101: return $sformatf("%s %s, %s, %0d", i[30] ? "srai" : "srli",
                                             xr(rd), xr(rs1), rs2);
                    default: return "illegal";
                endcase
                return $sformatf("%s %s, %s, %0d", name, xr(rd), xr(rs1), imm_i);
            end
            7'b0110011: begin
                if (f7 == 7'b0000001) begin
                    case (f3)
                        3'b000: name = "mul";   3'b001: name = "mulh";
                        3'b010: name = "mulhsu"; 3'b011: name = "mulhu";
                        3'b100: name = "div";   3'b101: name = "divu";
                        3'b110: name = "rem";   default: name = "remu";
                    endcase
                end else begin
                    case (f3)
                        3'b000: name = i[30] ? "sub" : "add";
                        3'b001: name = "sll";   3'b010: name = "slt";
                        3'b011: name = "sltu";  3'b100: name = "xor";
                        3'b101: name = i[30] ? "sra" : "srl";
                        3'b110: name = "or";    default: name = "and";
                    endcase
                end
                return $sformatf("%s %s, %s, %s", name, xr(rd), xr(rs1), xr(rs2));
            end
            7'b0001111: return (f3 == 3'b001) ? "fence.i" : "fence";
            7'b1110011: begin
                if (f3 == 3'b000) begin
                    case (i[31:20])
                        12'h000: return "ecall";
                        12'h001: return "ebreak";
                        12'h302: return "mret";
                        12'h105: return "wfi";
                        default: return "illegal";
                    endcase
                end
                case (f3)
                    3'b001: name = "csrrw";  3'b010: name = "csrrs";  3'b011: name = "csrrc";
                    3'b101: name = "csrrwi"; 3'b110: name = "csrrsi"; 3'b111: name = "csrrci";
                    default: return "illegal";
                endcase
                if (f3[2])
                    return $sformatf("%s %s, 0x%0x, %0d", name, xr(rd), i[31:20], rs1);
                return $sformatf("%s %s, 0x%0x, %s", name, xr(rd), i[31:20], xr(rs1));
            end
            7'b0001011: begin
                case (f3)
                    3'b000: return $sformatf("aur.abs %s, %s", xr(rd), xr(rs1));
                    3'b001: return $sformatf("aur.min %s, %s, %s", xr(rd), xr(rs1), xr(rs2));
                    3'b010: return $sformatf("aur.max %s, %s, %s", xr(rd), xr(rs1), xr(rs2));
                    3'b011: return $sformatf("aur.minu %s, %s, %s", xr(rd), xr(rs1), xr(rs2));
                    3'b100: return $sformatf("aur.maxu %s, %s, %s", xr(rd), xr(rs1), xr(rs2));
                    3'b101: return $sformatf("aur.clz %s, %s", xr(rd), xr(rs1));
                    3'b110: return $sformatf("aur.cnt %s, %s", xr(rd), xr(rs1));
                    default: return $sformatf("aur.rev8 %s, %s", xr(rd), xr(rs1));
                endcase
            end
            default: return "unknown";
        endcase
    endfunction

    function automatic string describe(input trace_t t);
        string line;
        line = $sformatf("%08x (%08x) %s", t.pc, t.insn, disasm(t.insn));
        if (t.rd_addr != 5'd0)
            line = {line, $sformatf("  %s <= %08x", xr(t.rd_addr), t.rd_wdata)};
        if (t.mem_rmask != 4'b0)
            line = {line, $sformatf("  load  [%08x] mask=%04b data=%08x", t.mem_addr,
                                    t.mem_rmask, t.mem_rdata)};
        if (t.mem_wmask != 4'b0)
            line = {line, $sformatf("  store [%08x] mask=%04b data=%08x", t.mem_addr,
                                    t.mem_wmask, t.mem_wdata)};
        if (t.trap)
            line = {line, $sformatf("  TRAP cause=%0d", t.cause)};
        if (t.intr)
            line = {line, $sformatf("  IRQ preempts, cause=%0d", t.cause)};
        return line;
    endfunction

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            cycle_q <= 0;
        end else begin
            cycle_q <= cycle_q + 1;
            if (trace_i.valid) begin
                if (log_fd != 0)
                    $fdisplay(log_fd, "%0d %s", cycle_q, describe(trace_i));
                if (to_stdout)
                    $display("TRACE %0d %s", cycle_q, describe(trace_i));
            end
        end
    end

    final begin
        if (log_fd != 0)
            $fclose(log_fd);
    end
endmodule
