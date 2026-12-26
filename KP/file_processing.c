#define _CRT_SECURE_NO_WARNINGS
#include "calculations.h"
#include "statistics.h"
#include <stdio.h>
#include <stdlib.h>

int process_file(const char* fname, Settings settings) {
    FILE* fp = fopen(fname, "rt");
    int result;

    if (fp == NULL) {
        puts("\nФайл не удалось открыть");
        return 1;
    }

    result = process_stream(fp, settings, 0);

    fclose(fp);
    return result;
}

int process_stream(FILE* fp, Settings settings, int interactive) {
    double x, q;
    int result, ch, valid_line;
    int index = 0;
    int good = 0;
    int bad = 0;
    MeasurementState state;
    ControlState ctrl;
    QArray qarr;
    Statistics st;

    control_init(&ctrl);
    qarray_init(&qarr);

    while ((result = fscanf(fp, "%lf", &x)) != EOF) {
        if (result == 0) {
            int first = fgetc(fp);
            int quit = (interactive && (first == 'q' || first == 'Q'));

            while ((ch = fgetc(fp)) != '\n' && ch != EOF) {
            }

            if (quit)
                break;

            puts("\nНекорректная запись — пропуск.");
            bad++;
            continue;
        }

        valid_line = 1;
        while ((ch = fgetc(fp)) != '\n' && ch != EOF) {
            if (ch != ' ' && ch != '\t' && ch != '\r')
                valid_line = 0;
        }

        if (!valid_line) {
            puts("\nНекорректная запись — пропуск.");
            bad++;
            continue;
        }

        if (x < settings.x_min || x > settings.x_max) {
            printf("\nX = %.2lf вне диапазона [%.2lf; %.2lf] — пропуск.",
                   x, settings.x_min, settings.x_max);
            bad++;
            continue;
        }

        q = calculate_q(x);

        if (qarray_push(&qarr, q) != 0) {
            puts("\nОшибка выделения памяти для статистики!");
            qarray_free(&qarr);
            return 1;
        }

        good++;
        index++;

        state = control_update(&ctrl, q, settings, index);
        print_result(index, x, q, state);

        if (state == ALARM && ctrl.found_index == index) {
            printf("\n    Найдена первая последовательность из трёх возрастающих значений Q выше Q0:"
                   "\n    измерения № %d, № %d, № %d.", index - 2, index - 1, index);
        }
    }

    if (ferror(fp)) {
        puts("\nОшибка при чтении потока данных!");
        qarray_free(&qarr);
        return 1;
    }

    if (good == 0) {
        puts("\nПоток не содержит корректных данных!");
    } else {
        printf("\nКоличество корректных измерений: %d", good);
        printf("\nКоличество некорректных записей: %d", bad);
    }

    if (ctrl.found)
        printf("\nПервая последовательность из трёх возрастающих значений Q выше Q0: измерения № %d-%d.",
               ctrl.found_index - 2, ctrl.found_index);
    else if (good > 0)
        puts("\nПоследовательность из трёх возрастающих значений Q выше Q0 не найдена.");

    if (good > 0) {
        if (statistics_calc(qarr.data, qarr.count, &st) == 0)
            statistics_print(&st);
        else
            puts("\nНе удалось рассчитать статистику!");
    }

    qarray_free(&qarr);
    return 0;
}
