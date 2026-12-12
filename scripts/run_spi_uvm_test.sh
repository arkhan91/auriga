#!/usr/bin/env bash
# ==============================================================================
# UVM Simulation Runner Script
# Executes a compiled simulator binary with UVM test selection and Verilator
# coverage output, streaming combined stdout/stderr to both console and a log.
# ==============================================================================

# Exit immediately on unhandled errors, unset variables, or pipeline failures
set -euo pipefail

# Require at least <uvm-test-name> and <simulator>; exit with usage error (2) otherwise
if [[ $# -lt 2 ]]; then
    echo "Usage: run_spi_uvm_test.sh <uvm-test-name> <simulator> [plusargs...]" >&2
    exit 2
fi

# Capture positional arguments and shift them off so "$@" holds optional plusargs
test_name=$1
simulator=$2
shift 2

# Ensure output directory exists and define per-test log and coverage paths
mkdir -p results
log_file="results/${test_name}.log"
coverage_file="results/${test_name}.coverage.dat"

# Temporarily allow non-zero exit codes so both pipeline command statuses can be inspected
set +e
"$simulator" \
    "+UVM_TESTNAME=${test_name}" \
    "+verilator+coverage+file+${coverage_file}" \
    "$@" 2>&1 | tee "$log_file"
statuses=("${PIPESTATUS[@]}")
simulator_status=${statuses[0]}
tee_status=${statuses[1]}
set -e

# Prefer reporting a write/tee failure first; otherwise propagate the simulator exit code
if [[ $tee_status -ne 0 ]]; then
    exit "$tee_status"
fi

exit "$simulator_status"