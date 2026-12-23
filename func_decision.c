#include <stdio.h>
#include "func_decision.h"

#include <stdlib.h>


long long Queen(int stroke, int size_table, int S[], int RIGHT_diagonal[], int LEFT_diagonal[]) {
    long long count = 0;
    for (int bars = 0; bars < size_table; bars++) {
        int r = stroke - bars + size_table - 1;
        int l = stroke + bars;

        if (!S[bars] && !RIGHT_diagonal[r] && !LEFT_diagonal[l]) {
            S[bars] = RIGHT_diagonal[r] = LEFT_diagonal[l] = 1;

            if (stroke == size_table - 1) {
                count++;
            } else {
                count += Queen(stroke + 1, size_table,S, RIGHT_diagonal, LEFT_diagonal);
            }

            S[bars] = RIGHT_diagonal[r] = LEFT_diagonal[l] = 0;
        }
    }
    return count;
}

long long MethodBones(int n) {
    int *S = calloc(n, sizeof(int));
    int *RIGHT_diagonal = calloc(2 * (size_t)n - 1, sizeof(int));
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

static int safe(int **S1, int stroke_check, int size_table) {
    int c = 0;
    while (!S1[stroke_check][c]) c++;

    for (int d = 1; d <= stroke_check; d++) {
        if (c - d >= 0 && S1[stroke_check - d][c - d]) return 0;
        if (c + d < size_table && S1[stroke_check - d][c + d]) return 0;
    }
    return 1;
}

static long long matrix(int **S1, int fill_stroke, int size_table) {
    if (fill_stroke == size_table) return 1;

    long long count = 0;

    for (int i = fill_stroke; i < size_table; i++) {
        swapRows(S1, fill_stroke, i);
        if (safe(S1, fill_stroke, size_table))
            count += matrix(S1, fill_stroke + 1, size_table);
        swapRows(S1, fill_stroke, i);
    }
    return count;
}

long long MethodMatrix(int size_count) {
    int **S1 = calloc(size_count, sizeof(int *));
    if (!S1) return -1;

    long long result = -1;
    int i;
    for (i = 0; i < size_count; i++) {
        S1[i] = calloc(size_count, sizeof(int));
        if (!S1[i]) break;
        S1[i][i] = 1;
    }
    if (i == size_count)
        result = matrix(S1, 0, size_count);

    for (i = 0; i < size_count; i++)
        free(S1[i]);
    free(S1);
    return result;
}