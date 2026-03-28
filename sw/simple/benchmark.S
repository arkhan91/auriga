# RV32IMCS Supervisor Mode Benchmark
# Tests CSR access, privilege levels, and S-mode operations

.section .text
.global _start

_start:
    # Initialize registers
    li x1, 0
    li x2, 0
    li x3, 0
    li x4, 0
    li x5, 0

    # Test M-mode CSR access
    csrr x1, mstatus    # Read mstatus
    csrr x2, misa       # Read misa
    csrr x3, mhartid    # Read mhartid

    # Test S-mode CSR access
    csrr x4, sstatus    # Read sstatus
    csrr x5, sie        # Read sie

    # Test CSR write
    li x6, 0x12345678
    csrw mscratch, x6   # Write to mscratch
    csrr x7, mscratch   # Read back

    # Test ECALL (should trap to M-mode)
    ecall

    # Test MRET (return from trap)
    mret

    # Test SRET (return from S-mode trap)
    sret

    # Test multiply operations (M extension)
    li x8, 10
    li x9, 20
    mul x10, x8, x9     # 10 * 20 = 200

    li x11, 15
    li x12, 7
    div x13, x11, x12   # 15 / 7 = 2

    # Test compressed instructions (C extension)
    c.li x14, 42        # Load immediate 42
    c.add x15, x14      # Add to x15

    # Infinite loop
loop:
    j loop