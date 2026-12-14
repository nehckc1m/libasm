section .text
global ft_write
extern __errno_location

ft_write:

    mov rax ,1
    syscall
    test rax, rax
    jns .ok
    neg rax
    push rax
    call __errno_location
    pop rcx
    mov [rax], ecx
    mov rax, -1

.ok:
    ret

    
