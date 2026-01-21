/* PLAMADEALA Vadim 314CB */
#include "functions.h"

/* Create a matrix of pixels reading them from in file
return this matrix or NULL if something goes wrong */
Pixel** getPixelMatrix(FILE *in, int size) {
    Pixel **matrix = calloc(size, sizeof(*matrix));
    if (!matrix) {
        return NULL;
    }
    for (int i = 0; i < size; i++) {
        matrix[i] = calloc(size, sizeof(**matrix));
        if (!matrix[i]) {
            return NULL;
        }
        for (int j = 0; j < size; j++) {
            matrix[i][j] = calloc(1, sizeof(***matrix));
            if (!matrix[i][j]) {
                return NULL;
            }
            fread(&matrix[i][j]->R, sizeof(unsigned char), 1, in);
            fread(&matrix[i][j]->G, sizeof(unsigned char), 1, in);
            fread(&matrix[i][j]->B, sizeof(unsigned char), 1, in);
        }
    }
    return matrix;
}

/* Create a matrix of pixels from a tree where this data
are saved return this matrix or NULL if something goes wrong */
Pixel** getPixelMatrixFromArb(Arbore arbore, int size) {
    Pixel **matrix = calloc(size, sizeof(*matrix));
    if (!matrix) {
        return NULL;
    }
    for (int i = 0; i < size; i++) {
        matrix[i] = calloc(size, sizeof(**matrix));
        if (!matrix[i]) {
            return NULL;
        }
    }
    Coada coada = NULL;
    Arbore arb = NULL;
    int x = 0, y = 0, sz = size;
    addInCoada(&coada, arbore, x, y, sz);
    while (coada) {
        extractFromCoada(&coada, &arb, &x, &y, &sz);
        if (arb->pixel) {
            fillMatrix(matrix, arb->pixel, x, y, sz);
        } else {
            sz /= 2;
            addInCoada(&coada, arb->ss, x, y, sz);
            addInCoada(&coada, arb->ds, x, y + sz, sz);
            addInCoada(&coada, arb->dj, x + sz, y + sz, sz);
            addInCoada(&coada, arb->sj, x + sz, y, sz);
        }
    }
    return matrix;
}

/* Free all memory from pixels matrix */
void freePixelMatrix(Pixel** matrix, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            free(matrix[i][j]);
        }
        free(matrix[i]);
    }
    free(matrix);
}

/* Add an item in coada (data: tree "arb", int x, y and size)
return 1 if succed or 0 if something goes wrong */
int addInCoada(Coada *coada, Arbore arb, int x, int y, int size) {
    Coada new = calloc(1, sizeof(*new));
    if (!new) {
        return 0;
    }
    new->arb = arb;
    new->x = x;
    new->y = y;
    new->size = size;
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
    return 1;
}

/* Extract data from coada */
void extractFromCoada(Coada *coada, Arbore *arb, int *x, int*y, int*size) {
    if (!(*coada)) {
        return;
    }
    *arb = (*coada)->arb;
    *x = (*coada)->x;
    *y = (*coada)->y;
    *size = (*coada)->size;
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
}

/* Add an item in coada that is used to go through tree
(data: tree "arb", int x, y and size)
return 1 if succed or 0 if something goes wrong */
int addInCoadaP(CoadaParcurgere *coada, Arbore arb) {
    CoadaParcurgere new = calloc(1, sizeof(*new));
    if (!new) {
        return 0;
    }
    new->arb = arb;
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
    return 1;
}

/* Extract data from tree (that is used to go through them) */
void extractFromCoadaP(CoadaParcurgere *coada, Arbore *arb) {
    if (!(*coada)) {
        return;
    }
    *arb = (*coada)->arb;
    if ((*coada)->pre == *coada) {
        free(*coada);
        *coada = NULL;
    } else {
        CoadaParcurgere cpy = *coada;
        (*coada)->urm->pre = (*coada)->pre;
        (*coada)->pre->urm = (*coada)->urm;
        *coada = (*coada)->urm;
        free(cpy);
    }
}

/* Alloc memory for an tree cel, return this cel or NULL if alloc fail */
Arbore createArbCel() {
    Arbore arb = calloc(1, sizeof(*arb));
    if (!arb) {
        return NULL;
    }
    arb->ss = NULL;
    arb->ds = NULL;
    arb->dj = NULL;
    arb->sj = NULL;
    arb->pixel = NULL;
    return arb;
}

/* Free all data from tree */
void freeArb(Arbore arbore) {
    CoadaParcurgere parcurge = NULL;
    addInCoadaP(&parcurge, arbore);
    Arbore arb = NULL;
    while (parcurge) {
        extractFromCoadaP(&parcurge, &arb);
        if (arb->ss) {
            addInCoadaP(&parcurge, arb->ss);
        }
        if (arb->ds) {
            addInCoadaP(&parcurge, arb->ds);
        }
        if (arb->dj) {
            addInCoadaP(&parcurge, arb->dj);
        }
        if (arb->sj) {
            addInCoadaP(&parcurge, arb->sj);
        }
        free(arb->pixel);
        free(arb);
    }
}
