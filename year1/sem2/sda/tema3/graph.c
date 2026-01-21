/* Plămădeală Vadim - 314CB */
#include "utils.h"

/* This function return graph with data that they read from file in */
Graf getGraph(FILE *in) {
    Graf graf = calloc(1, sizeof(*graf));
    if (!graf) {
        printf("Alloc error\n");
        return NULL;
    }
    graf->depth = NULL;
    int m = 0, readed = 0, cost = 0;
    int exist[2] = {0};
    int ids[2] = {0};
    char *name[2] = {NULL};
    /* scan n (number of nodes) and m (number of paths beween them) */
    fscanf(in, "%d %d\n", &graf->n, &m);
    /* alloc memory for char* where we will
    read our source and destination first */
    name[0] = calloc(MAX, sizeof(char));
    name[1] = calloc(MAX, sizeof(char));
    /* alloc memory for vectors name and arce from graf */
    graf->name = calloc(graf->n, sizeof(char*));
    graf->arce = calloc(graf->n, sizeof(*graf->arce));
    if (!name[0] || !name[1] || !graf->name || !graf->arce) {
        printf("Alloc error\n");
        freeGraph(&graf);
        return NULL;
    }
    /* initialize arce elements with NULL */
    for (int i = 0; i < graf->n; i++) {
        graf->arce[i] = NULL;
    }
    for (int i = 0; i < m; i++) {
        /* read source destination and cost */
        fscanf(in, "%s %s %d\n", name[0], name[1], &cost);
        exist[0] = 0;
        exist[1] = 0;
        for (int j = 0; j < readed; j++) {
            for (int k = 0; k < 2; k++) {
                /* verify if this name already exists */
                if (!strcmp(graf->name[j], name[k])) {
                    exist[k] = 1;
                    ids[k] = j;
                }
            }
            if (exist[0] && exist[1]) {
                break;
            }
        }
        for (int j = 0; j < 2; j++) {
            /* if name doesnt exist add them in graf data */
            if (!exist[j]) {
                graf->name[readed] = calloc(strlen(name[j]) + 1, sizeof(char));
                if (!graf->name[readed]) {
                    printf("Alloc error\n");
                    freeGraph(&graf);
                    return NULL;
                }
                strcpy(graf->name[readed], name[j]);
                ids[j] = readed;
                readed++;
            }
        }
        /* create arc to store path that we read */
        Arc new = calloc(1, sizeof(*new));
        if (!new) {
            printf("Alloc error\n");
            freeGraph(&graf);
            return NULL;
        }
        /* set data from arc */
        new->urm = NULL;
        new->cost = cost;
        new->dir = ids[1];
        if (graf->arce[ids[0]]) {
            Arc parc = graf->arce[ids[0]];
            /* go at the final of adjacency list to add our new path */
            for (; parc->urm; parc = parc->urm);
            parc->urm = new;
        } else {
            graf->arce[ids[0]] = new;
        }
    }
    // free memory
    free(name[0]);
    free(name[1]);
    return graf;
}

void makeBidirectional(Graf graf) {
    /* create a vector to store the inversized paths, then
    we will concatenate it with our main vector from graph */
    Arc *half = calloc(graf->n, sizeof(*half));
    if (!half) {
        printf("Alloc error\n");
        return;
    }
    /* initialize pur vector with NULL */
    for (int i = 0; i < graf->n; i++) {
        half[i] = NULL;
    }
    for (int i = 0; i < graf->n; i++) {
        for (Arc parc = graf->arce[i]; parc; parc = parc->urm) {
            /* create opus path */
            Arc new = calloc(1, sizeof(*new));
            if (!new) {
                printf("Alloc error\n");
                return;
            }
            new->urm = NULL;
            new->cost = parc->cost;
            new->dir = i;
            if (half[parc->dir]) {
                Arc parc1 = half[parc->dir];
                /* go at the end of adjancy list to add path */
                for (; parc1->urm; parc1 = parc1->urm);
                parc1->urm = new;
            } else {
                half[parc->dir] = new;
            }
        }
    }
    /* concatenate our main vector with second half with opous paths */
    for (int i = 0; i < graf->n; i++) {
        Arc parc = graf->arce[i];
        if (parc) {
            for (; parc->urm; parc = parc->urm);
            parc->urm = half[i];
        } else if (half[i]) {
            graf->arce[i] = half[i];
        }
    }
    free(half);
}

/* this function read deapth values and
store them in depth vector from our graph */
void getDepth(Graf graf, FILE *in) {
    /* alloc memory for depth vector */
    graf->depth = calloc(graf->n, sizeof(int));
    char *name = calloc(MAX, sizeof(char));
    if (!name || !graf->depth) {
        printf("Alloc error\n");
        return;
    }
    int depth = 0;
    for (int i = 0; i < graf->n; i++) {
        /* scan name depth */
        fscanf(in, "%s %d\n", name, &depth);
        for (int j = 0; j < graf->n; j++) {
            /* search name to add depth value at coresponding index */
            if (!strcmp(name, graf->name[j])) {
                graf->depth[j] = depth;
                break;
            }
        }
    }
    free(name);
}

/* this function free all memory from our graph */
void freeGraph(Graf *graf) {
    if (*graf) {
        if ((*graf)->name) {
            /* free elements from name vector */
            for (int i = 0; i < (*graf)->n; i++) {
                if ((*graf)->name[i]) {
                    free((*graf)->name[i]);
                }
            }
            free((*graf)->name);
        }
        if ((*graf)->arce) {
            /* free paths */
            for (int i = 0; i < (*graf)->n; i++) {
                if ((*graf)->arce[i]) {
                    for (Arc parc = (*graf)->arce[i]; parc;) {
                        Arc cpy = parc;
                        parc = parc->urm;
                        free(cpy);
                    }
                }
            }
            free((*graf)->arce);
        }
        if ((*graf)->depth) {
            free((*graf)->depth);
        }
        free(*graf);
        *graf = NULL;
    }
}
