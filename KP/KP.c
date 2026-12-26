#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include "calculations.h"

int main(void) {
    char name[256] = "data.txt";
    setlocale(LC_CTYPE, "RUS");

    return run_menu(name);
}
