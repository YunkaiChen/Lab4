/*
 * mul.c - Matrix multiply C = A * B
 *
 * Each multiply function must have a prototype of the form:
 * void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);
 *
 * A multiply function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */
#include <stdio.h>
#include "cachelab.h"

int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);

/*
 * mul_submit - This is the solution multiply function that you will be
 *     graded on for Part C of the assignment. Do not change the
 *     description string "Multiply submission", as the driver searches
 *     for that string to identify the multiply function to be graded.
 *     C starts out holding garbage, so every element of C must be written.
 */
char mul_submit_desc[] = "Multiply submission";
void mul_submit(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, ii, kk;
    int b0, b1, b2, b3, b4, b5, b6, b7;
    for (i = 0; i < N; i += 8) {
        for (j = 0; j < N; j += 8) {
            for (ii = i; ii < i + 8 && ii < N; ii++)
                for (kk = j; kk < j + 8 && kk < N; kk++)
                    C[ii][kk] = 0;

            for (k = 0; k < M; k += 8) {
                for (kk = k; kk < k + 8 && kk < M; kk++) {
                    b0 = B[kk][j + 0];
                    b1 = B[kk][j + 1];
                    b2 = B[kk][j + 2];
                    b3 = B[kk][j + 3];
                    b4 = B[kk][j + 4];
                    b5 = B[kk][j + 5];
                    b6 = B[kk][j + 6];
                    b7 = B[kk][j + 7];
                    for (ii = i; ii < i + 8 && ii < N; ii++) {
                        int a = A[ii][kk];
                        C[ii][j + 0] += a * b0;
                        C[ii][j + 1] += a * b1;
                        C[ii][j + 2] += a * b2;
                        C[ii][j + 3] += a * b3;
                        C[ii][j + 4] += a * b4;
                        C[ii][j + 5] += a * b5;
                        C[ii][j + 6] += a * b6;
                        C[ii][j + 7] += a * b7;
                    }
                }
            }
        }
    }
}

/*
 * mul - A simple baseline multiply function, not optimized for the cache.
 */
char mul_desc[] = "Simple i-j-k multiply";
void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            tmp = 0;
            for (k = 0; k < M; k++)
                tmp += A[i][k] * B[k][j];
            C[i][j] = tmp;
        }
    }
}

/*
 * registerFunctions - This function registers your multiply functions
 *     with the driver. At runtime, the driver will evaluate each of the
 *     registered functions and summarize their performance. This is a
 *     handy way to experiment with different multiply strategies.
 */
void registerFunctions()
{
    /* Register your solution function */
    registerMulFunction(mul_submit, mul_submit_desc);

    /* Register any additional multiply functions */
    registerMulFunction(mul, mul_desc);
}

/*
 * is_mul - This helper function checks if C is the product of A and B.
 *     You can check the correctness of your multiply by calling it
 *     before returning from the multiply function.
 */
int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, num;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            num = 0;
            for (k = 0; k < M; k++)
                num += A[i][k] * B[k][j];
            if (num != C[i][j])
                return 0;
        }
    }
    return 1;
}
