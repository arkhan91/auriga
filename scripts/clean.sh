#!/bin/bash
# Auriga - Clean script wrapper (symlink to build.sh --clean)
# This is a convenience script for `make clean` alternative

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
"$SCRIPT_DIR/build.sh" --clean "$@"
