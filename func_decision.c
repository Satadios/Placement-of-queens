#include <stdio.h>
#include "func_decision.h"

static int S[MAX_K];
static int R[2 * MAX_K - 1];
static int L[2 * MAX_K - 1];
static int Q[MAX_K];
static long long count;

static void Queen(int j, int n) {
    for (int i = 0; i < n; i++) {
        int r = j - i + n - 1;
        int l = j + i;

        if (!S[i] && !R[r] && !L[l]) {
            S[i] = R[r] = L[l] = 1;
            Q[j] = i;

            if (j == n - 1) {
                count++;
            } else {
                Queen(j + 1, n);
            }

            S[i] = R[r] = L[l] = 0;
        }
    }
}

long long MethodBones(int n) {
    count = 0;
    Queen(0, n);
    return count;
}

static int A[MAX_K][MAX_K];

static int Attacked(int r, int c, int n) {
    for (int d = 1; d <= r; d++) {
        if (A[r - d][c]) return 1;
        if (c - d >= 0 && A[r - d][c - d]) return 1;
        if (c + d < n && A[r - d][c + d]) return 1;
    }
    return 0;
}

static int BoardOk(int n) {
    for (int r = 0; r < n; r++)
        for (int c = 0; c < n; c++)
            if (A[r][c] && Attacked(r, c, n)) return 0;
    return 1;
}

static void Place(int r, int n) {
    for (int c = 0; c < n; c++) {
        A[r][c] = 1;

        if (r < n - 1) {
            Place(r + 1, n);
        } else if (BoardOk(n)) {
            count++;
        }

        A[r][c] = 0;
    }
}

long long MethodMatrix(int n) {
    count = 0;
    Place(0, n);
    return count;
}