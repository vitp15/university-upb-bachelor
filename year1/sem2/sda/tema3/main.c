/* Plămădeală Vadim - 314CB */
#include "utils.h"

int main(int argc, char *argv[]) {
    Graf graf = NULL;
    /* open our files */
    FILE *in = fopen("tema3.in", "rt");
    FILE *out = fopen("tema3.out", "wt");
    if (!in || !out) {
        if (in) {
            fclose(in);
        } else if (out) {
            fclose(out);
        }
        printf("File opening failed\n");
        return -1;
    }
    /* succes will have value 1 if task will complete succesfuly */
    int succes = 0;
    if (argc > 1) {
        if (!strcmp(argv[1], "1")) {
            /* get our graph */
            graf = getGraph(in);
            if (!graf) {
                return -1;
            }
            /* make our paths bidirectionals */
            makeBidirectional(graf);
            /* execute task 1 */
            succes = task1(graf, out);
        } else if (!strcmp(argv[1], "2")) {
            int kg = 0;
            /* get our graph */
            graf = getGraph(in);
            if (!graf) {
                return -1;
            }
            /* get depth values */
            getDepth(graf, in);
            if (!graf->depth) {
                return -1;
            }
            /* scan kg value */
            fscanf(in, "%d", &kg);
            /* execute task 2 */
            succes = task2(graf, out, kg);
        }
    }
    if (!succes) {
        printf("Task execution failed\n");
    }
    /* free all used memory */
    freeGraph(&graf);
    fclose(in);
    fclose(out);
    return 0;
}
