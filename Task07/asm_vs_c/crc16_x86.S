/* the same function written by hand in assembly language, only for x86-64: rdi = p, rsi = n, result in ax */
    .globl crc16_asm
    .type crc16_asm,@function
crc16_asm:
    movl  $0xFFFF,%eax
    testq %rsi,%rsi
    jz    3f
1:  movzbl (%rdi),%edx
    incq  %rdi
    shll  $8,%edx
    xorl  %edx,%eax
    movl  $8,%ecx
2:  leal  (%rax,%rax),%edx      /* edx = crc << 1 */
    movl  %edx,%r8d
    xorl  $0x1021,%r8d
    testl $0x8000,%eax          /* highest bit set? */
    movl  %edx,%eax
    cmovnzl %r8d,%eax           /* no jump: the time does not depend on the data */
    decl  %ecx
    jnz   2b
    movzwl %ax,%eax
    decq  %rsi
    jnz   1b
3:  ret
    .size crc16_asm,.-crc16_asm
    .section .note.GNU-stack,"",@progbits
