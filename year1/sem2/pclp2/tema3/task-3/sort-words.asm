global get_words
global compare_func
global sort

section .text
    extern qsort
    extern strlen
    extern strcmp
    extern strcpy
    extern calloc
    extern free

;; compare_func(constant void *a, constant void *b);
compare_func:
    push ebp
    mov ebp, esp
    push edx                    ; save edx, edi and esi on stack
    push edi
    push esi

    mov esi, [ebp + 8]          ; void *a
    mov edi, [ebp + 12]         ; void *b
    mov esi, [esi]              ; a value
    mov edi, [edi]              ; b value

    push edi
    call strlen                 ; eax = strlen(b)
    add esp, 4
    push eax                    ; save value on stack

    push esi
    call strlen                 ; eax = strlen(a)
    add esp, 4
    pop edx                     ; get value from stack in edx
    
    sub eax, edx                ; strlen(a) - strlen(b)
    jnz cmp_exit

cmp_lexical:
    push edi
    push esi
    call strcmp                 ; eax = strcmp(a, b)
    add esp, 8

cmp_exit:
    pop esi                     ; get esi, edi and edx values back
    pop edi
    pop edx
    mov esp, ebp
    pop ebp
    ret

;; sort(char **words, int number_of_words, int size)
;  functia va trebui sa apeleze qsort pentru soratrea cuvintelor 
;  dupa lungime si apoi lexicografix
sort:
    enter 0, 0
    pusha

    mov esi, [ebp + 8]          ; char **words
    mov ecx, [ebp + 12]         ; int number_of_words
    mov edx, [ebp + 16]         ; int size

    push compare_func
    push edx
    push ecx
    push esi
    call qsort                  ; qsort(words, nr_of_words, size, compar_func)
    add esp, 16

    popa
    leave
    ret

;; get_words(char *s, char **words, int number_of_words)
;  separa stringul s in cuvinte si salveaza cuvintele in words
;  number_of_words reprezinta numarul de cuvinte
get_words:
    enter 0, 0
    pusha

    mov esi, [ebp + 8]          ; char *s
    mov edi, [ebp + 12]         ; char **words
    mov edx, [ebp + 16]         ; int number_of_words
    sub esp, 20                 ; create space for local variables on stack
    mov [esp + 16], esi         ; save char *s on stack
    mov [esp + 12], edi         ; save char **words on stack
    mov [esp + 8], edx          ; save int number_of_words on stack

    push esi
    call strlen
    add esp, 4
    mov [esp + 4], eax          ; save strlen(s) value on stack
    inc eax

    push 4
    push eax
    call calloc                 ; eax = calloc(strlen(s) + 1, 4)
    add esp, 8
    mov [esp], eax              ; save addres of allocated memory on stack
    mov ebx, [esp]              ; place addres of allocated memory in ebx

    push esi
    push ebx
    call strcpy                 ; strcpy(ebx, esi) copy char *s value in ebx
    add esp, 8
    mov esi, [esp]              ; move in esi our allocated memory

    mov ecx, [esp + 4]          ; move in ecx strlen(s) value from stack
    dec ecx
parcurge_sir:
    cmp byte [esi + ecx], ' '   ; verify if its a delimitator remove it
    jz remove_delimitator
    cmp byte [esi + ecx], ','
    jz remove_delimitator
    cmp byte [esi + ecx], '.'
    jz remove_delimitator
    cmp byte [esi + ecx], 10
    jz remove_delimitator

    jmp parcurge_next           ; if we dont found a delimitator go to next
remove_delimitator:
    mov byte [esi + ecx], 0     ; place 0 in place of delimitator

parcurge_next:
    dec ecx
    jns parcurge_sir

    xor ecx, ecx
    cmp byte [esi], 0           ; if byte is not 0 go to add_words
    jnz add_words

go_to_first_word:               ; go through string to first nonzero character
    inc esi
    cmp byte [esi], 0
    jz go_to_first_word

add_words:
    mov edi, [esp + 12]         ; char **words from stack
    mov edi, [edi + ecx * 4]    ; edi = words[ecx]
    push ecx                    ; save ecx value on stack
    push esi
    push edi
    call strcpy                 ; strcpy(edi, esi)
    pop edi                     ; get back values from stack
    pop esi
    pop ecx
    inc ecx
    cmp ecx, [esp + 8]          ; compare with number_of_words
    jz finish_add_words         ; if it was last word jump to finish

go_to_next_word:                ; go through string to first zero character
    inc esi
    cmp byte [esi], 0
    jnz go_to_next_word

go_over_zeros:                  ; go through string to first nonzero character
    inc esi
    cmp byte [esi], 0
    jz go_over_zeros

    jmp add_words

finish_add_words:
    mov esi, [esp]
    push esi
    call free                   ; free allocated memory
    add esp, 4

    add esp, 20                 ; clear memory from stack
    popa
    leave
    ret
