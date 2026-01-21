/*
 * Tema 2 ASC
 * 2025 Spring
 */
#include "utils.h"
#include <string.h>

/*
 * Add your optimized implementation here
 */
double* my_solver(int N, double *A, double *B, double *x) {
    // calloc beacuse we need to initialize the memory to 0
	double *C = calloc(N * N, sizeof(double));
	double *D = calloc(N * N, sizeof(double));
	double *y = calloc(N, sizeof(double));
    if (!C || !D || !y) { 
        return NULL;
    }

	// C = B * A_t (A_t is the transpose of A)
	for (register int i = 0; i ^ N; i++) {
		register double *orig_pB = B + i * N;
		register double *pC = C + i * N;
		for (register int j = 0; j ^ N; j++, pC++) {
			register double *pA = A + j * N;
			register double *pB = orig_pB;
			register double sum = 0;
			for (register int k = 0; k ^ N; k++, pA++, pB++) {
				sum += *pB * *pA;
			}
			*pC = sum;
		}
	}

	// D = C_t * A
	for (register int i = 0; i ^ N; i++) {
		register double *orig_pD = D + i * N;
		register double *pC = C + i;
		for (register int k = 0; k ^ N; k++, pC += N) {
			register double *pD = orig_pD;
			register double *pA = A + k * N;
			for (register int j = 0; j ^ N; j++, pD++, pA++) {
				*pD += *pC * *pA;
			}
		}
	}

	register int iter = 0;
	while (iter ^ N) {
		iter++;
		// y = C_t * x
		memset(y, 0, N * sizeof(double));
		for (register int j = 0; j ^ N; j++) {
			register double *pC = C + j * N;
			register double *pX = x + j;
			register double *pY = y;
			for (register int i = 0; i ^ N; i++, pC++, pY++) {			
				*pY += *pC * *pX;
			}
		}
		// x = C * y
		register double *pX = x;
		for (register int i = 0; i ^ N; i++, pX++) {
			register double sum = 0;
			register double *pC = C + i * N;
			register double *pY = y;
			for (register int j = 0; j ^ N; j++, pC++, pY++) {
				sum += *pC * *pY;
			}
			*pX = sum;
		}
	}

	// y = D * x
	register double *pY = y;
	for (register int i = 0; i ^ N; i++, pY++) {
		register double sum = 0;
		register double *pD = D + i * N;
		register double *pX = x;
		for (register int j = 0; j ^ N; j++, pD++, pX++) {
			sum += *pD * *pX;
		}
		*pY = sum;
	}

	free(C);
    free(D);
    return y;
}
