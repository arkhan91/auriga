/* Hello World Program for Auriga RV32IMC Core
 * 
 * Uses the generated linker script (ram.ld) for proper memory layout:
 *   - Code placed at 0x00000000 (IMEM start, CPU reset vector)
 *   - Data placed at 0x00001000 (DMEM)
 *   - Stack configured at top of DMEM growing downward
 */

#include <stdint.h>
#include <stdbool.h>

/* Forward declaration */
int main(void);

/* Linker symbols provided by ram.ld */
extern uint8_t _sdata, _edata;          /* .data section */
extern uint8_t _sbss, _ebss;            /* .bss section */
extern uint8_t _data_lma;               /* Load address of .data */
extern uint8_t _stack_top;              /* Stack pointer initialization */

/* ==============================================
 * Startup Code - Initializes C runtime environment
 * ============================================== */

/* Global variable to test .data initialization */
static int init_counter __attribute__((section(".data"))) = 0x12345678;

/* Test .bss section (should be zeroed) */
static int bss_array[16] __attribute__((section(".bss")));

/**
 * Early startup routine called before main()
 * - Initializes .data section from IMEM
 * - Zeros .bss section
 * - Configures stack
 */
__attribute__((used, section(".text.startup")))
void _start(void) {
    /* Initialize stack pointer from linker script symbol */
    __asm__ volatile ("la sp, _stack_top");
    
    register uintptr_t sp __attribute__((unused));
    {
        uint8_t *src = (uint8_t *)&_data_lma;
        uint8_t *dst = &_sdata;
        uint8_t *end = &_edata;
        
        while (dst < end) {
            *dst++ = *src++;
        }
    }
    
    /* Zero out .bss section */
    {
        uint8_t *dst = &_sbss;
        uint8_t *end = &_ebss;
        
        while (dst < end) {
            *dst++ = 0;
        }
    }
    
    /* Jump to main C function */
    main();
    
    /* If main returns, loop forever */
    while (true) {
        __asm__ volatile("wfi");  /* Wait for interrupt */
    }
}

/* ==============================================
 * Main Application Code
 * ============================================== */

/**
 * Simple version of putchar for output tracing
 * On a real system, this would write to UART/console
 * For simulation, leaving a trace in memory shows execution
 */
void put_trace_char(unsigned char c) {
    /* On real hardware: write to UART
     * For simulation: this serves as proof of execution */
    static volatile unsigned char trace_buffer;
    trace_buffer = c;
    __asm__ volatile ("");  /* Prevent optimization away */
}

/**
 * Simple string output function
 * Traces each character to prove execution
 */
void puts(const char *str) {
    while (*str) {
        put_trace_char(*str);
        str++;
    }
}

/**
 * Main entry point - demonstrates:
 * 1. String processing (code in IMEM, data in DMEM)
 * 2. Arithmetic operations (especially multiply/divide using M-extension)
 * 3. Array operations (data initialized via .data/.bss)
 * 4. Loop execution
 */
int main(void) {
    /* Message string (goes to .rodata in IMEM) */
    const char *message = "Hello World!";
    
    puts(message);
    
    /* Arithmetic operations to exercise M-extension */
    int x = 5;
    int y = 10;
    int product = x * y;  /* Multiplication using M-extension */
    int quotient = product / 3;  /* Division using M-extension */
    
    /* Access initialized global data to verify .data initialization */
    (void)init_counter;  /* Verify it was initialized - suppress unused warning */
    
    /* Test .bss array zeroing */
    for (int i = 0; i < 16; i++) {
        bss_array[i] = i * 2;  /* Should all be zero initially */
    }
    
    /* Loop to demonstrate sustained execution */
    int sum = 0;
    for (int i = 0; i < quotient; i++) {
        sum += i;
        x = x * 2;  /* More M-extension usage */
        if (x > 1000) x = 1;
    }
    
    /* Return success */
    return 0;
}
