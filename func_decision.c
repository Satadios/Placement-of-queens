#include <stdio.h>
#include "func_decision.h"

// Общие данные для всех уровней рекурсии (static: видны только в этом файле)
static int S[MAX_K];          // занятые столбцы
static int R[2 * MAX_K - 1];  // занятые диагонали "\" (строка - столбец)
static int L[2 * MAX_K - 1];  // занятые диагонали "/" (строка + столбец)
static int Q[MAX_K];          // Q[j] - столбец ферзя в строке j
static long long count;       // число найденных расстановок

// Ставит ферзя в строку j на доске n x n
static void Queen(int j, int n) {
    for (int i = 0; i < n; i++) {
        int r = j - i + n - 1;   // сдвиг на n-1, чтобы индекс не был отрицательным
        int l = j + i;

        if (!S[i] && !R[r] && !L[l]) {
            S[i] = R[r] = L[l] = 1;       // занимаем
            Q[j] = i;

            if (j == n - 1) {             // заполнена последняя строка
                count++;
            } else {
                Queen(j + 1, n);          // переходим к следующей строке
            }

            S[i] = R[r] = L[l] = 0;       // возврат: освобождаем
        }
    }
}

long long MethodBones(int n) {
    // S, R, L обнулены при запуске и очищаются при возврате,
    // поэтому заново нужно обнулить только счётчик
    count = 0;
    Queen(0, n);
    return count;
}

// ---------- Метод 1: перебор "в лоб" с матрицей ----------

static int A[MAX_K][MAX_K];   // доска: 1 - ферзь, 0 - пусто

// Есть ли ферзь выше клетки (r, c): в столбце и на двух диагоналях
static int Attacked(int r, int c, int n) {
    for (int d = 1; d <= r; d++) {
        if (A[r - d][c]) return 1;
        if (c - d >= 0 && A[r - d][c - d]) return 1;
        if (c + d < n && A[r - d][c + d]) return 1;
    }
    return 0;
}

// Проверяет полностью заполненную доску
static int BoardOk(int n) {
    for (int r = 0; r < n; r++)
        for (int c = 0; c < n; c++)
            if (A[r][c] && Attacked(r, c, n)) return 0;
    return 1;
}


// Перебирает все положения ферзя в строке r без каких-либо отсечений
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