#include <stdio.h>
#include "func_decision.h"



int main(void) {
    int k;

    printf("Input K (1..%d): ", MAX_K);
    if (scanf("%d", &k) != 1 || k < 1 || k > MAX_K) {
        printf("input error\n");
        return 1;
    }

    printf("\nMethod 1:\n");
    long long countBones = MethodBones(k);
    printf("All constellations: %lld\n", countBones);

    printf("\nMethod 2:\n");
    long long countMatrix = MethodMatrix(k);
    printf("All constellations: %lld\n", countMatrix);

    return 0;
}