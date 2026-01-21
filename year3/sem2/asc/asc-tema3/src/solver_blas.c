/*
 * Tema 2 ASC
 * 2024 Spring
 */
#include "utils.h"
#include "cblas.h"

/* 
 * Add your BLAS implementation here
 */
double* my_solver(int N, double *A, double *B, double *x) {
    double *C = (double*) malloc(N * N * sizeof(double));
    double *D = (double*) malloc(N * N * sizeof(double));
    double *y = (double*) malloc(N * sizeof(double));
    if (!C || !D || !y) { 
        return NULL;
    }

    // C = B * A_t
    cblas_dgemm(
      CblasRowMajor,      // row‑major storage
      CblasNoTrans,       // B not transposed
      CblasTrans,         // A transposed
      N, N, N,            // dimensions M, N, K
      1.0,                // alpha
      B, N,               // B, leading dim = N
      A, N,               // A, leading dim = N
      0.0,                // beta
      C, N                // C, leading dim = N
    );                    // C = 1*B*A_transposed + 0*C

    // D = C_t * A
    cblas_dgemm(
      CblasRowMajor,
      CblasTrans,
      CblasNoTrans,
      N, N, N,
      1.0,
      C, N,
      A, N,
      0.0,
      D, N
    );

    for (int i = 0; i < N; i++) {
		// y = C_t * x;
        cblas_dgemv(
          CblasRowMajor,
          CblasTrans,
          N, N,
          1.0,
          C, N,
          x, 1,
          0.0,
          y, 1
        );

        // x = C * y
        cblas_dgemv(
          CblasRowMajor,
          CblasNoTrans,
          N, N,
          1.0,
          C, N,
          y, 1,
          0.0,
          x, 1
        );
    }

    // y = D * x
    cblas_dgemv(
      CblasRowMajor,
      CblasNoTrans,
      N, N,
      1.0,
      D, N,
      x, 1,
      0.0,
      y, 1
    );

    free(C);
    free(D);
    return y;
}
