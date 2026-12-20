// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
/* CoreMark port layer for the Auriga emulator (bare metal, RV32, no libc).
 *
 * This file is original code that implements the CoreMark porting interface (function
 * and macro names are dictated by that interface); it contains no CoreMark source text.
 *
 * Written for the porting interface documented in CoreMark's barebones_porting.md.
 * It is used together with an unmodified CoreMark checkout fetched by ../../coremark.sh.
 */
#ifndef CORE_PORTME_H
#define CORE_PORTME_H

#define HAS_FLOAT  0
#define HAS_TIME_H 0
#define USE_CLOCK  0
#define HAS_STDIO  0
#define HAS_PRINTF 0

#ifndef COMPILER_VERSION
#ifdef __GNUC__
#define COMPILER_VERSION "GCC" __VERSION__
#else
#define COMPILER_VERSION "unknown"
#endif
#endif

#ifndef FLAGS_STR
#define FLAGS_STR "unspecified"
#endif
#define COMPILER_FLAGS FLAGS_STR

#define MEM_LOCATION "STATIC"

#include <stddef.h>
#include <stdint.h>

typedef signed short   ee_s16;
typedef unsigned short ee_u16;
typedef int32_t        ee_s32;
typedef float          ee_f32;
typedef unsigned char  ee_u8;
typedef uint32_t       ee_u32;
typedef ee_u32         ee_ptr_int;
typedef size_t         ee_size_t;
#define NULL ((void *)0)

#define align_mem(x) (void *)(4 + (((ee_ptr_int)(x)-1) & ~3))

/* Time is the machine cycle counter. EE_TICKS_PER_SEC pretends the core runs at 1 MHz, so
 * "ticks" are cycles and CoreMark/MHz = iterations * 1e6 / total ticks. */
#define CORETIMETYPE ee_u32
typedef ee_u32 CORE_TICKS;
#define EE_TICKS_PER_SEC 1000000

#define SEED_METHOD SEED_VOLATILE
#define MEM_METHOD  MEM_STATIC

#define MULTITHREAD 1
#define USE_PTHREAD 0
#define USE_FORK    0
#define USE_SOCKET  0

#define MAIN_HAS_NOARGC   1
#define MAIN_HAS_NORETURN 0

extern ee_u32 default_num_contexts;

typedef struct CORE_PORTABLE_S
{
    ee_u8 portable_id;
} core_portable;

void portable_init(core_portable *p, int *argc, char *argv[]);
void portable_fini(core_portable *p);

#if !defined(PROFILE_RUN) && !defined(PERFORMANCE_RUN) && !defined(VALIDATION_RUN)
#if (TOTAL_DATA_SIZE == 1200)
#define PROFILE_RUN 1
#elif (TOTAL_DATA_SIZE == 2000)
#define PERFORMANCE_RUN 1
#else
#define VALIDATION_RUN 1
#endif
#endif

int ee_printf(const char *fmt, ...);

#endif /* CORE_PORTME_H */
