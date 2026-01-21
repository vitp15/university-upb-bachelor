%include "../include/io.mac"

struc avg
    .quo: resw 1
    .remain: resw 1
endstruc

struc proc
    .pid: resw 1
    .prio: resb 1
    .time: resw 1
endstruc

    ;; Hint: you can use these global arrays
section .data
    prio_result dd 0, 0, 0, 0, 0
    time_result dd 0, 0, 0, 0, 0

section .text
    global run_procs

run_procs:
    ;; DO NOT MODIFY

    push ebp
    mov ebp, esp
    pusha

    xor ecx, ecx

clean_results:
    mov dword [time_result + 4 * ecx], dword 0
    mov dword [prio_result + 4 * ecx],  0

    inc ecx
    cmp ecx, 5
    jne clean_results

    mov ecx, [ebp + 8]      ; processes
    mov ebx, [ebp + 12]     ; length
    mov eax, [ebp + 16]     ; proc_avg
    ;; DO NOT MODIFY
   
    ;; Your code starts here

    push ebx
    push ecx
    push eax

calc_sum:
    cmp ebx, 0
    jz next
    sub ebx, 1
    movzx edx, byte [ecx + 2]               ; get prio
    sub edx, 1
    movzx eax, word [ecx + 3]               ; get time
    inc dword [prio_result + edx * 4]       ; increase nr of corespondent prio
    add dword [time_result + edx * 4], eax  ; add to sum of corespondent prio
    add ecx, 5                              ; go to next element
    jmp calc_sum

next:
    mov ebx, 5                              ; number of prio's
    mov ecx, dword [esp]                    ; place address of proc_avg in ecx

divide:
    cmp ebx, 0
    jz exit
    sub ebx, 1
    xor edx, edx                            ; clear edx
    mov eax, dword [time_result + ebx * 4]  ; get divident
    mov esi, dword [prio_result + ebx * 4]  ; get divisor
    cmp esi, 0                              ; if divisor is 0 pass
    jz divide
    div esi
    mov word [ecx + ebx * 4], ax            ; place result
    mov word [ecx + ebx * 4 + 2], dx        ; place rest of division operation
    jmp divide

exit:
    pop eax
    pop ecx
    pop ebx

    ;; Your code ends here
    
    ;; DO NOT MODIFY
    popa
    leave
    ret
    ;; DO NOT MODIFY