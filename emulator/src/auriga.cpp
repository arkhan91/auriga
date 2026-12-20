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
    auriga->arst_ni = 0;         // Hold reset from the start so nothing runs before gen_reset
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
	
  // Instantiate DUT and trace object. +notrace skips the waveform (much faster for long runs).
	Vauriga_harness *auriga = new Vauriga_harness();
	TRACETYPE *tfp = nullptr;
	if (*Verilated::threadContextp()->commandArgsPlusMatch("notrace") == '\0') {
		tfp = new TRACETYPE();
		auriga->trace(tfp,99); // Trace up to 99 levels
		tfp->open(TRACEFILE); // tracefile
	}
	
  // Initialize states and generate reset
  init_states (&T, auriga, tfp);
  gen_reset (&T, auriga, tfp, 3);
  Verilated::assertOn(true);

  // Run until the harness calls $finish (smoke pass or +max_cycles reached).
  // The bound only protects against a harness that never finishes (T * 10 must fit 32 bits).
  const uint32_t max_ticks = 400000000u;
  while (!Verilated::gotFinish() && T < max_ticks) {
    tick(&T, auriga, tfp, 1);
  }
  tick(&T, auriga, tfp, 2);  // show the final state in the waveform
  // Finish simulation
  if (tfp) tfp->close();
	delete auriga;
  delete tfp;
  
  return 0;

}