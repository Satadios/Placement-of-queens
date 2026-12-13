#include <stdio.h>
#include "func_decision.h"



int main(void) {
    int k;

    printf("Введите K (1..%d): ", MAX_K);
    if (scanf("%d", &k) != 1 || k < 1 || k > MAX_K) {
        printf("input error\n");
        return 1;
    }

    long long count = MethodBones(k);
    printf("Всего расстановок: %lld\n", count);
    return 0;
}
