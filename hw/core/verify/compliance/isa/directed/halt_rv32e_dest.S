// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// RV32E: ADDI x16, x0, 1 names a register that does not exist; the core stops at it.
#include "halt_test.h"

HALT_TEST(.word 0x00100813)
