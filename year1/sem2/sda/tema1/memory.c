/* Plămădeală Vadim - 314CBa */
#include "functions.h"

/* create banda like in requirments and alocate 
memory for them (if something dont work return null)*/
Banda createBanda() {
    Banda banda = calloc(1, sizeof(*banda));
    if (!banda) {
        return NULL;
    }
    banda->lista = createCelula('s');
    banda->lista->urm = createCelula('#');
    banda->lista->urm->pre = banda->lista;
    banda->crt = banda->lista->urm;
    return banda;
}

/* create an celula for stiva and return it 
(if something dont work return null) */
Stiva createStiva() {
    Stiva stiva = calloc(1, sizeof(*stiva));
    if (!stiva) {
        return NULL;
    }
    stiva->varf = NULL;
    stiva->urm = NULL;
    return stiva;
}

/* Create a celula for instructions list implementated as coada */
CoadaInstructions createInstruction(int id, char chr) {
    CoadaInstructions coada = calloc(1, sizeof(*coada));
    if (!coada) {
        return NULL;
    }
    coada->id = id;
    coada->chr = chr;
    coada->urm = NULL;
    coada->pre = NULL;
    return coada;
}

/* Create a celula for main list */
Lista createCelula(char val) {
    Lista celula = calloc(1, sizeof(*celula));
    if (!celula) {
        return NULL;
    }
    celula->val = val;
    celula->pre = NULL;
    celula->urm = NULL;
    return celula;
}

/* free all memory from our banda */
void distrugeBanda(Banda *banda) {
    for (Lista l = (*banda)->lista->urm; l; l = l->urm) {
        free(l->pre);
        l->pre = NULL;
        if (!l->urm) {
            free(l);
            l = NULL;
            break;
        }
    }
    free(*banda);
    *banda = NULL;
}

/* free memory from stiva */
void distrugeStiva(Stiva *stiva) {
    Stiva s = *stiva;
    if (*stiva) {
        if ((*stiva)->urm) {
            for (*stiva = (*stiva)->urm; (*stiva)->urm;
                        s = *stiva, *stiva = (*stiva)->urm) {
                free(s);
                s = NULL;
            }
            free(s);
            s = NULL;
        }
        free(*stiva);
        *stiva = NULL;
    }
}

/* Extract instruction from coada in id and chr pointer given as variables, 
and then free memory what was used for this instruction */
void extractInstruction(CoadaInstructions *instructions, int *id, char *chr) {
    *id = (*instructions)->id;
    *chr = (*instructions)->chr;
    CoadaInstructions toFree = *instructions;
    if ((*instructions)->urm != *instructions) {
        (*instructions)->urm->pre = (*instructions)->pre;
        (*instructions)->pre->urm = (*instructions)->urm;
        *instructions = (*instructions)->urm;
    } else {
        *instructions = NULL;
    }
    free(toFree);
    toFree = NULL;
}

/* free all memory from coada */
void distrugeCoada(CoadaInstructions *coada) {
    for (CoadaInstructions c = (*coada)->urm; c; c = c->urm) {
        free(c->pre);
        c->pre = NULL;
        if (!c->urm) {
            free(c);
            c = NULL;
            break;
        }
    }
}

/* extract List celula from stiva and then
free memory that was used for it in stiva*/
Lista extractFromStiva(Stiva *stiva) {
    if (*stiva) {
        Lista list = (*stiva)->varf;
        Stiva s = *stiva;
        *stiva = (*stiva)->urm;
        free(s);
        s = NULL;
        return list;
    } else {
        return NULL;
    }
}
