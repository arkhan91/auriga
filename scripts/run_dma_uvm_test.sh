#!/usr/bin/env bash
# Runs one DMA UVM test with the compiled simulator, keeps its log and Verilator
# coverage data under results/, and fails unless the log reports DMA_TEST_PASSED
# (a UVM_ERROR does not change the simulator's exit status by itself).
set -euo pipefail

if [[ $# -lt 2 ]]; then
    echo "Usage: run_dma_uvm_test.sh <uvm-test-name> <simulator> [plusargs...]" >&2
    exit 2
fi

test_name=$1
simulator=$2
shift 2

mkdir -p results
log_file="results/${test_name}.log"
coverage_file="results/${test_name}.coverage.dat"

set +e
"$simulator" \
    "+UVM_TESTNAME=${test_name}" \
    "+verilator+coverage+file+${coverage_file}" \
    "$@" 2>&1 | tee "$log_file"
statuses=("${PIPESTATUS[@]}")
simulator_status=${statuses[0]}
tee_status=${statuses[1]}
set -e

if [[ $tee_status -ne 0 ]]; then
    exit "$tee_status"
fi
if [[ $simulator_status -ne 0 ]]; then
    exit "$simulator_status"
fi
if ! grep -q "DMA_TEST_PASSED: ${test_name}" "$log_file"; then
    echo "${test_name}: no DMA_TEST_PASSED marker in ${log_file}" >&2
    exit 1
fi
