// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
/* CoreMark port layer for the Auriga emulator: timing, seeds, console output. */
#include <stdarg.h>

#include "coremark.h"
#include "core_portme.h"

/* The emulator harness prints a byte stored to this address. */
#define CONSOLE (*(volatile unsigned char *)0xF0000000u)

#if VALIDATION_RUN
volatile ee_s32 seed1_volatile = 0x3415;
volatile ee_s32 seed2_volatile = 0x3415;
volatile ee_s32 seed3_volatile = 0x66;
#endif
#if PERFORMANCE_RUN
volatile ee_s32 seed1_volatile = 0x0;
volatile ee_s32 seed2_volatile = 0x0;
volatile ee_s32 seed3_volatile = 0x66;
#endif
#if PROFILE_RUN
volatile ee_s32 seed1_volatile = 0x8;
volatile ee_s32 seed2_volatile = 0x8;
volatile ee_s32 seed3_volatile = 0x8;
#endif
volatile ee_s32 seed4_volatile = ITERATIONS;
volatile ee_s32 seed5_volatile = 0;

static inline CORETIMETYPE read_cycles(void)
{
    CORETIMETYPE v;
    __asm__ volatile ("csrr %0, mcycle" : "=r" (v));
    return v;
}

static CORETIMETYPE start_time_val, stop_time_val;

void start_time(void)
{
    start_time_val = read_cycles();
}

void stop_time(void)
{
    stop_time_val = read_cycles();
}

CORE_TICKS get_time(void)
{
    return (CORE_TICKS)(stop_time_val - start_time_val);
}

secs_ret time_in_secs(CORE_TICKS ticks)
{
    return ((secs_ret)ticks) / (secs_ret)EE_TICKS_PER_SEC;
}

ee_u32 default_num_contexts = 1;

void portable_init(core_portable *p, int *argc, char *argv[])
{
    (void)argc;
    (void)argv;
    p->portable_id = 1;
}

void portable_fini(core_portable *p)
{
    p->portable_id = 0;
}

/* ---- Minimal printf: %c %s %d %u %x with optional 0 flag, width and l modifier ---- */

static void put_char(char c)
{
    CONSOLE = (unsigned char)c;
}

static void put_number(unsigned long value, unsigned base, int negative, int width, char pad)
{
    char digits[24];
    int n = 0;

    do {
        digits[n++] = "0123456789abcdef"[value % base];
        value /= base;
    } while (value != 0 && n < (int)sizeof(digits));

    if (negative) {
        if (pad == '0') {
            put_char('-');
            width--;
            negative = 0;
        } else {
            digits[n++] = '-';
        }
    }
    for (int i = n; i < width; i++) {
        put_char(pad);
    }
    while (n > 0) {
        put_char(digits[--n]);
    }
    (void)negative;
}

int ee_printf(const char *fmt, ...)
{
    va_list ap;
    int count = 0;

    va_start(ap, fmt);
    for (; *fmt; fmt++) {
        if (*fmt != '%') {
            put_char(*fmt);
            count++;
            continue;
        }
        fmt++;

        char pad = ' ';
        int width = 0, is_long = 0;
        if (*fmt == '0') {
            pad = '0';
            fmt++;
        }
        while (*fmt >= '0' && *fmt <= '9') {
            width = width * 10 + (*fmt++ - '0');
        }
        while (*fmt == 'l') {
            is_long = 1;
            fmt++;
        }
        (void)is_long; /* int and long are both 32 bits on this target */

        switch (*fmt) {
        case 'd': {
            long v = va_arg(ap, int);
            put_number(v < 0 ? (unsigned long)-v : (unsigned long)v, 10, v < 0, width, pad);
            break;
        }
        case 'u':
            put_number(va_arg(ap, unsigned int), 10, 0, width, pad);
            break;
        case 'x':
            put_number(va_arg(ap, unsigned int), 16, 0, width, pad);
            break;
        case 'c':
            put_char((char)va_arg(ap, int));
            break;
        case 's': {
            const char *s = va_arg(ap, const char *);
            while (s && *s) {
                put_char(*s++);
            }
            break;
        }
        case '%':
            put_char('%');
            break;
        case '\0':
            fmt--;
            break;
        default:
            put_char('%');
            put_char(*fmt);
            break;
        }
        count++;
    }
    va_end(ap);
    return count;
}
