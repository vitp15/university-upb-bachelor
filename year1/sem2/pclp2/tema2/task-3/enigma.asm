%include "../include/io.mac"

;; defining constants, you can use these as immediate values in your code
LETTERS_COUNT EQU 26

section .data
    extern len_plain

section .text
    global rotate_x_positions
    global enigma
    extern printf

; void rotate_x_positions(int x, int rotor, char config[10][26], int forward);
rotate_x_positions:
    ;; DO NOT MODIFY
    push ebp
    mov ebp, esp
    pusha

    mov eax, [ebp + 8]  ; x
    mov ebx, [ebp + 12] ; rotor
    mov ecx, [ebp + 16] ; config (address of first element in matrix)
    mov edx, [ebp + 20] ; forward
    ;; DO NOT MODIFY
    ;; TODO: Implement rotate_x_positions
    ;; FREESTYLE STARTS HERE

    push ecx

mov_at_rotor:
    cmp ebx, 0
    jz continue
    add ecx, 52             ; move at adress of current rotor
    sub ebx, 1
    jmp mov_at_rotor

continue:
    add ecx, 26             ; move at second line to add them in stack
    cmp eax, 0              ; if we dont have to shift go to exit
    jz exit
    cmp edx, 1              ; verify what type of shift we need to do
    jz make_right_shift

    add edx, 2              ; number of lines to add elements in stack
left_shift:
    mov ebx, eax            ; save eax value in ebx
    add ecx, eax            ; start to add in stack from eax from current line
    mov edi, 2              ; nr of postion from here to add in stack in left
add_in_stack:
    sub ecx, 1
    sub eax, 1
    movzx esi, byte [ecx]
    push esi                ; save value in stack
    cmp eax, 0
    jnz add_in_stack

    add ecx, 26             ; go to the end of line to add rest vals in stack
    add eax, 26
    sub eax, ebx            ; number of remaining elements to add in stack
    sub edi, 1
    cmp edi, 0
    jnz add_in_stack

    sub edx, 1
    mov eax, ebx            ; restore eax value
    sub ecx, 52             ; go to the start of previous line
    sub ecx, eax
    cmp edx, 0
    jnz left_shift

    jmp write_back

make_right_shift:
    mov edx, 2              ; number of lines to add elements in stack

right_shift:
    mov ebx, eax            ; save eax value in ebx
    add ecx, 26
    sub ecx, eax            ; start to add in stack from the end - x position
    mov eax, 26
    sub eax, ebx
    mov edi, 2              ; nr of postion from here to add in stack in left
add_in_stack1:
    sub ecx, 1
    sub eax, 1
    movzx esi, byte [ecx]
    push esi                ; save value in stack
    cmp eax, 0
    jnz add_in_stack1

    add ecx, 26             ; go to the end of line to add rest vals in stack
    add eax, ebx            ; restore eax value from ebx (nr of vals from end)
    sub edi, 1
    cmp edi, 0
    jnz add_in_stack1

    sub edx, 1
    mov eax, ebx            ; restore eax value
    sub ecx, 78             ; go to the start of previous line
    add ecx, ebx
    cmp edx, 0
    jnz right_shift

write_back:
    add ecx, 26             ; go back at the start of first line from rotor
    mov ebx, 52             ; number of elements in rotor

add_back:
    pop eax
    mov byte [ecx], al      ; place corect element back in rotor
    inc ecx
    sub ebx, 1
    jnz add_back

exit:
    pop ecx

    ;; FREESTYLE ENDS HERE
    ;; DO NOT MODIFY
    popa
    leave
    ret
    ;; DO NOT MODIFY

; void enigma(char *plain, char key[3], char notches[3], char config[10][26], char *enc);
enigma:
    ;; DO NOT MODIFY
    push ebp
    mov ebp, esp
    pusha

    mov eax, [ebp + 8]  ; plain (address of first element in string)
    mov ebx, [ebp + 12] ; key
    mov ecx, [ebp + 16] ; notches
    mov edx, [ebp + 20] ; config (address of first element in matrix)
    mov edi, [ebp + 24] ; enc
    ;; DO NOT MODIFY
    ;; TODO: Implement enigma
    ;; FREESTYLE STARTS HERE

    push eax                        ; [esp + 24] plain
    push ebx                        ; [esp + 20] key
    push ecx                        ; [esp + 16] notches
    push edx                        ; [esp + 12] config
    push edi                        ; [esp + 8] enc
    sub esp, 4                      ; int i
    mov dword [esp], 0
    sub esp, 4                      ; int pos
    mov dword [esp], 0

encrypt:
    mov ecx, dword [esp + 4]        ; get int i
    mov esi, [esp + 24]             ; get plain
    movzx ebx, byte [esi + ecx]     ; get char i from plain
    mov esi, [esp + 12]             ; get config
    mov eax, -1
    lea esi, [esi + 234]            ; start pos of second line in plugboard

find_in_plugboard:
    inc eax
    movzx edi, byte [esi + eax]
    cmp ebx, edi                    ; verify if we found our chr
    jnz find_in_plugboard
    mov [esp], eax

rotate_third_rotor:
    mov eax, 0                      ; left shift
    push eax
    mov eax, [esp + 16]             ; config (+4 because one push)
    push eax
    mov eax, 2                      ; third rotor
    push eax
    mov eax, 1                      ; offset 1
    push eax
    call rotate_x_positions
    add esp, 16

    mov edi, [esp + 20]             ; get key
    movzx esi, byte [edi + 2]       ; key for third rotor
    mov ebx, [esp + 16]             ; get notches
    movzx ebx, byte [ebx + 2]       ; notch for third rotor
    inc byte [edi + 2]
    cmp byte [edi + 2], 91          ; if we are not bigger than Z
    js verify_second_rotor
    sub byte [edi + 2], 26

verify_second_rotor:
    movzx edi, byte [edi + 1]       ; key for second rotor
    mov edx, [esp + 16]             ; get notches
    movzx edx, byte [edx + 1]       ; notch for second rotor
    cmp edx, edi                    ; verify if notch for rotor 2 = key 2
    jz rotate_second_rotor
    cmp esi, ebx                    ; verify if notch for rotor 3 = key 3
    jnz third_rotor

rotate_second_rotor:
    mov eax, 0                      ; left shift
    push eax
    mov eax, [esp + 16]             ; config (+4 because one push)
    push eax
    mov eax, 1                      ; second rotor
    push eax
    mov eax, 1                      ; offset 1
    push eax
    call rotate_x_positions
    add esp, 16

    mov edi, [esp + 20]             ; get key
    movzx esi, byte [edi + 1]       ; key for second rotor
    mov ebx, [esp + 16]             ; get notches
    movzx ebx, byte [ebx + 1]       ; notch for second rotor
    inc byte [edi + 1]
    cmp byte [edi + 1], 91          ; if we are not bigger than Z
    js verify_first_rotor
    sub byte [edi + 1], 26

verify_first_rotor:
    cmp esi, ebx
    jnz third_rotor

rotate_first_rotor:
    mov eax, 0                      ; left shift
    push eax
    mov eax, [esp + 16]             ; config (+4 because one push)
    push eax
    mov eax, 0                      ; first rotor
    push eax
    mov eax, 1                      ; offset 1
    push eax
    call rotate_x_positions
    add esp, 16

    mov edi, [esp + 20]             ; get key
    inc byte [edi]
    cmp byte [edi], 91              ; if we are not bigger than Z
    js third_rotor
    sub byte [edi], 26

third_rotor:
    mov esi, [esp + 12]             ; get config
    lea esi, [esi + 130]            ; start position of second line in rotor 3
    mov eax, [esp]                  ; get int pos
    movzx ebx, byte [esi + eax]     ; get char from position pos
    sub esi, 26                     ; go on first line of rotor 3
    mov eax, -1

find_in_third_rotor:
    inc eax
    movzx edi, byte [esi + eax]
    cmp ebx, edi                    ; verify if we found our chr
    jnz find_in_third_rotor
    mov [esp], eax

second_rotor:
    mov esi, [esp + 12]             ; get config
    lea esi, [esi + 78]             ; start position of second line in rotor 2
    movzx ebx, byte [esi + eax]     ; get char from position pos
    sub esi, 26                     ; go on first line of rotor 2
    mov eax, -1

find_in_second_rotor:
    inc eax
    movzx edi, byte [esi + eax]
    cmp ebx, edi                    ; verify if we found our chr
    jnz find_in_second_rotor
    mov [esp], eax

first_rotor:
    mov esi, [esp + 12]             ; get config
    lea esi, [esi + 26]             ; start position of second line in rotor 1
    movzx ebx, byte [esi + eax]     ; get char from position pos
    sub esi, 26                     ; go on first line of rotor 1
    mov eax, -1

find_in_first_rotor:
    inc eax
    movzx edi, byte [esi + eax]
    cmp ebx, edi                    ; verify if we found our chr
    jnz find_in_first_rotor
    mov [esp], eax

reflector:
    mov esi, [esp + 12]             ; get config
    lea esi, [esi + 156]            ; start position of first line reflector
    movzx ebx, byte [esi + eax]     ; get char from position pos
    add esi, 26                     ; go on second line of reflector
    mov eax, -1

find_in_reflector:
    inc eax
    movzx edi, byte [esi + eax]
    cmp ebx, edi                    ; verify if we found our chr
    jnz find_in_reflector
    mov [esp], eax

back_rotor_one:
    mov esi, [esp + 12]             ; get config (line 1 of rotor 1)
    movzx ebx, byte [esi + eax]     ; get char from position pos
    add esi, 26                     ; go on second line of rotor 1
    mov eax, -1

find_in_rotor_one:
    inc eax
    movzx edi, byte [esi + eax]
    cmp ebx, edi                    ; verify if we found our chr
    jnz find_in_rotor_one
    mov [esp], eax

back_rotor_two:
    mov esi, [esp + 12]             ; get config
    lea esi, [esi + 52]             ; start position of second line rotor 2
    movzx ebx, byte [esi + eax]     ; get char from position pos
    add esi, 26                     ; go on second line of rotor 2
    mov eax, -1

find_in_rotor_two:
    inc eax
    movzx edi, byte [esi + eax]
    cmp ebx, edi                    ; verify if we found our chr
    jnz find_in_rotor_two
    mov [esp], eax

back_rotor_three:
    mov esi, [esp + 12]             ; get config
    lea esi, [esi + 104]            ; start position of second line rotor 3
    movzx ebx, byte [esi + eax]     ; get char from position pos
    add esi, 26                     ; go on second line of rotor 3
    mov eax, -1

find_in_rotor_three:
    inc eax
    movzx edi, byte [esi + eax]
    cmp ebx, edi                    ; verify if we found our chr
    jnz find_in_rotor_three
    mov [esp], eax

back_plugboard:
    mov esi, [esp + 12]             ; get config
    lea esi, [esi + 234]            ; start position of second line plugboard
    movzx ebx, byte [esi + eax]     ; get char from position pos

    mov ecx, dword [esp + 4]        ; get int i
    mov esi, [esp + 8]              ; get enc
    mov byte [esi + ecx], bl        ; set encrypted char

    inc ecx
    mov [esp + 4], ecx
    cmp ecx, dword [len_plain]
    jnz encrypt

    add esp, 28                     ; free all memory from our stack

    ;; FREESTYLE ENDS HERE
    ;; DO NOT MODIFY
    popa
    leave
    ret
    ;; DO NOT MODIFY