#define _CRT_SECURE_NO_WARNINGS
#include "calculations.h"
#include <stdio.h>
#include <stdlib.h>
int run_menu(char* fname) {
    system("chcp 1251");
    int choice;
    int scanned;
    Settings settings;

    settings.q0 = 50.0;
    settings.x_min = 0.0;
    settings.x_max = 100.0;

    do {
        puts("\nМониторинг нагрузки шпинделя металлорежущего станка");
        puts("Выберите действие:");
        puts(" 1 - ввод данных из стандартного потока;");
        puts(" 2 - обработка файла data.txt;");
        puts(" 3 - ввести имя своего файла;");
        puts(" 4 - настройка базового значения Q0;");
        puts(" 5 - настройка допустимого диапазона X;");
        puts(" 6 - просмотр текущих настроек;");
        puts(" 0 - выход.");
        printf("\nВаш выбор: ");

        scanned = scanf("%d", &choice);
        if (scanned != 1) {
            puts("Ошибка: введите номер пункта меню.");
            continue;
        }
        if (choice < 0 || choice > 6) {
            puts("Действия нет в списке!");
            continue;
        }

        switch (choice) {
        case 0:
            puts("Завершение программы.");
            break;

        case 1:
            puts("\nВведите значения X (для завершения введите q):");
            process_stream(stdin, settings, 1);
            puts("\nВвод завершён.");
            break;

        case 2:
            process_file(fname, settings);
            break;

        case 3:
            printf("Введите имя файла: ");
            if (scanf("%255s", fname) == 1)
                process_file(fname, settings);
            else {
                puts("Ошибка ввода имени файла!");
            }
            break;

        case 4: {
            double new_q0;

            printf("\nТекущее базовое значение Q0: %.2lf", settings.q0);
            printf("\nВведите новое значение Q0: ");

            if (scanf("%lf", &new_q0) != 1) {
                puts("Ошибка: необходимо ввести число!");
                break;
            }

            settings.q0 = new_q0;
            puts("\nБазовое значение Q0 обновлено.");
            break;
        }

        case 5: {
            double new_x_min, new_x_max;

            printf("\nТекущая минимальная граница X: %.2lf", settings.x_min);
            printf("\nВведите новую минимальную границу X: ");

            if (scanf("%lf", &new_x_min) != 1) {
                puts("Ошибка: необходимо ввести число!");
                break;
            }

            printf("\nТекущая максимальная граница X: %.2lf", settings.x_max);
            printf("\nВведите новую максимальную границу X: ");

            if (scanf("%lf", &new_x_max) != 1) {
                puts("Ошибка: необходимо ввести число!");
                break;
            }

            if (new_x_min < 0 || new_x_max > 100 || new_x_max <= new_x_min) {
                puts("Ошибка: должно быть 0 <= Xmin < Xmax <= 100.");
                break;
            }

            settings.x_min = new_x_min;
            settings.x_max = new_x_max;

            puts("\nДопустимый диапазон X обновлён.");
            break;
        }

        case 6:
            puts("\nТекущие настройки программы:");
            printf("Базовое значение Q0: %.2lf\n", settings.q0);
            printf("Минимальное значение X: %.2lf\n", settings.x_min);
            printf("Максимальное значение X: %.2lf\n", settings.x_max);
            break;
        }
    } while (choice != 0);

    return 0;
}

void print_result(int index, double x, double q, MeasurementState state) {
    if (state == NORMAL)
        printf("\n№ %d: X = %.2lf, Q = %.2lf, НОРМА", index, x, q);
    else
        printf("\n№ %d: X = %.2lf, Q = %.2lf, ТРЕВОГА", index, x, q);
}
