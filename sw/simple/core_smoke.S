    .section .text.startup, "ax", @progbits
    .globl _start
    .type _start, @function
_start:
    call main
1:
    j 1b
    .size _start, .-_start
