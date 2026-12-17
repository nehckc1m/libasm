section .text
global ft_calloc
extern malloc
extern __errno_location

ft_calloc:
    mov rax, rsi ; size to rax
    mul rdi ; multiply rdi with rax, rax = size * nmemb
    jc .int_overflow ; jc is jump if carry, which means if over 64 bits it will flag to 1
    push rax
    mov rdi, rax
    call malloc
    pop rcx
    test rax, rax
    jz .err
    mov rdx, rax ; keep the start address for return
    mov rdi, rax 
    mov al, 0 
    rep stosb ;  writes al in [rdi], rcx times
    mov rax, rdx
    ret




.err:
    ret

.int_overflow:
    sub rsp, 8 ; align stack for libc call
    call __errno_location
    add rsp, 8
    mov dword [rax], 12 ; errno = ENOMEM
    mov rax, 0 ; return NULL
    ret