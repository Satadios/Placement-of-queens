#include <stdio.h>
#include "func_decision.h"

#include <stdlib.h>

static int S[MAX_K];
static int RIGHT_diagonal[2 * MAX_K - 1];
static int LEFT_diagonal[2 * MAX_K - 1];
static int Pos_Queen[MAX_K];
static long long count;

static void Queen(int j, int n) {
    for (int i = 0; i < n; i++) {
        int r = j - i + n - 1;
        int l = j + i;

        if (!S[i] && !RIGHT_diagonal[r] && !LEFT_diagonal[l]) {
            S[i] = RIGHT_diagonal[r] = LEFT_diagonal[l] = 1;
            Pos_Queen[j] = i;

            if (j == n - 1) {
                count++;
            } else {
                Queen(j + 1, n);
            }

            S[i] = RIGHT_diagonal[r] = LEFT_diagonal[l] = 0;
        }
    }
}

long long MethodBones(int n) {
    count = 0;
    Queen(0, n);
    return count;
}

static int S1[MAX_K][MAX_K];   // было matrix[MAX_K][MAX_K]

void matrix(int r, int K) {
    if (r == K) { count++; return; }
    for (int c = 0; c < K; c++) {
        int ok = 1;
        for (int i = 0; i < r; i++)
            for (int j = 0; j < K; j++)
                if (S1[i][j] && (j == c || abs(i - r) == abs(j - c))) ok = 0;
        if (ok) {
            S1[r][c] = 1;
            matrix(r + 1, K);   // добавлен K
            S1[r][c] = 0;
        }
    }
}

long long MethodMatrix(int n) {
    count = 0;
    matrix(0, n);               // начинаем с нулевой строки, размер доски n
    return count;
}