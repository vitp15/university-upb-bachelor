/* PLAMADEALA Vadim 314CB */
#include "functions.h"

#define ARGS_NR 5

int main(int argc, char const *argv[]) {
    /* If arguments are wrong return -1 */
    if ((argc < ARGS_NR - 1 || (strcmp(argv[1], "-d") && argc < ARGS_NR))) {
        // printf("Please enter corect arguments\n");
        return -1;
    }
    FILE *in = NULL;
    FILE *out = NULL;
    Arbore arbore = NULL;
    int size = 0;
    /* If we are in c1 or c2 tasks make tree reading from binary file
    givven as argument */
    if (!strcmp(argv[1], "-c1") || !strcmp(argv[1], "-c2")) {
        char format[2] = {0};
        int max_color = 0;
        in = fopen(argv[3], "rb");
        if (!in) {
            // printf("File open failed\n");
            return -1;
        }
        fscanf(in, "%s%d%d%d", format, &size, &size, &max_color);
        /* Move pointer position of input file by 1 (to avoid \n character) */
        fseek(in, 1, SEEK_CUR);
        arbore = readArb(in, size, getNumberFromString(argv[2]));
        if (!arbore) {
            // printf("Failed to put data in arb\n");
            return -1;
        }
        /* If we are in c1 open out file for this task
        and make task1 or task2 for c2 */
        if (!strcmp(argv[1], "-c1")) {
            out = fopen(argv[4], "wt");
            if (!out) {
                // printf("File open failed\n");
                return -1;
            }
            task1(out, size, arbore);
        } else if (!strcmp(argv[1], "-c2")) {
            out = fopen(argv[4], "wb");
            if (!out) {
                // printf("File open failed\n");
                return -1;
            }
            task2(out, (unsigned int) size, arbore);
        }
    /* If we are in -d arggument open comprimed file and also
    file to write , get tree from comprimed file and then write
    output file in ppm format */
    } else if (!strcmp(argv[1], "-d")) {
        in = fopen(argv[2], "rb");
        if (!in) {
            // printf("File open failed\n");
            return -1;
        }
        out = fopen(argv[3], "wb");
        if (!out) {
            // printf("File open failed\n");
            return -1;
        }
        fread(&size, sizeof(unsigned int), 1, in);
        arbore = getArbComprimat(in, size);
        task3(out, arbore, size);
    }
    /* free tree and close input and output files */
    freeArb(arbore);
    fclose(in);
    fclose(out);
    return 0;
}
