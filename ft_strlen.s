section .text
global ft_strlen

ft_strlen:
    mov rax, 0
.loop:
    cmp byte[rdi + rax], 0 ; [rdi + rax] is like rdi[rax]
    je .end
    inc rax
    jmp .loop

.end:
    ret