module core_tb;

    // Parameters
    localparam CLK_PERIOD = 10;

    // Signals
    logic clk;
    logic arst_n;

    // Instruction Memory Interface
    logic         inst_req;
    logic         inst_grnt;
    logic [31:0]  inst_addr;
    logic [31:0]  inst_data;
    logic         inst_valid;

    // Data Memory Interface
    logic         data_mem_req;
    logic         data_mem_grnt;
    logic [31:0]  data_mem_addr;
    logic [31:0]  data_mem_rdata;
    logic [31:0]  data_mem_wdata;
    logic         data_mem_valid;
    logic         data_mem_ren;
    logic         data_mem_wen;

    // Mock Memories
    logic [31:0] instruction_memory [0:255];  // Instruction memory (256 x 32-bit)
    logic [31:0] data_memory [0:255];         // Data memory (256 x 32-bit)

    // Clock Generation
    initial begin
        clk = 1'b0;
        forever #(CLK_PERIOD / 2) clk = ~clk;
    end

    // Asynchronous Reset
    initial begin
        arst_n = 1'b0;
        #(3 * CLK_PERIOD);
        arst_n = 1'b1;
    end

    // Instantiate Core Module (enable regfile debug print)
    core #(.DEBUG_REGFILE(1'b1)) u_core (
        .clk_i(clk),
        .arst_ni(arst_n),
        // Instruction Memory Interface
        .inst_req_o(inst_req),
        .inst_grnt_i(inst_grnt),
        .inst_addr_o(inst_addr),
        .inst_data_i(inst_data),
        .inst_valid_i(inst_valid),
        // Data Memory Interface
        .data_mem_req_o(data_mem_req),
        .data_mem_grnt_i(data_mem_grnt),
        .data_mem_addr_o(data_mem_addr),
        .data_mem_rdata_i(data_mem_rdata),
        .data_mem_wdata_o(data_mem_wdata),
        .data_mem_valid_o(data_mem_valid),
        .data_mem_ren_o(data_mem_ren),
        .data_mem_wen_o(data_mem_wen)
    );

    // Mock Instruction Memory Model
    always_comb begin
        if (inst_req && inst_grnt) begin
            inst_data = instruction_memory[inst_addr[31:2]]; // Address divided by 4 (word-aligned)
            inst_valid = 1'b1;
        end else begin
            inst_data = 32'b0;
            inst_valid = 1'b0;
        end
    end

    assign inst_grnt = 1'b1;  // Always grant instruction fetch

    // Mock Data Memory Model
    always_ff @(posedge clk or negedge arst_n) begin
        if (!arst_n) begin
            data_mem_rdata <= 32'b0;
        end else if (data_mem_valid && data_mem_grnt) begin
            if (data_mem_ren) begin
                data_mem_rdata <= data_memory[data_mem_addr[31:2]]; // Load
            end
            if (data_mem_wen) begin
                data_memory[data_mem_addr[31:2]] <= data_mem_wdata; // Store
            end
        end
    end

    assign data_mem_grnt = 1'b1; // Always grant memory access

    // Testbench Initialization
    initial begin


        // Load Instructions into Instruction Memory
        // Example Program:
        //   1. Load a value from memory.
        //   2. Add an immediate value.
        //   3. Store the result back to memory.
        instruction_memory[0] = 32'b00000000000100001000000110000011; // LW x3, 1(x2)
        instruction_memory[1] = 32'b00000000001000011000010010110111; // ADDI x5, x3, 2
        instruction_memory[2] = 32'b00000000010100101000000010100011; // SW x5, 4(x2)


        // Wait for Reset Deassertion
        @(posedge arst_n);

        // Run Simulation
        repeat (50) @(posedge clk);

        // Check Results
        $display("Data Memory[4] = %h", data_memory[4]); // Should contain 0x12 (0x10 + 0x2)
        if (data_memory[4] == 32'h00000012) begin
            $display("TEST PASSED");
        end else begin
            $display("TEST FAILED");
        end

        // Finish Simulation
        $finish;
    end

endmodule
