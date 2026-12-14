section .text
global ft_strdup
extern malloc
extern ft_strlen
extern ft_strcpy

ft_strdup:
    push rdi
    call ft_strlen
    inc rax
    mov rdi, rax
    call malloc
    test rax, rax ; testing malloc
    jz .err ; malloc failed
    pop rsi
    mov rdi, rax ; contains dest adress
    call ft_strcpy
    ret


.err:
    pop rdi
    ret