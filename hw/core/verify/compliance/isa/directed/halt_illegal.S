// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// An all-ones word (illegal instruction) stops a core without Zicsr.
#include "halt_test.h"

HALT_TEST(.word 0xFFFFFFFF)
