/* Plămădeală Vadim - 314CB */
#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <math.h>
#include <float.h>

#define MAX 100

typedef struct arc {
    struct arc *urm;
    int cost;
    int dir;
} *Arc;

typedef struct {
    char **name;
    int *depth;
    int n;
    Arc *arce;
} *Graf;

typedef struct coada {
    struct coada *urm, *pre;
    int nod;
} *Coada;

Graf getGraph(FILE *in);
void getDepth(Graf graf, FILE *in);
void freeGraph(Graf *graf);
int task1(Graf graf, FILE *out);
int task2(Graf graf, FILE *out, int kg);
void makeBidirectional(Graf graf);
int *getZones(Graf graf, int *maxZones);
void addInCoada(Coada *coada, int nod);
int extractFromCoada(Coada *coada);
int checkZones(int *zones, int n, int x);
int *getCostsPerZone(Graf graf, int maxZone, int* zones);
int findMinim(Graf graf, int *to_check, int x);
int allChecked(int *zones, int *to_check, int n, int x);
int cmp(const void *a, const void *b);
void getSourceDest(Graf graf, int *ship, int *island);
int existPath(Graf graf, int source, int dest);
int *findBestPath(Graf graf, int source, int dest, int *costs);
int getNextMinim(int *visited, float *minims, int n);
