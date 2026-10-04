#include <atomic>
#include <thread>
#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
#include <math.h>
#include "Vauriga_harness.h"
#include "verilated.h"

#ifdef TRACE_FST
// generate FST trace files
#include "verilated_fst_c.h"
#define   TRACETYPE VerilatedFstC
#define   TRACEFILE "trace.fst"  
#else
// generate VCD trace files
#include "verilated_vcd_c.h"
#define   TRACETYPE VerilatedVcdC
#define   TRACEFILE "trace.vcd"  
#endif


uint32_t T = 0;

void tick (uint32_t* T,Vauriga_harness *auriga, TRACETYPE* tfp, int steps) {

  for (int i=0; i<steps;i++) {
    auriga-> eval();
    // Rising edge
    auriga->clk_i = 1;
    auriga-> eval();
    if (tfp) tfp->dump(*T * 10);

        // Falling edge
    auriga->clk_i = 0;
    auriga->eval();
    if (tfp) tfp->dump(*T * 10 + 5);

    (*T)++;
  }
}

void init_states (uint32_t* T, Vauriga_harness *auriga, TRACETYPE* tfp)
{
		auriga->clk_i   = 0;
    auriga->arst_ni = 1;         // Active low reset (deasserted)
    tick (T, auriga, tfp, 10);   // Stabilize signals
} // init_states()

void gen_reset (uint32_t* T, Vauriga_harness *auriga, TRACETYPE* tfp, int cycles)
{
   auriga->arst_ni = 0; // Assert reset
   tick (T, auriga, tfp, cycles);
   auriga->arst_ni = 1;  // Deassert reset
   tick (T, auriga, tfp, 10);
} // gen_reset()

int main (int argc, char **argv)
{
  // Initialize Verilator
	Verilated::commandArgs(argc, argv);
	Verilated::traceEverOn(true);


  Verilated::assertOn(false);
	
  // Instantiate DUT and trace object
	Vauriga_harness *auriga = new Vauriga_harness();
	TRACETYPE *tfp = new TRACETYPE();
	
  // Enable tracing
	auriga->trace(tfp,99); // Trace up to 99 levels
	tfp->open(TRACEFILE); // tracefile
	
  // Initialize states and generate reset
  init_states (&T, auriga, tfp);
  gen_reset (&T, auriga, tfp, 3);

  // Leave enough cycles for firmware startup and the emulator smoke test.
  tick(&T, auriga, tfp, 120);
  
  Verilated::assertOn(true);
  tick(&T,auriga,tfp,10);

  // Finish simulation
  tfp->close();
	delete auriga;
  delete tfp;
  
  return 0;

}