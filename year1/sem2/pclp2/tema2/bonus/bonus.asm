section .data

section .text
    global bonus

bonus:
    ;; DO NOT MODIFY
    push ebp
    mov ebp, esp
    pusha

    mov eax, [ebp + 8]	; x
    mov ebx, [ebp + 12]	; y
    mov ecx, [ebp + 16] ; board

    ;; DO NOT MODIFY
    ;; FREESTYLE STARTS HERE

down_left:
    sub eax, 1                  ; check if we can to move down
    js up_left
    sub ebx, 1                  ; check if we can to move left
    js down_right
    mov edx, 1                  ; after setting byte 1 go down_right
    jmp set_byte

down_right:
    add ebx, 2                  ; check if we can to move right
    cmp ebx, 8
    jns get_back_position
    mov edx, 2                  ; after setting byte 1 go get_back_position
    jmp set_byte

get_back_position:
    sub ebx, 1                  ; get back with colon postion

up_left:
    add eax, 2                  ; check if we can to move up
    cmp eax, 8
    jns exit
    sub ebx, 1                  ; cjeck if we can to move left
    js up_right
    mov edx, 3                  ; after setting byte 1 go up_right
    jmp set_byte

up_right:
    add ebx, 2                  ; check if we can to move right
    cmp ebx, 8
    jns exit
    xor edx, edx                ; to dont go back after seting byte

set_byte:
    push ecx                    ; save all data in stack
    push eax
    push ebx
    push edx
    mov edx, eax
    mov eax, 7
    sub eax, edx                ; make eax = 7 - eax
    cmp eax, 4                  ; if we need to write in second int go on them
    js corect_int
    sub eax, 4                  ; to know what line on secon int we will write
    add ecx, 4

corect_int:
    mov edx, eax
    mov eax, 3
    sub eax, edx                ; make eax = 3 - eax (because of lsb)
    add ecx, eax                ; go on corect byte where we need to set bit 1
    mov dl, 1

perform_left_shift:
    dec ebx
    js finish_shift
    shl dl, 1                   ; perform left shift on dl with 1 ebx times
    jmp perform_left_shift

finish_shift:
    or byte [ecx], dl           ; set corect byte 1
    pop edx                     ; get all data back
    pop ebx
    pop eax
    pop ecx
    cmp edx, 1                  ; verify where to continue
    jz down_right
    cmp edx, 2
    jz get_back_position
    cmp edx, 3
    jz up_right

exit:

    ;; FREESTYLE ENDS HERE
    ;; DO NOT MODIFY
    popa
    leave
    ret
    ;; DO NOT MODIFY