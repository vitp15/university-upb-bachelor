/* PLAMADEALA Vadim 314CB */
#include "functions.h"

/* Fund number of nivels in tree also how many blocks with one color
are saved in tree and determinate the maximum length of one block of
color, then write all this data in output file */
void task1(FILE *out, unsigned int size, Arbore arbore) {
    CoadaParcurgere parcurge = NULL;
    Arbore arb = NULL;
    int succes = 1, nr_blocuri = 0, niv = 1, max_size = 0;
    int on_curr_niv = 0, on_next_niv = 0;
    succes *= addInCoadaP(&parcurge, arbore);
    on_curr_niv = 1;
    while (parcurge) {
        extractFromCoadaP(&parcurge, &arb);
        on_curr_niv--;
        if (arb->pixel) {
            nr_blocuri++;
            if (!max_size) {
                /* 1 << (niv - 1) = 2 ^ (niv - 1) */
                max_size = (int) size / (1 << (niv - 1));
            }
        } else {
            succes *= addInCoadaP(&parcurge, arb->ss);
            succes *= addInCoadaP(&parcurge, arb->ds);
            succes *= addInCoadaP(&parcurge, arb->dj);
            succes *= addInCoadaP(&parcurge, arb->sj);
            on_next_niv += 4;
            if (!succes) {
                // printf("Error when crossing tree\n");
                return;
            }
        }
        if (!on_curr_niv && on_next_niv) {
            niv++;
            on_curr_niv = on_next_niv;
            on_next_niv = 0;
        }
    }
    fprintf(out, "%d\n", niv);
    fprintf(out, "%d\n", nr_blocuri);
    fprintf(out, "%d\n", max_size);
}

/* Save tree data in comprimed file (out) */
void task2(FILE *out, unsigned int size, Arbore arbore) {
    fwrite(&size, sizeof(unsigned int), 1, out);
    unsigned char type = 0;
    CoadaParcurgere parcurge = NULL;
    int succes = 1;
    succes *= addInCoadaP(&parcurge, arbore);
    if (!succes) {
        // printf("Error when crossing tree\n");
        return;
    }
    Arbore arb = NULL;
    while (parcurge) {
        extractFromCoadaP(&parcurge, &arb);
        if (arb->pixel) {
            type = 1;
            fwrite(&type, sizeof(unsigned char), 1, out);
            fwrite(&arb->pixel->R, sizeof(unsigned char), 1, out);
            fwrite(&arb->pixel->G, sizeof(unsigned char), 1, out);
            fwrite(&arb->pixel->B, sizeof(unsigned char), 1, out);
        } else {
            type = 0;
            fwrite(&type, sizeof(unsigned char), 1, out);
            succes *= addInCoadaP(&parcurge, arb->ss);
            succes *= addInCoadaP(&parcurge, arb->ds);
            succes *= addInCoadaP(&parcurge, arb->dj);
            succes *= addInCoadaP(&parcurge, arb->sj);
            if (!succes) {
                // printf("Error when crossing tree\n");
                return;
            }
        }
    }
}

/* Get data from tree and recreate ppm file */
void task3(FILE *out, Arbore arb, int size) {
    fprintf(out, "P6\n%d %d\n255\n", size, size);
    Pixel **pixel_matrix = getPixelMatrixFromArb(arb, size);
    if (!pixel_matrix) {
        // printf("Error when getting pixels data in matrix\n");
        return;
    }
    /* Write data in ppm file */
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            fwrite(&pixel_matrix[i][j]->R, sizeof(unsigned char), 1, out);
            fwrite(&pixel_matrix[i][j]->G, sizeof(unsigned char), 1, out);
            fwrite(&pixel_matrix[i][j]->B, sizeof(unsigned char), 1, out);
        }
    }
    freePixelMatrix(pixel_matrix, size);
}
