%include "../include/io.mac"

struc proc
    .pid: resw 1
    .prio: resb 1
    .time: resw 1
endstruc

section .text
    global sort_procs

sort_procs:
    ;; DO NOT MODIFY
    enter 0,0
    pusha

    mov edx, [ebp + 8]      ; processes
    mov eax, [ebp + 12]     ; length
    ;; DO NOT MODIFY

    ;; Your code starts here

repeat:
    push eax
    push edx
    xor ecx, ecx               ; number of times we swiched elements
    jmp sort

swich:
    inc ecx
    movzx ebx, word [esp + 20]
    mov word [edx], bx         ; set pid to current element
    movzx ebx, byte [esp + 16]
    mov byte [edx + 2], bl     ; set prio to current
    movzx ebx, word [esp + 12]
    mov word [edx + 3], bx     ; set time to current
    movzx ebx, word [esp + 8]
    mov word [edx - 5], bx     ; set pid to prev
    movzx ebx, byte [esp + 4]
    mov byte [edx - 3], bl     ; set prio to prev
    movzx ebx, word [esp]
    mov word [edx - 2], bx     ; set time to prev
    add esp, 24                ; clear data added in stack

sort:
    sub eax, 1
    jz exit

    movzx ebx, word [edx]      ; get pid
    push ebx
    movzx ebx, byte [edx + 2]  ; get prio
    push ebx
    movzx ebx, word [edx + 3]  ; get time
    push ebx

    lea edx, [edx + 5]         ; move to next elem
    movzx ebx, word [edx]      ; get pid
    push ebx
    movzx ebx, byte [edx + 2]  ; get prio
    push ebx
    movzx ebx, word [edx + 3]  ; get time
    push ebx

    mov ebx, dword [esp + 16]  ; prio of first element to comapre
    mov esi, dword [esp + 4]   ; prio of second compared element

    cmp esi, ebx
    jz sort_by_time
    js swich                   ; if prio of second is smaller swich elements
    add esp, 24                ; clear data added in stack
    jmp sort

sort_by_time:
    mov ebx, dword [esp + 12]  ; time of first element to comapre
    mov esi, dword [esp]       ; time of second compared element

    cmp esi, ebx
    jz sort_by_pid
    js swich                   ; if time of second is smaller swich elements
    add esp, 24                ; clear data added in stack
    jmp sort

sort_by_pid:
    mov ebx, dword [esp + 20]  ; pid of first element to comapre
    mov esi, dword [esp + 8]   ; pid of second compared element

    cmp esi, ebx
    js swich                   ; if pid of second is smaller swich elements
    add esp, 24                ; clear data added in stack
    jmp sort

exit:
    pop edx                    ; reset initial value
    pop eax                    ; reset initial value
    cmp ecx, 0
    jnz repeat                 ; if is not sorted repeat sort

    ;; Your code ends here
    
    ;; DO NOT MODIFY
    popa
    leave
    ret
    ;; DO NOT MODIFY