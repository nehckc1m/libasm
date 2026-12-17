section .text
global ft_write
extern __errno_location

ft_write:

    mov rax ,1
    syscall
    test rax, rax
    js .err ; jump if signed
    ret

.err:
    neg rax
    push rax
    call __errno_location ; rax point errno adress
    pop rcx
    mov [rax], ecx ; it's like *rax = ecx and using ecx cuz it's a int 
    mov rax, -1
    ret

    
