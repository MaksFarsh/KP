#include "calculations.h"
#include "menu.h"
#include <stdio.h>
#include <math.h>

// Открывает файл с данными и передаёт его на обработку.
int process_file(const char* fname, Settings settings, double* q_values, int capacity, int* out_n) {
    FILE* fp = fopen(fname, "rt");

    if (fp == NULL) {
        puts("\nФайл не удалось открыть");
        return 1;
    }

    int result = process_stream(fp, settings, 0, q_values, capacity, out_n);

    fclose(fp);
    return result;
}

// Последовательно обрабатывает значения X и сохраняет рассчитанные Q в массив.
int process_stream(FILE* fp, Settings settings, int stop_on_zero,
    double* q_values, int capacity, int* out_n) {

    double x, q;
    int invalid_count = 0;
    int result;

    if (fp == NULL || q_values == NULL || out_n == NULL || capacity <= 0) {
        puts("\nОшибка: некорректные параметры обработки.");
        return 1;
    }

    *out_n = 0;

    while ((result = fscanf(fp, "%lf", &x)) != EOF) {
        if (result != 1) {
            puts("\nНекорректная запись. Обработка остановлена.");
            invalid_count++;
            break;
        }

        if (stop_on_zero && x == 0) {
            break;
        }

        if (x < settings.x_min || x > settings.x_max) {
            printf("\nX = %.2lf не лежит в диапазоне [%.2lf; %.2lf]",
                x, settings.x_min, settings.x_max);
            invalid_count++;
            continue;
        }

        if (*out_n >= capacity) {
            puts("\nПереполнение массива! Дальнейшая обработка остановлена.");
            break;
        }

        q = calculate_q(x);

        MeasurementState state = check_state(q, settings);
        print_result(x, q, state);

        q_values[*out_n] = q;
        (*out_n)++;
    }

    if (ferror(fp)) {
        puts("\nОшибка при чтении потока данных!");
        return 1;
    }

    if (*out_n == 0) {
        puts("\nПоток не содержит корректных данных!");
    }
    else {
        printf("\nКоличество корректных измерений: %d", *out_n);
        printf("\nКоличество некорректных записей: %d\n", invalid_count);
    }

    return 0;
}