#include "Vrvc_decoder_tb.h"
#include "verilated.h"
#include "verilated_fst_c.h"

int main(int argc, char **argv) {
    Verilated::commandArgs(argc, argv);
    Vrvc_decoder_tb *tb = new Vrvc_decoder_tb;

    // Run for a fixed amount of cycles, or until $finish
    for (int i = 0; i < 10000 && !Verilated::gotFinish(); ++i) {
        tb->eval();
    }

    tb->final();
    delete tb;
    return 0;
}

