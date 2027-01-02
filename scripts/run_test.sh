#!/usr/bin/env bash
# Runs one UVM test with a compiled Verilator simulator and keeps its log and
# coverage data under results/.
#
#   run_test.sh [--pass-marker TEXT] <uvm-test-name> <simulator> [plusargs...]
#
# Fails if the simulator exits non-zero, if the UVM report summary counts any
# UVM_ERROR or UVM_FATAL (they do not change the exit status by themselves), or,
# with --pass-marker, if the log has no "TEXT: <uvm-test-name>" line.
set -euo pipefail

usage() {
    echo "Usage: run_test.sh [--pass-marker TEXT] <uvm-test-name> <simulator> [plusargs...]" >&2
    exit 2
}

pass_marker=
if [[ ${1:-} == --pass-marker ]]; then
    [[ $# -ge 2 ]] || usage
    pass_marker=$2
    shift 2
fi
[[ $# -ge 2 ]] || usage

test_name=$1
simulator=$2
shift 2

mkdir -p results
log_file="results/${test_name}.log"
coverage_file="results/${test_name}.coverage.dat"
# A failed run must not leave the previous run's coverage behind.
rm -f "$coverage_file"

set +e
"$simulator" \
    "+UVM_TESTNAME=${test_name}" \
    "+verilator+coverage+file+${coverage_file}" \
    "$@" 2>&1 | tee "$log_file"
statuses=("${PIPESTATUS[@]}")
set -e

if [[ ${statuses[1]} -ne 0 ]]; then
    exit "${statuses[1]}"
fi
if [[ ${statuses[0]} -ne 0 ]]; then
    echo "FAIL ${test_name}: simulator exit status ${statuses[0]} (${log_file})" >&2
    exit "${statuses[0]}"
fi
if grep -Eq '^UVM_(ERROR|FATAL) *: *[1-9]' "$log_file"; then
    echo "FAIL ${test_name}: the UVM report has errors (${log_file})" >&2
    exit 1
fi
if [[ -n $pass_marker ]] && ! grep -qF "${pass_marker}: ${test_name}" "$log_file"; then
    echo "FAIL ${test_name}: no ${pass_marker} marker in ${log_file}" >&2
    exit 1
fi
echo "PASS ${test_name}"
