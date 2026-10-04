// **************************************************************************************
// Testbench: apb_system_tb
// Description:
//     Testbench for verifying the APB bus system. Instantiates the APB system and 
//     applies read and write transactions through the requestor modules.
// **************************************************************************************

`timescale 1ns/1ps

module apb_system_tb;

    // Instantiate the APB system
    apb_system u_apb_system();

    // Monitor APB transactions (optional)
    initial begin
        $monitor("Time: %0t | Master 0 Addr: 0x%h | Write: %b | WData: 0x%h | Read Data: 0x%h | Ready: %b | Error: %b",
                 $time,
                 u_apb_system.master_if[0].paddr,
                 u_apb_system.master_if[0].pwrite,
                 u_apb_system.master_if[0].pwdata,
                 u_apb_system.master_if[0].prdata,
                 u_apb_system.master_if[0].pready,
                 u_apb_system.master_if[0].pslverr);
        
        $monitor("Time: %0t | Master 1 Addr: 0x%h | Write: %b | WData: 0x%h | Read Data: 0x%h | Ready: %b | Error: %b",
                 $time,
                 u_apb_system.master_if[1].paddr,
                 u_apb_system.master_if[1].pwrite,
                 u_apb_system.master_if[1].pwdata,
                 u_apb_system.master_if[1].prdata,
                 u_apb_system.master_if[1].pready,
                 u_apb_system.master_if[1].pslverr);
    end

    // Simulation control
    initial begin
        // Run simulation for a specific time
        #1000;
        $finish;
    end

endmodule : apb_system_tb
