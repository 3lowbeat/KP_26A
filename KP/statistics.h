#ifndef STATISTICS_H
#define STATISTICS_H
#include <stdio.h>

/* Результаты статистической обработки ряда Q */
typedef struct {
    double mean;      /* среднее значение */
    double median;    /* медиана */
    int local_max;    /* количество локальных максимумов */
    int local_min;    /* количество локальных минимумов */
} Statistics;

/* Динамический массив значений Q */
typedef struct {
    double* data;     /* элементы */
    int count;        /* количество элементов */
    int capacity;     /* выделенная ёмкость */
} QArray;

/* Инициализирует пустой массив */
void qarray_init(QArray* qa);

/* Добавляет значение Q в массив (при необходимости расширяет память).
   Возвращает 0 при успехе, 1 при ошибке выделения памяти. */
int qarray_push(QArray* qa, double value);

/* Освобождает память массива */
void qarray_free(QArray* qa);

/* Вычисляет статистику по массиву Q:
   среднее, медиану, количество локальных максимумов и минимумов.
   Возвращает 0 при успехе, 1 при ошибке. */
int statistics_calc(const double* q, int n, Statistics* result);

/* Выводит статистику на экран */
void statistics_print(const Statistics* st);

#endif
