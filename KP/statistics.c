#define _CRT_SECURE_NO_WARNINGS
#pragma execution_character_set("utf-8")
#include "statistics.h"
#include <stdlib.h>
#include <string.h>

void qarray_init(QArray* qa) {
    qa->data = NULL;
    qa->count = 0;
    qa->capacity = 0;
}

int qarray_push(QArray* qa, double value) {
    if (qa->count == qa->capacity) {
        int new_cap = (qa->capacity == 0) ? 8 : qa->capacity * 2;
        double* tmp = (double*)realloc(qa->data, (size_t)new_cap * sizeof(double));

        if (tmp == NULL)
            return 1;

        qa->data = tmp;
        qa->capacity = new_cap;
    }

    qa->data[qa->count++] = value;
    return 0;
}

void qarray_free(QArray* qa) {
    free(qa->data);
    qa->data = NULL;
    qa->count = 0;
    qa->capacity = 0;
}

/* Сравнение двух double для qsort. */
static int cmp_double(const void* a, const void* b) {
    double x = *(const double*)a;
    double y = *(const double*)b;

    if (x < y)
        return -1;
    if (x > y)
        return 1;
    return 0;
}

int statistics_calc(const double* q, int n, Statistics* result) {
    int i;
    double sum = 0.0;
    double* sorted;

    if (q == NULL || n <= 0 || result == NULL)
        return 1;

    sorted = (double*)malloc((size_t)n * sizeof(double));
    if (sorted == NULL)
        return 1;

    memcpy(sorted, q, (size_t)n * sizeof(double));
    qsort(sorted, (size_t)n, sizeof(double), cmp_double);

    for (i = 0; i < n; i++)
        sum += q[i];

    result->mean = sum / n;

    if (n % 2 == 1)
        result->median = sorted[n / 2];
    else
        result->median = (sorted[n / 2 - 1] + sorted[n / 2]) / 2.0;

    result->local_max = 0;
    result->local_min = 0;

    for (i = 1; i + 1 < n; i++) {
        if (q[i - 1] < q[i] && q[i] > q[i + 1])
            result->local_max++;
        if (q[i - 1] > q[i] && q[i] < q[i + 1])
            result->local_min++;
    }

    free(sorted);
    return 0;
}

void statistics_print(const Statistics* st) {
    printf("\nСтатистика по корректным измерениям:");
    printf("\n  Среднее значение Q: %.2lf", st->mean);
    printf("\n  Медиана Q: %.2lf", st->median);
    printf("\n  Количество локальных максимумов: %d", st->local_max);
    printf("\n  Количество локальных минимумов: %d", st->local_min);
}
