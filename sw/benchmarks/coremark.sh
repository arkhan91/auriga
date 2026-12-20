#!/usr/bin/env bash
# SPDX-License-Identifier: Apache-2.0
# Copyright (c) 2026 arkhan91
# Fetch CoreMark (unmodified), build it with the Auriga port and run it in the emulator.
#
#   ./coremark.sh                       32 KiB memories, 1 iteration
#   MEM_KB=64 ITERATIONS=3 ./coremark.sh
#
# CoreMark is not stored in this repository (EEMBC license, see README.md). The result is a
# simulation figure (CoreMark/MHz from the cycle counter), not an official CoreMark score.
set -euo pipefail

HERE=$(cd "$(dirname "$0")" && pwd)
ROOT=$HERE/../..
MEM_KB=${MEM_KB:-32}
ITERATIONS=${ITERATIONS:-1}
OPT=${OPT:--O2}
CORE_PROFILE=${CORE_PROFILE:-performance}
CROSS=${CROSS_COMPILE:-riscv64-unknown-elf-}
COREMARK_REPO=https://github.com/eembc/coremark
COREMARK_REF=96a71e474305e2ba177bcc5427a46f5429582bc8
SRC=$HERE/external/coremark
BUILD=$HERE/build/${MEM_KB}k/coremark

if [ ! -d "$SRC/.git" ]; then
    mkdir -p "$HERE/external"
    git clone -q "$COREMARK_REPO" "$SRC"
fi
git -C "$SRC" checkout -q "$COREMARK_REF"

mkdir -p "$BUILD"
make -s -C "$HERE" MEM_KB="$MEM_KB" "build/${MEM_KB}k/bench.ld"

ISA=$(python3 "$ROOT/scripts/core_profiles.py" "$CORE_PROFILE" --march)
FLAGS="$ISA $OPT -ffreestanding -nostdlib -mno-relax"
STR="$ISA $OPT ITERATIONS=$ITERATIONS"

echo "== building CoreMark ($MEM_KB KiB memories, $ITERATIONS iteration(s))"
"${CROSS}gcc" $FLAGS -DDMEM_BASE=$((MEM_KB * 1024))u -DITERATIONS="$ITERATIONS" \
    -DFLAGS_STR="\"$STR\"" -DTOTAL_DATA_SIZE=2000 \
    -I"$HERE/ports/coremark" -I"$SRC" \
    -T"$HERE/build/${MEM_KB}k/bench.ld" -Wl,--no-relax -Wl,--gc-sections -nostartfiles \
    -o "$BUILD/coremark.elf" "$HERE/bench_crt0.S" \
    "$HERE/ports/coremark/core_portme.c" \
    "$SRC"/core_list_join.c "$SRC"/core_main.c "$SRC"/core_matrix.c \
    "$SRC"/core_state.c "$SRC"/core_util.c -lgcc
"${CROSS}size" "$BUILD/coremark.elf"
"${CROSS}objcopy" -O binary "$BUILD/coremark.elf" "$BUILD/coremark.bin"
python3 "$ROOT/scripts/hex_to_mem.py" "$BUILD/coremark.bin" "$BUILD/coremark.mem" \
    --words $((MEM_KB * 256)) > /dev/null

if [ "$(cat "$ROOT/emulator/.mem_kb" 2>/dev/null || true)" != "$MEM_KB" ]; then
    echo "== building the emulator with MEM_KB=$MEM_KB"
    make -s -C "$ROOT/emulator" build MEM_KB="$MEM_KB" > /dev/null
fi

echo "== running (no waveform; this takes a while)"
LOG=$BUILD/coremark.log
(cd "$ROOT/emulator" && ./Vauriga +bench +notrace "+mem=$BUILD/coremark.mem" \
    +max_cycles=$((ITERATIONS * 20000000 + 5000000))) | tee "$LOG"

ticks=$(awk '/Total ticks/ {print $4}' "$LOG")
iters=$(awk '/^Iterations  / {print $3}' "$LOG")
# Runs shorter than 10 s always report "Must execute for at least 10 secs"; that is expected
# in simulation. Any other ERROR line (a CRC mismatch) or a wrong seed CRC is a real failure.
if [ -n "$ticks" ] && [ -n "$iters" ] && grep -q "seedcrc *: 0xe9f5" "$LOG" \
   && ! grep 'ERROR!' "$LOG" | grep -qv 'Must execute for at least 10 secs'; then
    awk -v t="$ticks" -v i="$iters" \
        'BEGIN { printf "\nCoreMark/MHz (simulation, %d iteration(s), %d cycles): %.3f\n", i, t, i * 1000000 / t }'
    echo "CRCs match the reference values. This is not a reportable CoreMark score (see README.md)."
else
    echo "CoreMark did not validate: see $LOG" >&2
    exit 1
fi
