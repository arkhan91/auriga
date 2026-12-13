// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// CSRRS a0, mhartid is an illegal instruction without Zicsr: the core stops at it.
#include "halt_test.h"

HALT_TEST(.word 0xF1402573)
