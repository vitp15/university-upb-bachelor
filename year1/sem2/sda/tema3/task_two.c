/* Plămădeală Vadim - 314CB */
#include "utils.h"

/* execute task 2 */
int task2(Graf graf, FILE *out, int kg) {
    int ship = 0, island = 0;
    /* get indexes of ship and island */
    getSourceDest(graf, &ship, &island);
    if (!existPath(graf, ship, island)) {
        fprintf(out, "Echipajul nu poate ajunge la insula\n");
        return 1;
    } else if (!existPath(graf, island, ship)) {
        fprintf(out,"Echipajul nu poate transporta comoara inapoi la corabie\n");
        return 1;
    }
    /* alloc memory for costs vector */
    int *costs = calloc(graf->n, sizeof(*costs));
    if (!costs) {
        printf("Alloc error\n");
        return 0;
    }
    /* get best path from island to ship (they will come inversed) */
    int *path = findBestPath(graf, island, ship, costs);
    if (!path) {
        free(costs);
        return 0;
    }
    /* swap path to be from island -> ship */
    int from = ship;
    int to = path[from];
    int prev = -1;
    while (from != -1) {  /* beacause path[island] = -1 */
        to = path[from];
        path[from] = prev;
        prev = from;
        from = to;
    }
    /* finish path swap */
    /* initialize necesar data variables */
    int id = island;
    int cost = 0;
    int min_depth = INT_MAX;
    int nr_paths = 0;
    /* print path and calculate cost sum of path */
    while (id != -1) {
        fprintf(out, "%s ", graf->name[id]);
        if (graf->depth[id] < min_depth && id != island && id != ship) {
            min_depth = graf->depth[id];
        }
        cost += costs[id];
        id = path[id];
    }
    /* callculate number of paths we
    need to make to get all treasure in ship */
    nr_paths = ceil((float) (kg / min_depth));
    /* print data in output file */
    fprintf(out, "\n%d\n%d\n%d\n", cost, min_depth, nr_paths);
    /* free memory */
    free(path);
    free(costs);
    return 1;
}

/* get index of island and ship */
void getSourceDest(Graf graf, int *ship, int *island) {
    *ship = -1;
    *island = -1;
    for (int i = 0; i < graf->n; i++) {
        if (!strcmp(graf->name[i], "Corabie")) {
            *ship = i;
        } else if (!strcmp(graf->name[i], "Insula")) {
            *island = i;
        }
        if (*ship != -1 && *island != -1) {
            break;
        }
    }
}

/* check if exist a path from source to destination */
int existPath(Graf graf, int source, int dest) {
    Coada coada = NULL;
    int *to_check = calloc(graf->n, sizeof(*to_check));
    if (!to_check) {
        printf("Alloc error\n");
        return 0;
    }
    int id = source;
    addInCoada(&coada, id);
    while (coada) {
        id = extractFromCoada(&coada);
        to_check[id] = 1;
        for (Arc parc = graf->arce[id]; parc; parc = parc->urm) {
            if (!to_check[parc->dir]) {
                addInCoada(&coada, parc->dir);
                to_check[parc->dir] = 1;
            }
            if (parc->dir == dest) {
                while (coada) {
                    extractFromCoada(&coada);
                }
                free(to_check);
                return 1;
            }
        }
    }
    free(to_check);
    return 0;
}

/* find best path with Dijkstra algoritm */
int *findBestPath(Graf graf, int source, int dest, int *costs) {
    int *path = calloc(graf->n, sizeof(*path));
    float *minims = calloc(graf->n, sizeof(*minims));
    int *visited = calloc(graf->n, sizeof(*visited));
    int id = source;
    if (!path || !minims || !visited) {
        printf("Alloc error\n");
        if (path) {
            free(path);
        }
        if (minims) {
            free(minims);
        }
        if (visited) {
            free(visited);
        }
        return NULL;
    }
    for (int i = 0; i < graf->n; i++) {
        minims[i] = FLT_MAX;
        path[i] = -1;
    }
    minims[source] = 0;
    while (id != -1) {
        if (id == dest) {
            break;
        }
        visited[id] = 1;
        /* check all paths from id index if we need to update anothers */
        for (Arc parc = graf->arce[id]; parc; parc = parc->urm) {
            float score = (float) parc->cost / (float) graf->depth[parc->dir];
            float prev = minims[id] != FLT_MAX ? minims[id] : 0;
            if (score + prev < minims[parc->dir] && !visited[parc->dir]) {
                minims[parc->dir] = score + prev;
                path[parc->dir] = id;
                costs[parc->dir] = parc->cost;
            }
        }
        id = getNextMinim(visited, minims, graf->n);
    }
    free(minims);
    free(visited);
    return path;
}

/* return next position with minim value */
int getNextMinim(int *visited, float *minims, int n) {
    float minimum = FLT_MAX;
    int pos_min = -1;
    for (int i = 0; i < n; i++) {
        if (!visited[i] && minims[i] < minimum) {
            minimum = minims[i];
            pos_min = i;
        }
    }
    return pos_min;
}
