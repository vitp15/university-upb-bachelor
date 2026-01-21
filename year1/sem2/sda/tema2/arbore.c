/* PLAMADEALA Vadim 314CB */
#include "functions.h"

/* Get data from input ppm file in a matrix of pixels,
then create the tree by checking similarity of color from
equals blocks with size 2 ^ n, return created tree 
or NULL if something goes wrong */
Arbore readArb(FILE *in, int size, int prag) {
    Pixel **pixel_matrix = getPixelMatrix(in, size);
    if (!pixel_matrix) {
        return NULL;
    }
    int x = 0, y = 0, sz = size, succes = 0;
    Coada coada = NULL;
    Arbore arbore = createArbCel(), arb = NULL;
    if (!arbore) {
        return NULL;
    }
    succes = addInCoada(&coada, arbore, x, y, size);
    if (!succes) {
        return NULL;
    }
    while (coada) {
        extractFromCoada(&coada, &arb, &x, &y, &sz);
        arb->pixel = checkSimilarity(pixel_matrix, sz, x, y, prag);
        /* If it isn't a block that we will save as one color,
        create tree descendets */
        if (!arb->pixel) {
            sz /= 2;
            arb->ss = createArbCel();
            succes *= addInCoada(&coada, arb->ss, x, y, sz);
            arb->ds = createArbCel();
            succes *= addInCoada(&coada, arb->ds, x, y + sz, sz);
            arb->dj = createArbCel();
            succes *= addInCoada(&coada, arb->dj, x + sz, y + sz, sz);
            arb->sj = createArbCel();
            succes *= addInCoada(&coada, arb->sj, x + sz, y, sz);
            if (!succes) {
                return NULL;
            }
        }
    }
    freePixelMatrix(pixel_matrix, size);
    return arbore;
}

/* Read comprimed file in and create a tree, return this tree
or NULL if something goes wrong */
Arbore getArbComprimat(FILE *in, int size) {
    Arbore arbore = createArbCel(), arb = NULL;
    if (!arbore) {
        return NULL;
    }
    CoadaParcurgere parcurge = NULL;
    unsigned char type = 0;
    int succes = 0;
    succes = addInCoadaP(&parcurge, arbore);
    if (!succes) {
        return NULL;
    }
    while (parcurge) {
        extractFromCoadaP(&parcurge, &arb);
        fread(&type, sizeof(unsigned char), 1, in);
        if (type) {
            Pixel pixel = calloc(1, sizeof(*pixel));
            fread(&pixel->R, sizeof(unsigned char), 1, in);
            fread(&pixel->G, sizeof(unsigned char), 1, in);
            fread(&pixel->B, sizeof(unsigned char), 1, in);
            arb->pixel = pixel;
        } else if (!type) {
            arb->ss = createArbCel();
            succes = addInCoadaP(&parcurge, arb->ss);
            arb->ds = createArbCel();
            succes = addInCoadaP(&parcurge, arb->ds);
            arb->dj = createArbCel();
            succes = addInCoadaP(&parcurge, arb->dj);
            arb->sj = createArbCel();
            succes = addInCoadaP(&parcurge, arb->sj);
            if (!succes) {
                return NULL;
            }
        }
    }
    return arbore;
}
