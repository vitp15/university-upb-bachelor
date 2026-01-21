
section .data

section .text
	global checkers

checkers:
    ;; DO NOT MODIFY
    push ebp
    mov ebp, esp
    pusha

    mov eax, [ebp + 8]	; x
    mov ebx, [ebp + 12]	; y
    mov ecx, [ebp + 16] ; table

    ;; DO NOT MODIFY
    ;; FREESTYLE STARTS HERE

down_left:
    sub eax, 1                  ; check if we can to move down
    js up_left
    sub ebx, 1                  ; check if we can to move left
    js down_right
    lea edx, [ecx + eax * 8]
    mov byte [edx + ebx], 1     ; set 1 on down - left moving position

down_right:
    add ebx, 2                  ; check if we can to move right
    cmp ebx, 8
    jns get_back_position
    lea edx, [ecx + eax * 8]
    mov byte [edx + ebx], 1     ; set 1 on down - right moving position

get_back_position:
    sub ebx, 1                  ; get back with colon postion

up_left:
    add eax, 2                  ; check if we can to move up
    cmp eax, 8
    jns exit
    sub ebx, 1                  ; check if we can to move left
    js up_right
    lea edx, [ecx + eax * 8]
    mov byte [edx + ebx], 1     ; set 1 on up - left moving position

up_right:
    add ebx, 2                  ; check if we can to move right
    cmp ebx, 8
    jns exit
    lea edx, [ecx + eax * 8]
    mov byte [edx + ebx], 1     ; set 1 on up - right moving position

exit:

    ;; FREESTYLE ENDS HERE
    ;; DO NOT MODIFY
    popa
    leave
    ret
    ;; DO NOT MODIFY