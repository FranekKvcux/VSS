BITS 32

global isr0
extern isr_handler

section .text

isr0:
    pushad

    call isr_handler

    popad
    iretd