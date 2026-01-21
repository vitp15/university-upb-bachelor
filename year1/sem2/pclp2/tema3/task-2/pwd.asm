section .data
	back db "..", 0
	curr db ".", 0
	slash db "/", 0
	; declare global vars here

section .text
	global pwd
	extern strcmp
	extern strcat
	extern strrchr

;;	void pwd(char **directories, int n, char *output)
;	Adauga in parametrul output path-ul rezultat din
;	parcurgerea celor n foldere din directories
pwd:
	enter 0, 0
	pusha

	mov esi, [ebp + 8]             ; char **directories
	mov edx, [ebp + 12]            ; int n
	mov edi, [ebp + 16]            ; char *output

	xor ecx, ecx                   ; make 0 in ecx
	push edx                       ; save value edx on stack
	push ecx                       ; save value ecx on stack
	push dword slash               ; strcat(edi, slash)
	push edi
	call strcat
	add esp, 8
	pop ecx                        ; get ecx value

parcurge:
	push ecx                       ; save ecx value
	push curr                      ; eax = strcmp(dword [esi + ecx * 4], curr)
	push dword [esi + ecx * 4]
	call strcmp
	add esp, 8
	cmp eax, 0                     ; if eax is 0 jump to next
	jz next

	pop ecx                        ; get ecx value
	push ecx                       ; save ecx value
	push back                      ; eax = strcmp(dword [esi + ecx * 4], back)
	push dword [esi + ecx * 4]
	call strcmp
	add esp, 8
	cmp eax, 0                     ; if it's not '/' chr add new folder to output
	jnz add_folder

remove_folder:
	push '/'                       ; eax = strrchr(edi, '/')
	push edi
	call strrchr
	add esp, 8

	cmp eax, edi                   ; if '/' character is first jump to next
	jz next
	mov byte [eax], 0              ; remove last '/' character

	push '/'                       ; eax = strrchr(edi, '/')
	push edi
	call strrchr
	add esp, 8
	mov ebx, 1

loop_delete:                       ; set all characters after last '/' to 0 
	cmp byte [eax + ebx], 0
	jz finish_delete
	mov byte [eax + ebx], 0
	inc ebx
	jmp loop_delete

finish_delete:
	jmp next

add_folder:
	pop ecx                        ; get ecx value
	push ecx                       ; save ecx value
	push dword [esi + ecx * 4]     ; strcat(edi, dword [esi + ecx * 4])
	push edi
	call strcat
	add esp, 8
	push slash                     ; strcat(edi, slash)
	push edi
	call strcat
	add esp, 8

next:
	pop ecx                        ; get ecx value
	pop edx                        ; get edx value
	push edx                       ; save edx value
	inc ecx
	cmp ecx, edx
	jnz parcurge

	pop edx                        ; get edx value that remain in stack
	popa
	leave
	ret
