#include <stdio.h>
#include "func_decision.h"



int main(void) {
    int k;

    printf("Введите K (1..%d): ", MAX_K);
    if (scanf("%d", &k) != 1 || k < 1 || k > MAX_K) {
        printf("input error\n");
        return 1;
    }

    printf("\nМетод 1 (матрица):\n");
    long long countMatrix = MethodMatrix(k);
    printf("Всего расстановок: %lld\n", countMatrix);

    printf("\nМетод 2 (Костюк):\n");
    long long countBones = MethodBones(k);
    printf("Всего расстановок: %lld\n", countBones);
    return 0;
}