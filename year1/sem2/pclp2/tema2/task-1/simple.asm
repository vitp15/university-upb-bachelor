%include "../include/io.mac"

section .text
    global simple
    extern printf

simple:
    ;; DO NOT MODIFY
    push    ebp
    mov     ebp, esp
    pusha

    mov     ecx, [ebp + 8]  ; len
    mov     esi, [ebp + 12] ; plain
    mov     edi, [ebp + 16] ; enc_string
    mov     edx, [ebp + 20] ; step

    ;; DO NOT MODIFY
   
    ;; Your code starts here

    jmp parcurge
    
corect:
    sub byte [edi + ecx], 26  ; Number of letters

parcurge:
    sub ecx, 1
    mov al, byte [esi + ecx]  ; get char
    mov byte [edi + ecx], al  ; mov char at corect memory addres from edi
    add byte [edi + ecx], dl  ; make alphabetical rotaction with value of ecx
    cmp byte [edi + ecx], 91  ; next value from 'Z' (90) in ASCII
    jns corect
    cmp ecx, 1                ; if we have more character
    jns parcurge

    ;; Your code ends here
    
    ;; DO NOT MODIFY

    popa
    leave
    ret
    
    ;; DO NOT MODIFY
