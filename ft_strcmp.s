section .text
global  ft_strcmp

ft_strcmp:

.loop:
    mov bl, byte[rsi]
    mov cl, byte[rdi]
    cmp cl, bl
    jne .end
    cmp cl, 0
    je .end
    inc rsi
    inc rdi
    jmp .loop

.end:
    sub cl, bl
    movsx rax, cl
    ret