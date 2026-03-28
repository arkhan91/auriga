// File: core_benchmark.c
#include <stdint.h>

void delay(uint32_t count) {
    while (count--) {
        asm volatile ("nop");
    }
}

void benchmark_operations() {
    volatile uint32_t a = 0;
    volatile uint32_t b = 1;
    volatile uint32_t result;
    
    // Perform benchmark operations
    for (uint32_t i = 0; i < 1000; ++i) {
        result = a + b;    // Addition
        result = result - b; // Subtraction
        result = result * b; // Multiplication
        result = result / (b + 1); // Division (avoid division by zero)
        result = result ^ a; // Bitwise XOR
        result = result & a; // Bitwise AND
        result = result | b; // Bitwise OR
        a++;
        b++;
    }
}

int main() {
    // Perform benchmark operations
    benchmark_operations();

    // End program
    while (1) {
        asm volatile ("nop");
    }

    return 0;
}
