/* PLAMADEALA Vadim 314CB */
#include "functions.h"

#define ZERO 48
#define TEN 10

/* Check if pixels similarity in the block starting from x, y
with size "size" from matrix are <= than "prag" if yes return
avergae color of this block of pixels from matrix if no return NULL */
Pixel checkSimilarity(Pixel **matrix, int size, int x, int y, int prag) {
    Pixel pixel = NULL;
    unsigned long long r = 0;
    unsigned long long g = 0;
    unsigned long long b = 0;
    for (int i = x; i < x + size; i++) {
        for (int j = y; j < y + size; j++) {
            r += (unsigned long long) matrix[i][j]->R;
            g += (unsigned long long) matrix[i][j]->G;
            b += (unsigned long long) matrix[i][j]->B;
        }
    }
    r = (unsigned long long) floor((double) (r / (size * size)));
    g = (unsigned long long) floor((double) (g / (size * size)));
    b = (unsigned long long) floor((double) (b / (size * size)));
    unsigned long long similarity = 0;
    for (int i = x; i < x + size; i++) {
        for (int j = y; j < y + size; j++) {
            similarity += powTwo((r - (unsigned long long) matrix[i][j]->R));
            similarity += powTwo((g - (unsigned long long) matrix[i][j]->G));
            similarity += powTwo((b - (unsigned long long) matrix[i][j]->B));
        }
    }
    similarity = (unsigned long long) floor((double) (similarity /
                                                        (3 * size * size)));
    if (similarity > prag) {
        return NULL;
    }
    pixel = calloc(1, sizeof(*pixel));
    if (!pixel) {
        return NULL;
    }
    pixel->R = (unsigned char) r;
    pixel->G = (unsigned char) g;
    pixel->B = (unsigned char) b;
    return pixel;
}

/* Fill block starting with x, y positions from matrix
and size "size" with pixel "pixel" */
void fillMatrix(Pixel **matrix, Pixel pixel, int x, int y, int size) {
    for (int i = x; i < x + size; i++) {
        for (int j = y; j < y + size; j++) {
            matrix[i][j] = calloc(1, sizeof(*matrix[i][j]));
            matrix[i][j]->R = pixel->R;
            matrix[i][j]->G = pixel->G;
            matrix[i][j]->B = pixel->B;
        }
    }
}

/* Return x ^ 2 */
unsigned long long powTwo(unsigned long long x) {
    return x * x;
}

/* Return 10 ^ x */
int tenInPow(int x) {
    int rez = 1;
    for (int i = x; i > 0; i--) {
        rez *= TEN;
    }
    return rez;
}

/* Return int value that are same as string "number" */
int getNumberFromString(const char *number) {
    int nr = 0;
    int length = (int) strlen(number);
    for (int i = 0; i < length; i++) {
        nr += (number[i] - ZERO) * tenInPow(length - i - 1);
    }
    return nr;
}
