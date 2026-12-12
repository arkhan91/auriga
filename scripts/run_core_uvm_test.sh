#!/usr/bin/env bash
set -euo pipefail

if [[ $# -lt 2 ]]; then
    echo "Usage: run_core_uvm_test.sh <uvm-test-name> <simulator> [plusargs...]" >&2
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

exit "$simulator_status"
