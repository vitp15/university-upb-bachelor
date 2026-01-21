section .text
    global inorder_fixing

;   struct node {
;       int value;
;       struct node *left;
;       struct node *right;
;   } __attribute__((packed));

;;  inorder_fixing(struct node *node, struct node *parent)
;       functia va parcurge in inordine arborele binar de cautare, modificand
;       valorile nodurilor care nu respecta proprietatea de arbore binar
;       de cautare: |node->value > node->left->value, daca node->left exista
;                   |node->value < node->right->value, daca node->right exista.
;
;       Unde este nevoie de modificari se va aplica algoritmul:
;           - daca nodul actual este fiul stang, va primi valoare tatalui - 1,
;                altfel spus: node->value = parent->value - 1;
;           - daca nodul actual este fiul drept, va primi valoare tatalui + 1,
;                altfel spus: node->value = parent->value + 1;

;    @params:
;        node   -> nodul actual din arborele de cautare;
;        parent -> tatal/parintele nodului actual din arborele de cautare;

; ATENTIE: DOAR in frunze pot aparea valori gresite! 
;          Cititi SI fisierul README.md din cadrul directorului pentru exemple,
;          explicatii mai detaliate!

inorder_fixing:
    enter 0, 0
    pusha
    mov eax, [ebp + 8]       ; struct node *node
    mov ebx, [ebp + 12]      ; struct node *parent
    cmp eax, 0
    jz exit

    mov ecx, [eax + 4]       ; ecx = node->left
    mov edx, [eax + 8]       ; edx = node->right

    push eax
    push ecx
    call inorder_fixing      ; inorder_fixing(node->left, node)
    add esp, 8

    cmp ebx, 0               ; if parent == NULL go recursive right
    jz recursive_right

    pusha
    cmp eax, [ebx + 4]       ; verify if node is left or right from parent
    jnz right_node
left_node:
    mov edi, [ebx]           ; edi = parent->value
    cmp edi, [eax]           ; if (parent->value > node->value) go next
    jg next
    mov [eax], edi           ; node->value = parent->value
    dec dword [eax]          ; node->value--
    jmp next

right_node:
    mov edi, [ebx]           ; edi = parent->value
    cmp edi, [eax]           ; if (parent->value < node->value) go next
    jl next
    mov [eax], edi           ; node->value = parent->value
    inc dword [eax]          ; node->value++
next:
    popa

recursive_right:
    push eax
    push edx
    call inorder_fixing      ; inorder_fixing(node->right, node)
    add esp, 8

exit:
    popa
    leave
    ret
