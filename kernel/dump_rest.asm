[BITS 64]
[GLOBAL dump_rest]
[GLOBAL dump_return_stub]

section .bss
align 8
saved_kernel_rsp:
    resq 1

section .text

dump_rest:
    push rbx
    push rbp
    push r12
    push r13
    push r14
    push r15
    mov [rel saved_kernel_rsp], rsp

    mov rbx, rdi
    cli

    mov ax, [rbx  + 24]
    mov ds, ax
    mov ax, [rbx + 16]
    mov es, ax
    mov ax, [rbx + 8]
    mov fs, ax
    mov ax, [rbx + 0]
    mov gs, ax

    mov rsp, [rbx + 192]
    push qword [rbx + 184] ; rflags
    push qword [rbx + 176] ; cs
    push qword [rbx + 168] ; rip

    mov r8, [rbx + 32]
    mov r9, [rbx + 40]
    mov r10, [rbx + 48]
    mov r11, [rbx + 56]
    mov r12, [rbx + 64]
    mov r13, [rbx + 72]
    mov r14, [rbx + 80]
    mov r15, [rbx + 88]
    mov rdi, [rbx + 96]
    mov rsi, [rbx + 104]
    mov rbp, [rbx + 112]
    mov rdx, [rbx + 128]
    mov rcx, [rbx + 136]
    mov rax, [rbx + 144]
    mov rbx, [rbx + 120]
    iretq

dump_return_stub:
    cli
    cld
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov rsp, [rel saved_kernel_rsp]
    pop r15
    pop r14
    pop r13
    pop r12
    pop rbp
    pop rbx
    ret

[section .note.GNU-stack noalloc noexec nowrite progbits]
