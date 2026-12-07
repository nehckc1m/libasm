section .text
global ft_write

ft_write:

    mov rax ,1
    syscall
    test rax, rax
    jns .ok
    neg rax
    push rax
    call __errno_location
    pop rcx


.ok:
    ret

    
