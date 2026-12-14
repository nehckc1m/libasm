section .text
global ft_calloc
extern malloc
extern __errno_location

ft_calloc:
    mov rax, rsi
    mul rdi ; multiply operand and it's always with rax
    jc .int_overflow ; jc is jump if carry
    push rax
    mov rdi, rax
    call malloc
    pop rcx
    test rax, rax
    jz .err
    mov rdx, rax
    mov rdi, rax
    mov al, 0
    rep stosb
    mov rax, rdx
    ret




.err:
    ret

.int_overflow:
    sub rsp, 8
    call __errno_location
    add rsp, 8
    mov dword [rax], 12
    mov rax, 0
    ret