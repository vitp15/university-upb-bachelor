/* Plămădeală Vadim - 314CB */
#include "utils.h"

/* This function add an element in queue */
void addInCoada(Coada *coada, int nod) {
    Coada new = calloc(1, sizeof(*new));
    if (!new) {
        printf("Alloc error\n");
        return;
    }
    new->nod = nod;
    if (!(*coada)) {
        new->pre = new;
        new->urm = new;
        *coada = new;
    } else {
        new->pre = (*coada)->pre;
        new->urm = *coada;
        (*coada)->pre->urm = new;
        (*coada)->pre = new;
    }
}

/* This function extract element from queue */
int extractFromCoada(Coada *coada) {
    int nod = -1;
    if (!(*coada)) {
        return nod;
    }
    nod = (*coada)->nod;
    if ((*coada)->pre == *coada) {
        free(*coada);
        *coada = NULL;
    } else {
        Coada cpy = *coada;
        (*coada)->urm->pre = (*coada)->pre;
        (*coada)->pre->urm = (*coada)->urm;
        *coada = (*coada)->urm;
        free(cpy);
    }
    return nod;
}
