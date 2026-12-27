#include <stdio.h>
#include "func_decision.h"

#include <stdlib.h>


long long Queen(int row, int n, int used_col[], int RIGHT_diagonal[], int LEFT_diagonal[]) {
    long long count = 0;
    for (int col = 0; col < n; col++) {
        int r = row - col + n - 1;
        int l = row + col;

        if (!used_col[col] && !RIGHT_diagonal[r] && !LEFT_diagonal[l]) {
            used_col[col] = RIGHT_diagonal[r] = LEFT_diagonal[l] = 1;

            if (row == n - 1) {
                count++;
            } else {
                count += Queen(row + 1, n,used_col, RIGHT_diagonal, LEFT_diagonal);
            }

            used_col[col] = RIGHT_diagonal[r] = LEFT_diagonal[l] = 0;
        }
    }
    return count;
}

long long MethodBones(int n) {
    int *S = calloc(n, sizeof(int));
    int *RIGHT_diagonal = calloc(2 * (size_t)n - 1 , sizeof(int));
    int *LEFT_diagonal = calloc(2 * (size_t)n - 1, sizeof(int));
    long long result = -1;

    if (S && RIGHT_diagonal && LEFT_diagonal)
        result = Queen(0, n, S, RIGHT_diagonal, LEFT_diagonal);

    free(S);
    free(RIGHT_diagonal);
    free(LEFT_diagonal);
    return result;
}



static void swapRows(int **S1, int first_stroke, int second_stroke) {
    int *t = S1[first_stroke];
    S1[first_stroke] = S1[second_stroke];
    S1[second_stroke] = t;

}

static int safe(int **S1, int row_check, int n) {
    int c = 0;
    while (!S1[row_check][c]) c++;

    for (int d = 1; d <= row_check; d++) {
        if (c - d >= 0 && S1[row_check - d][c - d]) return 0;
        if (c + d < n && S1[row_check - d][c + d]) return 0;
    }
    return 1;
}

static long long matrix(int **S1, int fill_row, int n) {
    if (fill_row == n) return 1;

    long long count = 0;

    for (int i = fill_row; i < n; i++) {
        swapRows(S1, fill_row, i);
        if (safe(S1, fill_row, n))
            count += matrix(S1, fill_row + 1, n);
        swapRows(S1, fill_row, i);
    }
    return count;
}

long long MethodMatrix(int n) {
    int **S1 = calloc(n, sizeof(int *));
    if (!S1) return -1;

    long long result = -1;
    int i;
    for (i = 0; i < n; i++) {
        S1[i] = calloc(n, sizeof(int));
        if (!S1[i]) break;
        S1[i][i] = 1;
    }
    if (i == n)
        result = matrix(S1, 0, n);

    for (i = 0; i < n; i++)
        free(S1[i]);
    free(S1);
    return result;
}