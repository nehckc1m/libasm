section .text
global  ft_strcmp

ft_strcmp:
    mov rax, 0

.loop:
    mov dl, byte[rsi + rax]
    mov cl, byte[rdi + rax]
    cmp cl, dl
    jne .end
    cmp cl, 0
    je .end
    inc rax
    jmp .loop

.end:
    movzx rax, cl
    movzx rdx, dl
    sub rax, rdx
    ret