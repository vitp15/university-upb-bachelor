section .data
	; declare global vars here

section .text
	global reverse_vowels

;;	void reverse_vowels(char *string)
;	Cauta toate vocalele din string-ul `string` si afiseaza-le
;	in ordine inversa. Consoanele raman nemodificate.
;	Modificare se va face in-place
reverse_vowels:
	pop edi                        ; save returning addres
	pop esi                        ; get string
	xor ecx, ecx

get_vocals:
	cmp byte [esi + ecx], 'a'      ; verify if character equals with a
	jnz continue1                  ; if no continue
	push 'a'                       ; if yes push vocal a on stack
	jmp continue5                  ; go to continue5 (dont verify other
	                               ; vowels because we found one)
								   ; repeat this process for all vowels
continue1:
	cmp byte [esi + ecx], 'e'
	jnz continue2
	push 'e'
	jmp continue5

continue2:
	cmp byte [esi + ecx], 'i'
	jnz continue3
	push 'i'
	jmp continue5

continue3:
	cmp byte [esi + ecx], 'o'
	jnz continue4
	push 'o'
	jmp continue5

continue4:
	cmp byte [esi + ecx], 'u'
	jnz continue5
	push 'u'

continue5:
	inc ecx                        ; increase ecx
	cmp byte [esi + ecx], 0        ; verify if they are at the end of string
	jnz get_vocals

	xor ecx, ecx

set_vocals:
	cmp byte [esi + ecx], 'a'      ; verify if character equals with a
	jnz continue6                  ; if no continue
	pop eax                        ; if yes pop values from stack in eax
	sub byte [esi + ecx], 'a'      ; make character equals with 0
	add byte [esi + ecx], al       ; add value to character
	jmp continue10                 ; dont verify other vocal because we found one
	                               ; repeat checking process for all vocals

continue6:
	cmp byte [esi + ecx], 'e'
	jnz continue7
	pop eax
	sub byte [esi + ecx], 'e'
	add byte [esi + ecx], al
	jmp continue10

continue7:
	cmp byte [esi + ecx], 'i'
	jnz continue8
	pop eax
	sub byte [esi + ecx], 'i'
	add byte [esi + ecx], al
	jmp continue10

continue8:
	cmp byte [esi + ecx], 'o'
	jnz continue9
	pop eax
	sub byte [esi + ecx], 'o'
	add byte [esi + ecx], al
	jmp continue10

continue9:
	cmp byte [esi + ecx], 'u'
	jnz continue10
	pop eax
	sub byte [esi + ecx], 'u'
	add byte [esi + ecx], al

continue10:
	inc ecx                        ; inrease ecx
	cmp byte [esi + ecx], 0        ; verify if they are at the end of string
	jnz set_vocals

	push esi                       ; push string back at their place
	push edi                       ; push returning adrres back to their place
	ret
