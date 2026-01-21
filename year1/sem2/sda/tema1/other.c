/* Plămădeală Vadim - 314CBa */
#include "functions.h"

#define FIVE 5
#define SIX 6
#define SPACE 32
#define NEW_LINE 10

/* Create new instruction with id and chr and add it 
in instructions list (that is implemented as coada) 
return 1 if succed and 0 if not */
int addInstruction(CoadaInstructions *instructions, int id, char chr) {
    if (!(*instructions)) {
        *instructions = createInstruction(id, chr);
        if (*instructions) {
            (*instructions)->urm = *instructions;
            (*instructions)->pre = *instructions;
            return 1;
        } else {
            return 0;
        }
    } else {
        CoadaInstructions instruction = createInstruction(id, chr);
        if (instruction) {
            instruction->pre = (*instructions)->pre;
            (*instructions)->pre->urm = instruction;
            (*instructions)->pre = instruction;
            instruction->urm = (*instructions);
            return 1;
        } else {
            return 0;
        }
    }
}

/* print curent data from banda in file out */
void printBanda(Banda banda, FILE *out) {
    for (Lista parcurgere = banda->lista->urm; parcurgere;
                                parcurgere = parcurgere->urm) {
        if (parcurgere != banda->crt) {
            fprintf(out, "%c", parcurgere->val);
        } else {
            fprintf(out, "|%c|", parcurgere->val);
        }
    }
    fprintf(out, "\n");
}

/* execute instruction from coada ,,instructions",
if succed return 1, else return 0 */
int execute(Banda banda, CoadaInstructions *instructions,
                        Stiva *undo, Stiva *redo, FILE *out) {
    int id = 0, succes = 1;
    char chr = 0;
    extractInstruction(instructions, &id, &chr);
    if (id == 0) {
        if (banda->crt->pre != banda->lista) {
            succes *= addListInStiva(banda->crt, undo);
            distrugeStiva(redo);
            banda->crt = banda->crt->pre;
        }
    } else if (id == 1) {
        succes *= addListInStiva(banda->crt, undo);
        distrugeStiva(redo);
        if (!banda->crt->urm) {
            banda->crt->urm = createCelula('#');
            banda->crt->urm->pre = banda->crt;
        }
        banda->crt = banda->crt->urm;
    } else if (id == 2) {
        Lista curent = banda->crt;
        succes *= move_left_at_chr(banda, chr);
        if (!succes) {
            fprintf(out, "ERROR\n");
            succes = 1;
        }
    } else if (id == 3) {
        succes *= move_right_at_chr(banda, chr);
    } else if (id == 4) {
        if (banda->crt->pre != banda->lista) {
            Lista cel = createCelula(chr);
            if (!cel) {
                succes = 0;
            }
            cel->urm = banda->crt;
            cel->pre = banda->crt->pre;
            banda->crt->pre->urm = cel;
            banda->crt->pre = cel;
            banda->crt = banda->crt->pre;
        } else {
            fprintf(out, "ERROR\n");
        }
    } else if (id == FIVE) {
        Lista cel = createCelula(chr);
        if (!cel) {
            succes = 0;
        }
        cel->pre = banda->crt;
        cel->urm = banda->crt->urm;
        if (banda->crt->urm) {
            banda->crt->urm->pre = cel;
        }
        banda->crt->urm = cel;
        banda->crt = banda->crt->urm;
    } else if (id == SIX) {
        banda->crt->val = chr;
        distrugeStiva(undo);
        distrugeStiva(redo);
    }
    return succes;
}

/* Add celula ,,curent" in stiva, return 1 if succed and 0 if not */
int addListInStiva(Lista curent, Stiva *stiva) {
    Stiva varf = createStiva();
    if (!varf) {
        return 0;
    }
    if (*stiva) {
        varf->urm = *stiva;
    }
    *stiva = varf;
    (*stiva)->varf = curent;
    return 1;
}

/* Remove whitespace from the end of string 
(first checker had whitespaces at the end of some instructions) */
void removeWhiteSpace(char *str) {
    for (int i = (int) strlen(str) - 1;
                str[i] == SPACE || str[i] == NEW_LINE; i--) {
        str[i] = 0;
    }
}
