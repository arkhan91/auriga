# Auriga RV32IM Software Build Guide: Simple vs Linker Script Approaches

## Overview

This guide demonstrates two approaches to building and linking C programs for the Auriga RV32IM core:

1. **Simple Approach**: Minimal compilation with `-ffreestanding -nostdlib`
2. **Linker Script Approach**: Professional embedded systems approach with explicit memory layout control

---

## Comparison Summary

| Aspect | Simple | Linker Script |
|--------|--------|---------------|
| **Files** | `hello_world.c` | `hello_world_ld.c` + `ram.ld` |
| **Binary Size** | 57 bytes | 165 bytes |
| **Code Address** | 0x00010074 (wrong!) | 0x00000000 (correct!) |
| **Entry Point** | 0x00010098 | 0x0000001a |
| **.data placement** | Not explicit | DMEM @ 0x00001000 |
| **.bss section** | Not managed | Explicitly cleared |
| **Stack** | Not configured | Top of DMEM, grows down |
| **Production Ready** | ❌ No | ✅ Yes |

---

## Simple Approach: `hello_world.c`

### Characteristics
- Minimal C program with basic startup code
- Relies on default linker script behavior
- Code linked at 0x00010074 instead of 0x00000000 (CPU reset vector)

### Build Command
```bash
riscv64-unknown-elf-gcc -march=rv32im_zicsr -mabi=ilp32 -O2 \
    -ffreestanding -nostdlib -o hello_world.elf hello_world.c
```

### Memory Layout Issues
```
Section   VMA         Size
.text     0x00010074  0x2c
.rodata   0x000100a0  0xd
```

**Problem**: Code is loaded at 0x00010074, but the Auriga core resets at 0x00000000!

### What Happens
1. ELF file loads with code at 0x00010074
2. When converted to .mem and loaded into IMEM[0..0xfff], data gets misaligned
3. CPU fetches instruction from address 0x00000000 and gets garbage instead of code

---

## Linker Script Approach: `hello_world_ld.c` + `ram.ld`

### Key Files

#### 1. Link Script (`build/ld/ram.ld`)
Generated from the SoC address map by `tools/swgen/gen_linker.py` (`make ld`).
For the default profile its memory layout is:
```ld
MEMORY {
    ROM (rx) : ORIGIN = 0x00000000, LENGTH = 4096
    RAM (rw) : ORIGIN = 0x00001000, LENGTH = 4096
}
```

**Sections**:
- `.text` @ 0x00000000 (ROM, CPU reset vector)
- `.rodata` @ follows .text (ROM)
- `.data` @ 0x00001000 VMA, loaded from ROM (runs in RAM)
- `.bss` @ RAM (zero-initialized)

#### 2. Startup Code (`_start` function)
Professional embedded startup:
```c
__attribute__((used, section(".text.startup")))
void _start(void) {
    /* Initialize stack pointer */
    __asm__ volatile ("la sp, _stack_top");
    
    /* Copy .data from IMEM (load address) to DMEM (runtime) */
    uint8_t *src = (uint8_t *)&_data_lma;
    uint8_t *dst = &_sdata;
    while (dst < &_edata) {
        *dst++ = *src++;
    }
    
    /* Zero .bss section */
    uint8_t *dst = &_sbss;
    while (dst < &_ebss) {
        *dst++ = 0;
    }
    
    /* Jump to main */
    main();
    while (true) __asm__ volatile("wfi");
}
```

### Build Command
```bash
riscv64-unknown-elf-gcc -march=rv32im_zicsr -mabi=ilp32 -O2 \
    -ffreestanding -nostdlib -Tbuild/ld/ram.ld -o hello_world_ld.elf hello_world_ld.c
```

### Memory Layout (Correct!)
```
Section   VMA        LMA        Size
.text     0x00000000 0x00000000 0x96   ← Code at CPU reset vector!
.rodata   0x00000098 0x00000098 0xd    ← Follows .text in IMEM
.sbss     0x00001000 0x000000a5 0x1    ← Zero-initialized in DMEM
```

---

## Makefile Build System

Located at: `sw/simple/Makefile`

### Targets
```bash
make all              # Build both versions
make hello_simple     # Build simple version only
make hello_ld         # Build linker script version only
make mem_simple       # Generate .mem file (simple)
make mem_ld           # Generate .mem file (linker script)
make analyze_simple   # Show ELF structure (simple)
make analyze_ld       # Show ELF structure (linker script)
make compare          # Compare file sizes
make clean            # Remove generated files
```

### Example Usage
```bash
cd sw/simple
make all                    # Compiles both
make analyze_simple        # Shows why simple approach is wrong
make analyze_ld            # Shows correct linker script layout
make mem_simple mem_ld     # Generate both .mem files
```

---

## Memory Initialization Flow (Linker Script Approach)

```
┌─────────────────────┐
│  IMEM (4 KB)        │
│  0x00000000         │
├─────────────────────┤
│ .text (main, _start,│  Loaded from ELF
│  puts, etc)         │  @ 0x00000000
├─────────────────────┤
│ .rodata (strings)   │  Loaded from ELF
│ "Hello World!"      │
├─────────────────────┤
│ .data (initial      │  LMA stored here
│ values for DMEM)    │
├─────────────────────┤              ┌──────────────────┐
│ Padding             │              │ DMEM (4 KB)      │
└─────────────────────┘              │ 0x00001000       │
        │                            ├──────────────────┤
        │                            │ .data (runtime)  │  Copied by _start
        └───────────────────────────→│ [initialized]    │
                                     ├──────────────────┤
                                     │ .bss (zeroed)    │  Zeroed by _start
                                     ├──────────────────┤
                                     │ .heap            │  Available
                                     ├──────────────────┤
                                     │ Stack (grows ↓)  │  From _stack_top
                                     └──────────────────┘
```

---

## Code Examples

### Simple Approach Startup
```c
void _start(void) {
    main();
    while(1);
}

int main(void) {
    puts("Hello World!");
    // ... rest of code
    return 0;
}
```

**Issues**:
- No stack initialization
- No data/bss initialization
- Code linked at wrong address

---

### Linker Script Approach Startup
```c
extern uint8_t _sdata, _edata;
extern uint8_t _sbss, _ebss;
extern uint8_t _data_lma;

__attribute__((used, section(".text.startup")))
void _start(void) {
    __asm__ volatile ("la sp, _stack_top");
    
    // Initialize .data
    uint8_t *src = (uint8_t *)&_data_lma;
    uint8_t *dst = &_sdata;
    while (dst < &_edata) {
        *dst++ = *src++;
    }
    
    // Zero .bss
    uint8_t *dst = &_sbss;
    while (dst < &_ebss) {
        *dst++ = 0;
    }
    
    main();
    while (true) __asm__ volatile("wfi");
}

int main(void) {
    const char *message = "Hello World!";
    puts(message);
    // ... sophisticated code using initialized data
    return 0;
}
```

**Benefits**:
✅ Stack properly initialized  
✅ Global data properly initialized  
✅ Code at correct address (CPU reset vector)  
✅ Production-ready C runtime environment  
✅ Support for complex programs with global state  

---

## Binary Comparison

### File Sizes
```
Simple:        57 bytes
Linker Script: 165 bytes
Overhead: ~108 bytes (startup code + proper initialization)
```

### Why Linker Script is Larger
- Full `_start` function with initialization loops
- Proper data/bss setup code
- Stack initialization
- Better code generation with explicit sections

### Trade-off
- **Simple**: Smaller for trivial programs, but broken for real software
- **Linker Script**: Slightly larger, but works correctly for any C program

---

## Testing on Emulator

### With Simple Approach
```bash
cd emulator
# Update harness.sv to load: ../sw/simple/hello_world.mem
make clean && make all
./Vauriga
# Program runs but code is at wrong address - may work by luck!
```

### With Linker Script Approach
```bash
cd emulator
# Update harness.sv to load: ../sw/simple/hello_world_ld.mem
make clean && make all
./Vauriga
# Program starts at PC=0x00000000 (correct!) and executes properly
```

**Output Trace**:
```
PC=0x00000000: Fetch code correctly from IMEM[0]
PC=0x00000004: Continue execution through main()
PC=0x00001a:   Jump to _start, initialize stack and data
PC=0x...      : Continue through program
```

---

## When to Use Each Approach

### Use Simple Approach When:
- ❌ Writing throw-away test code
- ❌ Your program has no global variables
- ❌ You don't need stack
- ❌ You're just testing instruction encoding

### Use Linker Script Approach When:
- ✅ Writing real embedded software
- ✅ Using global/static variables  
- ✅ Using function calls (needs stack)
- ✅ Writing production code
- ✅ Supporting complex data structures
- ✅ Enabling future software development

---

## Files Reference

| File | Purpose | Location |
|------|---------|----------|
| `hello_world.c` | Simple approach source | `sw/simple/hello_world.c` |
| `hello_world.elf` | Simple ELF binary | `sw/simple/hello_world.elf` |
| `hello_world.mem` | Simple memory file | `sw/simple/hello_world.mem` |
| `hello_world_ld.c` | Linker script approach | `sw/simple/hello_world_ld.c` |
| `ram.ld` | Linker script (generated) | `sw/simple/build/ld/ram.ld` |
| `hello_world_ld.elf` | Linker ELF binary | `sw/simple/hello_world_ld.elf` |
| `hello_world_ld.mem` | Linker memory file | `sw/simple/hello_world_ld.mem` |
| `Makefile` | Build system | `sw/simple/Makefile` |
| `hex_to_mem.py` | Conversion tool | `scripts/hex_to_mem.py` |

---

## Key Takeaways

1. **Linker scripts are essential** for embedded systems development
2. **Memory layout must match** CPU reset vector (0x00000000 for Auriga)
3. **Proper startup code** handles data/bss initialization and stack
4. **Both approaches work** but linker script is production-ready
5. **Make tooling** automates the build and comparison process

---

## Next Steps

1. ✅ Understand both approaches
2. ✅ Build and compare binaries
3. ✅ Run on emulator to verify correctness
4. ⏭️ Extend to more complex programs (malloc, file I/O, etc.)
5. ⏭️ Build full C runtime library support
6. ⏭️ Create HAL (Hardware Abstraction Layer) for I/O

