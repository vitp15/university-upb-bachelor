/*
 * Tema 2 ASC
 * 2025 Spring
 */
#include "utils.h"

/*
 * Add your unoptimized implementation here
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
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++) {
			for (int k = 0; k < N; k++) {
				C[i * N + j] += B[i * N + k] * A[j * N + k];
			}
		}
	}

	// D = C_t * A
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++) {
			for (int k = 0; k < N; k++) {
				D[i * N + j] += C[k * N + i] * A[k * N + j];
			}
		}
	}

	int iter = 0;
	while (iter < N) {
		iter++;
		// y = C_t * x
		for (int i = 0; i < N; i++) {
			y[i] = 0;
			for (int j = 0; j < N; j++) {
				y[i] += C[j * N + i] * x[j];
			}
		}
		// x = C * y
		for (int i = 0; i < N; i++) {
			x[i] = 0;
			for (int j = 0; j < N; j++) {
				x[i] += C[i * N + j] * y[j];
			}
		}
	}

	// y = D * x
	for (int i = 0; i < N; i++) {
		y[i] = 0;
		for (int j = 0; j < N; j++) {
			y[i] += D[i * N + j] * x[j];
		}
	}

	free(C);
    free(D);
    return y;
}
