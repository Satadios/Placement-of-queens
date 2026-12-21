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

static int S1[MAX_K][MAX_K];

static void swapRows(int a, int b, int K) {
    for (int j = 0; j < K; j++) {
        int t = S1[a][j];
        S1[a][j] = S1[b][j];
        S1[b][j] = t;
    }
}

static int safe(int r, int K) {
    int c = 0;
    while (!S1[r][c]) c++;

    for (int d = 1; d <= r; d++) {
        if (c - d >= 0 && S1[r - d][c - d]) return 0;
        if (c + d < K && S1[r - d][c + d]) return 0;
    }
    return 1;
}

void matrix(int r, int K) {
    if (r == K) { count++; return; }

    for (int i = r; i < K; i++) {
        swapRows(r, i, K);
        if (safe(r, K))
            matrix(r + 1, K);
        swapRows(r, i, K);
    }
}

long long MethodMatrix(int n) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            S1[i][j] = (i == j);

    count = 0;
    matrix(0, n);
    return count;
}