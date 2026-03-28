# Auriga Build & Utility Scripts

This directory contains build automation and utility scripts for the Auriga project.

## Build Scripts

### `build.sh`
Automated build script with options for selective building.

**Usage:**
```bash
./build.sh -a              # Build everything
./build.sh -e              # Build emulator only
./build.sh -s              # Build software only
./build.sh -a -c           # Clean and rebuild everything
./build.sh -j 8            # Build with 8 parallel jobs
```

**Options:**
- `-a, --all` - Build everything (emulator + software)
- `-e, --emulator` - Build Verilator emulator only
- `-s, --software` - Build software only
- `-c, --clean` - Clean before building
- `-v, --verbose` - Enable verbose output
- `-j N` - Number of parallel jobs
- `-h, --help` - Show help

### `clean.sh`
Deep clean script for removing build artifacts.

**Usage:**
```bash
./clean.sh -a              # Full clean
./clean.sh -e              # Clean emulator only
./clean.sh -s              # Clean software only
./clean.sh -d              # Distribution clean (aggressive)
```

## Utility Scripts

### `hex_to_mem.py`
Convert binary files to `.mem` format for simulation.

**Location:** `../hex_to_mem.py` (in project root)

**Usage:**
```bash
python3 hex_to_mem.py input.bin output.mem
```

**Features:**
- Converts raw binary to hex format
- 32-bit little-endian words
- Pads to 4KB (4096 words)
- Used by software build system

### `generate_mem.sh`
Generate memory files from compiled binaries.

```bash
./generate_mem.sh hello_world_ld.elf
```

## Comparison with Make

| Method | When to Use |
|--------|------------|
| `make all` | Standard build (recommended) |
| `./build.sh -a` | Build with custom parallelism |
| `make clean` | Standard clean |
| `./clean.sh -d` | Aggressive clean (distribution prep) |

## Advanced Usage

### Building with custom job count
```bash
./build.sh -a -j 16        # Use 16 jobs
```

### Verbose build for debugging
```bash
./build.sh -a -v           # Full output
```

### Clean and rebuild specific component
```bash
./clean.sh -e && ./build.sh -e
```

## Extending Scripts

Scripts use standard shell conventions and can be easily extended for:
- Custom build configurations
- Performance profiling
- Automated testing
- Continuous integration (CI)
- Remote deployment

Edit `build.sh` to add new build targets or options.

## See Also
- `../Makefile` - Top-level build system
- `../docs/BUILD.md` - Detailed build documentation
- `../docs/STRUCTURE.md` - Project organization
