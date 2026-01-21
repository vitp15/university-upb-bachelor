extern array_idx_2      ;; int array_idx_2

section .text
    global inorder_intruders

;   struct node {
;       int value;
;       struct node *left;
;       struct node *right;
;   } __attribute__((packed));

;;  inorder_intruders(struct node *node, struct node *parent, int *array)
;       functia va parcurge in inordine arborele binar de cautare, salvand
;       valorile nodurilor care nu respecta proprietatea de arbore binar
;       de cautare: |node->value > node->left->value, daca node->left exista
;                   |node->value < node->right->value, daca node->right exista
;
;    @params:
;        node   -> nodul actual din arborele de cautare;
;        parent -> tatal/parintele nodului actual din arborele de cautare;
;        array  -> adresa vectorului unde se vor salva valorile din noduri;

; ATENTIE: DOAR in frunze pot aparea valori gresite!
;          vectorul array este INDEXAT DE LA 0!
;          Cititi SI fisierul README.md din cadrul directorului pentru exemple,
;          explicatii mai detaliate!

; HINT: folositi variabila importata array_idx_2 pentru a retine pozitia
;       urmatorului element ce va fi salvat in vectorul array.
;       Este garantat ca aceasta variabila va fi setata pe 0 la fiecare
;       test al functiei inorder_intruders.      

inorder_intruders:
    enter 0, 0
    pusha
    mov eax, [ebp + 8]          ; struct node *node
    mov esi, [ebp + 12]         ; struct node *parent
    mov ebx, [ebp + 16]         ; int *array
    cmp eax, 0
    jz exit

    mov ecx, [eax + 4]          ; ecx = node->left
    mov edx, [eax + 8]          ; edx = node->right

    push ebx
    push eax
    push ecx
    call inorder_intruders      ; inorder_intruders(node->left, node, array)
    add esp, 12

    cmp esi, 0                  ; if parent == NULL go recursive right
    jz recursive_right

    pusha
    cmp eax, [esi + 4]          ; verify if we are left or right from parent
    jnz right_node
left_node:
    mov edi, [eax]              ; edi = node->value
    cmp edi, [esi]              ; if (node->value < parent->value) go to next
    jl next
    mov eax, [array_idx_2]
    mov [ebx + eax * 4], edi    ; array[array_idx_2] = node->value
    inc dword [array_idx_2]     ; array_idx_2++
    jmp next

right_node:
    mov edi, [eax]              ; edi = node->value
    cmp edi, [esi]              ; if (node->value > parent->value) go to next
    jg next
    mov eax, [array_idx_2]
    mov [ebx + eax * 4], edi    ; array[array_idx_2] = node->value
    inc dword [array_idx_2]     ; array_idx_2++
next:
    popa

recursive_right:
    push ebx
    push eax
    push edx
    call inorder_intruders      ; inorder_intruders(node->left, node, array)
    add esp, 12

exit:
    popa
    leave
    ret
