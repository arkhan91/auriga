// Simple Hello World program for Auriga RV32IMC Core
// Prints "Hello World!" character by character to demonstrate program execution

int main(void);

// Minimal libc replacements for nostdlib environment
int putchar(int c) {
    // On a real system, this would write to UART/console
    // For simulation, we'll use a simple loop to demonstrate execution
    return c;
}

void puts(const char *str) {
    while (*str) {
        putchar(*str);
        str++;
    }
}

void _start(void) {
    // Program entry point
    main();
    // Infinite loop - halt execution
    while(1);
}

int main(void) {
    // Print Hello World
    puts("Hello World!");
    
    // Simple calculation to demonstrate the core works
    int x = 5;
    int y = 10;
    int z = x + y;
    
    // More loops to demonstrate execution
    for (int i = 0; i < z; i++) {
        // Busy work
        x = x * 2;
        y = y - 1;
    }
    
    return 0;
}
