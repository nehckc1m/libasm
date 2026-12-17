section .text
global ft_strcpy

ft_strcpy:
    mov rax, 0
.loop:
    cmp byte[rsi + rax], 0
    je .end
    mov dl, byte[rsi + rax]
    mov byte[rdi + rax], dl
    inc rax
    jmp .loop
.end:
    mov byte[rdi + rax], 0
    mov rax, rdi
    ret
