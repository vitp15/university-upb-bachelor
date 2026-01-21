/* PLAMADEALA Vadim 314CB */
#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
    unsigned char R;
    unsigned char G;
    unsigned char B;
} *Pixel;

typedef struct arb {
    Pixel pixel;
    struct arb *ss, *ds, *dj, *sj;
} *Arbore;

typedef struct coada {
    struct coada *urm, *pre;
    int x, y, size;
    Arbore arb;
} *Coada;

typedef struct coada_parc {
    struct coada_parc *urm, *pre;
    Arbore arb;
} *CoadaParcurgere;

Arbore readArb(FILE *in, int size, int prag);
Pixel** getPixelMatrix(FILE *in, int size);
void freePixelMatrix(Pixel** matrix, int size);
unsigned long long powTwo(unsigned long long x);
Pixel checkSimilarity(Pixel **matrix, int size, int x, int y, int prag);
int addInCoada(Coada *coada, Arbore arb, int x, int y, int size);
void extractFromCoada(Coada *coada, Arbore *arb, int *x, int*y, int*size);
Arbore createArbCel();
int addInCoadaP(CoadaParcurgere *coada, Arbore arb);
void extractFromCoadaP(CoadaParcurgere *coada, Arbore *arb);
void freeArb(Arbore arbore);
void task1(FILE *out, unsigned int size, Arbore arbore);
void task2(FILE *out, unsigned int size, Arbore arbore);
void task3(FILE *out, Arbore arb, int size);
Arbore getArbComprimat(FILE *in, int size);
Pixel** getPixelMatrixFromArb(Arbore arbore, int size);
void fillMatrix(Pixel **matrix, Pixel pixel, int x, int y, int size);
int getNumberFromString(const char *number);
int tenInPow(int x);
