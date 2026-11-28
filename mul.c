/*
 * mul.c - Matrix multiply C = A * B
 */
#include <stdio.h>
#include "cachelab.h"

int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);

void mul_submit(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k;
    int i1, j1, k1;
    
    // 1. 必须先把 C 清零
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            C[i][j] = 0;
        }
    }

    // 2. 使用 8x8 分块 + i-k-j 循环重排（已确认得分 18.8）
    for (i = 0; i < N; i += 8) {
        for (k = 0; k < M; k += 8) {
            for (j = 0; j < N; j += 8) {
                for (i1 = i; i1 < i + 8 && i1 < N; i1++) {
                    for (k1 = k; k1 < k + 8 && k1 < M; k1++) {
                        int a = A[i1][k1]; 
                        for (j1 = j; j1 < j + 8 && j1 < N; j1++) {
                            C[i1][j1] += a * B[k1][j1];
                        }
                    }
                }
            }
        }
    }
}

// 以下是模板自带的代码，原样保留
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

void registerFunctions()
{
    registerMulFunction(mul_submit, "Multiply submission");
    registerMulFunction(mul, mul_desc);
}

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
