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

// -1 Input error
// 0 Input error
// 1  maethod 1 1 method 2 1
// 10  method 1 724 method 2 724
// 12 method 1 14200 method 2 14200 ( задержка у обоих функций у второй больше)
// 101 Input error
