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
                printf("%6lld:", count);
                for (int c = 0; c < n; c++)
                    printf(" %2d", Q[c] + 1);
                printf("\n");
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

void MethodMatrix(int countQuens) {

}