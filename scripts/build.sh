#!/bin/bash
# Auriga RV32IMC - Build & Clean Automation Scripts
# These scripts provide common build operations and maintenance tasks

set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(dirname "$SCRIPT_DIR")"

# Color output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# =====================================================================
# build.sh - Full project build with options
# =====================================================================

if [ "$(basename "$0")" = "build.sh" ]; then
    usage() {
        cat << EOF
Auriga RV32IMC - Build Automation Script

Usage: $0 [OPTIONS]

OPTIONS:
    -a, --all           Build everything (emulator + software)
    -e, --emulator      Build Verilator emulator only
    -s, --software      Build software only
    -c, --clean         Clean before building
    -v, --verbose       Enable verbose output
    -j N                Number of parallel jobs (default: auto)
    -h, --help          Show this help message

EXAMPLES:
    $0 -a               # Full build
    $0 -e -c            # Clean rebuild emulator
    $0 -j 4             # Build with 4 jobs
    $0 --all --verbose  # Full build with details

EOF
    }

    # Default options
    BUILD_ALL=0
    BUILD_EMULATOR=0
    BUILD_SOFTWARE=0
    CLEAN=0
    VERBOSE=0
    JOBS=$(nproc 2>/dev/null || echo 1)

    # Parse arguments
    while [[ $# -gt 0 ]]; do
        case $1 in
            -a|--all)
                BUILD_ALL=1
                BUILD_EMULATOR=1
                BUILD_SOFTWARE=1
                shift
                ;;
            -e|--emulator)
                BUILD_EMULATOR=1
                BUILD_ALL=0
                shift
                ;;
            -s|--software)
                BUILD_SOFTWARE=1
                BUILD_ALL=0
                shift
                ;;
            -c|--clean)
                CLEAN=1
                shift
                ;;
            -v|--verbose)
                VERBOSE=1
                shift
                ;;
            -j)
                JOBS=$2
                shift 2
                ;;
            -h|--help)
                usage
                exit 0
                ;;
            *)
                echo "Unknown option: $1"
                usage
                exit 1
                ;;
        esac
    done

    # Default to all if nothing specified
    if [ $BUILD_ALL -eq 0 ] && [ $BUILD_EMULATOR -eq 0 ] && [ $BUILD_SOFTWARE -eq 0 ]; then
        BUILD_ALL=1
        BUILD_EMULATOR=1
        BUILD_SOFTWARE=1
    fi

    echo -e "${BLUE}═══════════════════════════════════════════════════════${NC}"
    echo -e "${BLUE}  Auriga RV32IMC - Build Script${NC}"
    echo -e "${BLUE}═══════════════════════════════════════════════════════${NC}"
    echo ""

    # Clean if requested
    if [ $CLEAN -eq 1 ]; then
        echo -e "${YELLOW}Cleaning...${NC}"
        cd "$PROJECT_DIR"
        make clean > /dev/null 2>&1 || true
        echo -e "${GREEN}✓ Clean complete${NC}"
        echo ""
    fi

    # Build emulator
    if [ $BUILD_EMULATOR -eq 1 ]; then
        echo -e "${YELLOW}Building Verilator emulator...${NC}"
        cd "$PROJECT_DIR/emulator"
        if [ $VERBOSE -eq 1 ]; then
            make compile && make build
        else
            make compile > /tmp/make.log 2>&1 && make build >> /tmp/make.log 2>&1
        fi
        echo -e "${GREEN}✓ Emulator built${NC}"
        echo ""
    fi

    # Build software
    if [ $BUILD_SOFTWARE -eq 1 ]; then
        echo -e "${YELLOW}Building software...${NC}"
        cd "$PROJECT_DIR/sw"
        if [ $VERBOSE -eq 1 ]; then
            make all
        else
            make all > /tmp/make.log 2>&1
        fi
        echo -e "${GREEN}✓ Software built${NC}"
        echo ""
    fi

    echo -e "${GREEN}═════════════════════════════════════════════════════${NC}"
    echo -e "${GREEN}  Build Complete!${NC}"
    echo -e "${GREEN}═════════════════════════════════════════════════════${NC}"
    echo ""
    echo -e "Next steps:"
    echo -e "  ${BLUE}make emulator-run${NC}    - Run the emulator"
    echo -e "  ${BLUE}make status${NC}          - Check build status"
    echo -e "  ${BLUE}make help${NC}            - Show all targets"

    exit 0
fi

# =====================================================================
# clean.sh - Deep clean script
# =====================================================================

if [ "$(basename "$0")" = "clean.sh" ]; then
    usage() {
        cat << EOF
Auriga RV32IMC - Clean Script

Usage: $0 [OPTIONS]

OPTIONS:
    -a, --all           Full clean (all artifacts)
    -e, --emulator      Clean emulator only
    -s, --software      Clean software only
    -d, --dist          Distribution clean (aggressive)
    -h, --help          Show this help message

EXAMPLES:
    $0 -a               # Full clean
    $0 -e               # Clean emulator only
    $0 -d               # Distribution clean

EOF
    }

    CLEAN_ALL=1
    CLEAN_EMULATOR=0
    CLEAN_SOFTWARE=0
    DIST_CLEAN=0

    while [[ $# -gt 0 ]]; do
        case $1 in
            -a|--all)
                CLEAN_ALL=1
                shift
                ;;
            -e|--emulator)
                CLEAN_ALL=0
                CLEAN_EMULATOR=1
                shift
                ;;
            -s|--software)
                CLEAN_ALL=0
                CLEAN_SOFTWARE=1
                shift
                ;;
            -d|--dist)
                DIST_CLEAN=1
                CLEAN_ALL=1
                shift
                ;;
            -h|--help)
                usage
                exit 0
                ;;
            *)
                echo "Unknown option: $1"
                usage
                exit 1
                ;;
        esac
    done

    echo -e "${YELLOW}Cleaning project...${NC}"

    cd "$PROJECT_DIR"

    if [ $CLEAN_ALL -eq 1 ]; then
        make clean
    fi

    if [ $CLEAN_EMULATOR -eq 1 ]; then
        make emulator-clean
    fi

    if [ $CLEAN_SOFTWARE -eq 1 ]; then
        make software-clean
    fi

    if [ $DIST_CLEAN -eq 1 ]; then
        make distclean
        echo -e "${YELLOW}Removing additional artifacts...${NC)"
        find . -name "*.swp" -delete
        find . -name "*~" -delete
        find . -name ".DS_Store" -delete
    fi

    echo -e "${GREEN}✓ Clean complete${NC}"
    exit 0
fi
