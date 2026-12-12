// SPDX-License-Identifier: MIT
// Copyright (c) 2026 arkhan91
//
// MRET does not exist without Zicsr: the core stops at it.
#include "halt_test.h"

HALT_TEST(.word 0x30200073)
