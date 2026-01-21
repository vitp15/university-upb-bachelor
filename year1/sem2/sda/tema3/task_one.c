/* Plămădeală Vadim - 314CB */
#include "utils.h"

/* execute task 1 */
int task1(Graf graf, FILE *out) {
    int maxZone = 0;
    /* get zones vector (on each index is stored zone of node) */
    int *zones = getZones(graf, &maxZone);
    if (!zones) {
        return 0;
    }
    /* get vector with costs of min path for all zones */
    int *costsPerZone = getCostsPerZone(graf, maxZone, zones);
    if (!costsPerZone) {
        return 0;
    }
    /* printf all data in output file */
    fprintf(out, "%d\n", maxZone);
    for (int i = 0; i < maxZone; i++) {
        fprintf(out, "%d\n", costsPerZone[i]);
    }
    /* free memory */
    free(costsPerZone);
    free(zones);
    return 1;
}

/* return a vector where at each index will be
zone of elemnt from graph at the same index */
int *getZones(Graf graf, int *maxZones) {
    Coada coada = NULL;
    /* alloc memory */
    int *zones = calloc(graf->n, sizeof(*zones));
    int *to_check = calloc(graf->n, sizeof(*to_check));
    if (!zones || !to_check) {
        printf("Alloc error\n");
        if (to_check) {
            free(to_check);
        } else if (zones) {
            free(zones);
        }
        return NULL;
    }
    int id = checkZones(zones, graf->n, 0);
    int zone = 0;
    while (id != -1) {
        zone++;
        addInCoada(&coada, id);
        to_check[id] = 1;
        /* set coresponding zone values at indexes */
        while (coada) {
            id = extractFromCoada(&coada);
            zones[id] = zone;
            for (Arc parc = graf->arce[id]; parc; parc = parc->urm) {
                if (!to_check[parc->dir]) {
                    addInCoada(&coada, parc->dir);
                    to_check[parc->dir] = 1;
                }
            }
        }
        /* get next unexpored element */
        id = checkZones(zones, graf->n, 0);
    }
    /* free memory */
    free(to_check);
    *maxZones = zone;
    return zones;
}

/* return first element with x value or -1 if x value doesnt exist */
int checkZones(int *zones, int n, int x) {
    for (int i = 0; i < n; i++) {
        if (zones[i] == x) {
            return i;
        }
    }
    return -1;
}

/* verify if all elements that have value x
in zones have it too in to_check vector */
int allChecked(int *zones, int *to_check, int n, int x) {
    for (int i = 0; i < n; i++) {
        if (zones[i] == x && to_check[i] != x) {
            return 0;
        }
    }
    return 1;
}

/* function for qsort */
int cmp(const void *a, const void *b) {
    return *((int*) a) - *((int*) b);
}

/* get costs of MST from all zones */
int *getCostsPerZone(Graf graf, int maxZone, int *zones) {
    int *to_check = calloc(graf->n, sizeof(*to_check));
    int *costsPerZone = calloc(maxZone, sizeof(*costsPerZone));
    if (!to_check || !costsPerZone) {
        printf("Alloc error\n");
        if (costsPerZone) {
            free(costsPerZone);
        } else if (to_check) {
            free(to_check);
        }
        return NULL;
    }
    for (int i = 1; i <= maxZone; i++) {
        to_check[checkZones(zones, graf->n, i)] = i;
        /* calculate cost of zone i */
        while (!allChecked(zones, to_check, graf->n, i)) {
            costsPerZone[i - 1] += findMinim(graf, to_check, i);
        }
    }
    free(to_check);
    /* sort zone costs */
    qsort(costsPerZone, maxZone, sizeof(*costsPerZone), cmp);
    return costsPerZone;
}

/* find minim cost from all paths of elements from indexes
same as in vector to_check that have value x at taht indexes */
int findMinim(Graf graf, int *to_check, int x) {
    int minim = INT_MAX;
    int dir = 0;
    for (int i = 0; i < graf->n; i++) {
        if (to_check[i] == x) {
            for (Arc parc = graf->arce[i]; parc; parc = parc->urm) {
                if (parc->cost < minim && to_check[parc->dir] != x) {
                    minim = parc->cost;
                    dir  = parc->dir;
                }
            }
        }
    }
    to_check[dir] = x;
    return minim;
}
