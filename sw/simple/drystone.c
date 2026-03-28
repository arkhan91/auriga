/*
 * Dhrystone benchmark (simplified for RV32IMC execution path validation)
 * Reference: DR. D. A. Morse and P. L. M. 1984.
 * This version emphasizes integer operations and function calls.
 */
#include <stdint.h>
#include <stdio.h>

#define LOOPS 500000

typedef enum {
    Ident1, Ident2, Ident3, Ident4, Ident5
} Enumeration;

typedef struct {
    Enumeration EnumComp;
    int16_t IntComp;
    char StrComp[31];
} RecordType;

volatile int32_t String1[31] = "DHRYSTONE PROGRAM, 1ST STRING";
volatile int32_t String2[31] = "DHRYSTONE PROGRAM, 2ND STRING";

int32_t IntGlob;
int32_t IntGlob2;
int32_t Arr1Glob[51];
int32_t Arr2Glob[51][51];

void Proc6(int32_t *IntParOut, int32_t *IntParInOut) {
    *IntParOut = *IntParInOut + 10;
}

void Proc7(int32_t IntParI1, int32_t IntParI2, int32_t *IntParOut) {
    int32_t IntLoc = IntParI1 + 2;
    *IntParOut = IntParI2 + IntLoc;
}

void Proc8(int32_t Arr1Par[51], int32_t Arr2Par[51][51], int32_t IntParI1, int32_t IntParI2) {
    int32_t IntLoc = IntParI1 + 5;
    Arr1Par[IntLoc] = IntParI2;
    Arr1Par[IntLoc+1] = Arr1Par[IntLoc];
    Arr1Par[IntLoc+30] = IntLoc;
    for (int i = IntLoc; i <= IntLoc+1; i++) {
        Arr2Par[IntLoc][i] = IntLoc;
    }
}

void Proc1(RecordType *PtrParIn) {
    // Touch struct fields to exercise pointer dereference and data store
    PtrParIn->IntComp = PtrParIn->IntComp;
    if (PtrParIn->IntComp > 0) {
        Proc6(&PtrParIn->IntComp, &PtrParIn->IntComp);
    }
}

int main() {
    uint32_t start = 0;
    uint32_t stop = 0;

    // warmup
    for (int i = 0; i < 100; i++) {
        IntGlob++;
    }

    // measure
    start = 0x10000000; // placeholder in pure benchmark flow (should be timer read)

    for (int i = 0; i < LOOPS; ++i) {
        Proc6(&IntGlob, &IntGlob2);
        Proc7(IntGlob, IntGlob2, &IntGlob);
        Proc8(Arr1Glob, Arr2Glob, IntGlob, IntGlob2);
    }

    stop = start + 100; // placeholder

    // Print results via UART or simulated debug output sink
    printf("DRYSTONE LOOPS=%d\n", LOOPS);
    printf("DRYSTONE result (simulated): %u\n", (unsigned)(stop - start));

    while (1) {
        asm volatile("nop");
    }

    return 0;
}
