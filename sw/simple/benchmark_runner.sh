#!/usr/bin/env bash
# benchmark_runner.sh
# Build and install benchmark payloads for Auriga core.

set -euo pipefail

ROOT=$(cd "$(dirname "$0")" && pwd)
EMULATOR_DIR=$ROOT/../../emulator

# helper: compile C benchmark into elf and mem file
build_benchmark() {
    local src=$1
    local base=$(basename "$src" .c)
    local elf=$ROOT/${base}.elf
    local bin=$ROOT/${base}.bin
    local mem=$ROOT/${base}.mem

    echo "Building benchmark: $src -> $elf"
    riscv64-unknown-elf-gcc -march=rv32im_zicsr -mabi=ilp32 -ffreestanding -nostdlib -O2 "$src" -o "$elf"

    echo "Extracting binary"
    riscv64-unknown-elf-objcopy -O binary "$elf" "$bin"

    echo "Generating .mem"
    python3 - "$bin" "$mem" <<PY
import sys, pathlib
bin_path = pathlib.Path(sys.argv[1])
mem_path = pathlib.Path(sys.argv[2])
if not bin_path.exists():
    raise SystemExit(f"binary file not found: {bin_path}")
b = bin_path.read_bytes()
if len(b) % 4 != 0:
    b = b + b'\x00' * (4 - (len(b) % 4))
bin_path.write_bytes(b)
with mem_path.open('w') as f:
    for i in range(0, len(b), 4):
        w = b[i:i+4]
        f.write(f"{int.from_bytes(w, 'little'):08x}\n")
print('wrote', len(b)//4, 'words to', mem_path)
PY
}

show_help() {
    cat <<EOF
Usage: $(basename "$0") [--all] [--list] [--run <name>] [bench1.c bench2.c ...]

Options:
  --all         Build all C programs in this folder and set default workload.
  --list        Show available benchmark sources.
  --run <name>  Copy <name>.mem to emulator bench_workload.mem after build.
  --help        Show this message.

Examples:
  $(basename "$0") --all
  $(basename "$0") core_benchmark.c drystone_nostd.c
  $(basename "$0") --run drystone_nostd
EOF
}

# discover all sources (skip host-only drystone.c if stdio headers unavailable)
all_sources=($(find "$ROOT" -maxdepth 1 -name '*.c' -not -name 'drystone.c' | sort))
if [ ${#all_sources[@]} -eq 0 ]; then
    echo "ERROR: no .c files found in $ROOT" >&2
    exit 1
fi

# If drystone_nostd exists, add it explicitly. Fallback for reference.
if [ -f "$ROOT/drystone_nostd.c" ]; then
    all_sources+=("$ROOT/drystone_nostd.c")
fi

if [ $# -eq 0 ]; then
    set -- --all
fi

selected=()
run_target=""

while [ $# -gt 0 ]; do
    case "$1" in
        --help|-h)
            show_help
            exit 0
            ;;
        --list)
            echo "Available benchmarks:"
            for f in "${all_sources[@]}"; do
                echo "  $(basename "$f")"
            done
            exit 0
            ;;
        --all)
            selected=("${all_sources[@]}")
            shift
            ;;
        --run)
            if [ $# -lt 2 ]; then
                echo "--run requires <name>" >&2
                exit 1
            fi
            run_target="$2"
            shift 2
            ;;
        *)
            # accept both file name and base name
            local_name="$1"
            if [[ "$local_name" != *.c ]]; then
                local_name="$local_name.c"
            fi
            file_path="$ROOT/$local_name"
            if [ ! -f "$file_path" ]; then
                echo "ERROR: benchmark source not found: $local_name" >&2
                exit 1
            fi
            selected+=("$file_path")
            shift
            ;;
    esac
done

if [ ${#selected[@]} -eq 0 ]; then
    echo "No benchmarks selected; use --all, --list or pass file names." >&2
    exit 1
fi

for src in "${selected[@]}"; do
    build_benchmark "$src"
done

# select benchmark to copy to emulator workload
if [ -n "$run_target" ]; then
    target_name=$(basename "$run_target" .c)
    memfile="$ROOT/${target_name}.mem"
    if [ ! -f "$memfile" ]; then
        echo "ERROR: .mem file for run target not found: $memfile" >&2
        exit 1
    fi
else
    # prefer drystone_nostd, drystone, core_perf_params
    if [ -f "$ROOT/drystone_nostd.mem" ]; then
        memfile="$ROOT/drystone_nostd.mem"
    elif [ -f "$ROOT/drystone.mem" ]; then
        memfile="$ROOT/drystone.mem"
    elif [ -f "$ROOT/core_perf_params.mem" ]; then
        memfile="$ROOT/core_perf_params.mem"
    else
        memfile=""
    fi
fi

if [ -n "$memfile" ]; then
    echo "Setting emulator workload to: $(basename "$memfile")"
    cp -f "$memfile" "$EMULATOR_DIR/bench_workload.mem"
else
    echo "WARNING: no default mem target found; bench_workload.mem unchanged."
fi

cat <<'EOF'
Benchmark build complete.
To run in emulator:
  cd "$EMULATOR_DIR"
  make clean && make
  ./Vauriga

If you want custom workload selection, use --run <name> (without .c extension).
EOF
