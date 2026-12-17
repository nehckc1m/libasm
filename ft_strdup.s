section .text
global ft_strdup
extern malloc
extern ft_strlen
extern ft_strcpy

ft_strdup:
    push rdi ; pushing source adresse to stack
    call ft_strlen ; lenght of source into rax
    inc rax ; +1 for '\0' 
    mov rdi, rax ; lenght to rdi
    call malloc 
    test rax, rax ; testing malloc
    jz .err ; if malloc fail 
    pop rsi ; source adresse to rsi
    mov rdi, rax ; contains dest adress
    call ft_strcpy ; copies rsi to rdi (source to dest), return dest in rax
    ret


.err:
    pop rdi; rebalance for stack alignment
    ret