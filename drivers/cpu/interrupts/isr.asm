BITS 32

global isr0
extern isr_handler

section .text

isr0:
    cld

    pushad

    mov ebx, esp
    and esp, 0xFFFFFFF0

    call isr_handler

    mov esp, ebx

    popad
    iretd


section .note.GNU-stack noalloc noexec nowrite progbits