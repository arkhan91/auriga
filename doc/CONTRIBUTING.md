# Contributing to Auriga RV32IMC

Guidelines for contributing to the Auriga RISC-V core project.

## Getting Started

1. **Fork and Clone**
   ```bash
   git clone https://[your-fork]/auriga.git
   cd auriga
   ```

2. **Set Up Environment**
   ```bash
   make check-tools
   # Install any missing tools
   ```

3. **Create Feature Branch**
   ```bash
   git checkout -b feature/my-improvement
   ```

## Development Workflow

### For Hardware (RTL) Changes

1. **Edit RTL files** in `hw/core/rtl/`
   ```bash
   vim hw/core/rtl/core_execution.sv
   ```

2. **Build and verify**
   ```bash
   cd emulator
   make clean && make all && make run
   ```

3. **Check waveforms**
   ```bash
   gtkwave trace.fst
   ```

4. **Run testbenches**
   ```bash
   cd ../emulator
   make compile_rtl
   ```
   For standalone core functional and performance checks, follow the Verilator
   commands in [`hw/core/README.md`](../hw/core/README.md). The testbench names
   do not have individual `.sv.mk` Makefiles.

5. **Commit changes**
   ```bash
   git add hw/core/rtl/core_execution.sv
   git commit -m "Add new feature: [description]"
   ```

### For Software Changes

1. **Edit C programs** in `sw/`
   ```bash
   vim sw/simple/hello_world_ld.c
   ```

2. **Build software**
   ```bash
   cd sw/simple
   make all
   ```

3. **Test on emulator**
   ```bash
   make mem_ld
   # Update emulator/harness.sv if needed
   cd ../../emulator
   make clean && make build && make run
   ```

4. **Commit changes**
   ```bash
   git add sw/simple/hello_world_ld.c
   git commit -m "Improve software: [description]"
   ```

### For Documentation Changes

1. **Edit markdown files**
   ```bash
   vim README.md
   vim doc/BUILD.md
   ```

2. **Verify formatting**
   ```bash
   # Check links are valid
   # Verify code examples work
   ```

3. **Commit changes**
   ```bash
   git add *.md doc/*.md
   git commit -m "Improve documentation: [topic]"
   ```

## Code Style Guide

### SystemVerilog (RTL)

**Formatting:**
```systemverilog
// Use 4-space indentation
module my_module (
    input  logic        clk_i,      // Input clock
    input  logic        rst_ni,     // Active low reset
    output logic [31:0] data_o      // Output data
);

// Comments on every signal
// Use descriptive names

always_ff @(posedge clk_i or negedge rst_ni) begin
    if (!rst_ni) begin
        counter <= '0;
    end else begin
        counter <= counter + 1'b1;
    end
end

endmodule
```

**Naming Conventions:**
- Input ports: `*_i` suffix
- Output ports: `*_o` suffix
- Active-low signals: `*_n` suffix
- Modules: PascalCase
- Signals: snake_case

**Comments:**
```systemverilog
// Explain WHY, not WHAT
// Good:
// Shift by funct3[1:0] to select shift amount
data_shifted = data >> shamt[1:0];

// Bad:
// Shift the data
data_shifted = data >> shamt[1:0];
```

### C/C++

**Formatting:**
```c
// Emulator code style
void run_simulation(int cycles) {
    // Use clear variable names
    // Add comments for complex logic
    
    for (int i = 0; i < cycles; i++) {
        // Clock pulse
        top->clock = 1;
        top->eval();
        
        // Store results
        printf("PC: 0x%08x\n", top->PC);
    }
}
```

**Naming:**
- Functions: snake_case
- Constants: UPPER_CASE
- Variables: descriptive_name

### Python

```python
#!/usr/bin/env python3
"""Module docstring explaining purpose."""

def hex_to_mem(input_file, output_file):
    """Convert binary file to .mem format.
    
    Args:
        input_file: Path to binary file
        output_file: Path to output .mem file
    """
    # Implementation
    pass
```

## Testing Requirements

### Before Submitting a Pull Request

- [ ] Code compiles without warnings
- [ ] Testbenches pass
- [ ] Emulator runs successfully
- [ ] New tests added for new features
- [ ] Documentation updated
- [ ] No committed build artifacts

### For Hardware Changes

```bash
# Build and run emulator
make clean && make all && make emulator-run

# Compile the core/emulator RTL and run focused core tests
cd emulator
make compile_rtl
cd ../..
# See hw/core/README.md for standalone core_tb and core_perf_tb commands.

# Check for syntax errors
verilator --lint-only hw/core/rtl/*.sv
```

### For Software Changes

```bash
# Build all programs
cd sw
make all

# Verify memory files generated
ls -lh */build/*.mem

# Run on emulator
cd ../emulator
make run
```

### For Documentation

- [ ] Links are valid
- [ ] Code examples compile
- [ ] Formatting is consistent
- [ ] No spelling errors

## Commit Message Guidelines

### Format
```
Short summary (50 chars max)

Longer explanation if needed (wrap at 72 chars).
Explain WHY, not WHAT.

Fixes: #123
Related: #456
```

### Examples

**Good:**
```
Add support for RV32M multiply instruction

Implement MUL operation in mul_div_unit.sv with 2-cycle latency.
Update decoder to recognize MUL opcode and route appropriately.
Add testcases for MUL with overflow/underflow scenarios.

Fixes: #89
```

**Bad:**
```
Fix bug

Made changes to code.
```

### AI-assisted contributions

GitHub Copilot is used as a contributor to this repository for RTL fixes,
verification, and documentation. Commits it helped write are authored by
`Copilot` or carry this trailer, so they appear in the contributor list:

```
Co-authored-by: Copilot <223556219+Copilot@users.noreply.github.com>
```

AI-assisted changes follow the same rules as any other change: they must pass
the regressions in [`hw/core/verify/README.md`](../hw/core/verify/README.md) (or
the module's own tests), and a human reviews them before merging.

## Pull Request Process

1. **Create branch from main**
   ```bash
   git checkout -b feature/description
   ```

2. **Make changes and test**
   ```bash
   # Edit files
   # Run tests
   # Commit
   ```

3. **Rebase on latest main** (if needed)
   ```bash
   git fetch origin
   git rebase origin/main
   ```

4. **Push to your fork**
   ```bash
   git push origin feature/description
   ```

5. **Create Pull Request**
   - Title: Clear, descriptive
   - Description: Why this change matters
   - Reference related issues: `Fixes #123`

6. **Review Process**
   - Code review by maintainers
   - Address feedback
   - Ensure tests pass
   - Merge when approved

## Feature Proposals

For major features, please open an issue first:
1. Describe the feature
2. Explain the rationale
3. Link to related work
4. Discuss implementation approach

Examples:
- [ ] New instruction support
- [ ] Performance optimization
- [ ] New testbench
- [ ] Documentation improvement

## Bug Reports

Include:
- [ ] Clear title and description
- [ ] Steps to reproduce
- [ ] Expected vs. actual behavior
- [ ] Environment (OS, tools, versions)
- [ ] Relevant error messages/log

## Documentation Standards

### README Files

Each major folder should have `README.md` covering:
- Purpose and contents
- Quick start guide
- Key concepts
- Build/run instructions
- Common issues

### Code Documentation

```systemverilog
/// Brief description
/// 
/// Longer explanation of module/function behavior.
/// Include important implementation details.
///
/// @param input_signal Description
/// @return output_signal Description
module or_function() ...
```

### Technical Docs

- Use markdown format
- Include code examples
- Add diagrams (text or PNG)
- Link related docs
- Keep up-to-date

## Review Checklist

**For Reviewers:**

- [ ] Code follows style guide
- [ ] Logic is correct and efficient
- [ ] Tests are included and passing
- [ ] Documentation updated
- [ ] No breaking changes
- [ ] Commit messages are clear

**For Authors:**

- [ ] Addressed all feedback
- [ ] Tests added/updated
- [ ] Documentation updated
- [ ] Rebased on latest main
- [ ] No merge conflicts

## Questions?

- Check existing [issues](https://github.com/project/auriga/issues)
- Review [documentation](./README.md)
- Open a discussion

## Code of Conduct

This project is inclusive and welcoming. Please:
- Be respectful and constructive
- Assume good intentions
- Give credit where due
- Follow project norms

---

**Thank you for contributing to Auriga! 🚀**
