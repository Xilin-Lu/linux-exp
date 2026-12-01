/* assmb.s — x86-64 汇编例程: int asm_add(int a, int b) */
    .text
    .globl asm_add
    .type asm_add, @function
asm_add:
    movl %edi, %eax
    addl %esi, %eax
    ret
    .size asm_add, .-asm_add

    .section .note.GNU-stack,"",@progbits
