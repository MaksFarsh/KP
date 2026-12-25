#include "calculations.h"
#include "menu.h"
#include <stdio.h>
#include <math.h>

// Открывает файл с данными и передаёт его на обработку.
int process_file(const char* fname, Settings settings) {
    FILE* fp = fopen(fname, "rt");

    if (fp == NULL) {
        puts("\nФайл не удалось открыть");
        return 1;
    }

    int result = process_stream(fp, settings, 0);

    fclose(fp);
    return result;
}

int process_stream(FILE* fp, Settings settings, int stop_on_zero) {
    double x, q;
    double prev_q = 0;
    double sum = 0, max = 0, min = 0, dif;
    int count = 0;
    int invalid_count = 0;
    int has_prev = 0;
    int has_diff = 0;
    int result;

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

        q = calculate_q(x);

        MeasurementState state = check_state(q, settings);
        print_result(x, q, state);

        if (has_prev) {
            dif = fabs(q - prev_q);
            sum += dif;

            if (!has_diff) {
                max = dif;
                min = dif;
                has_diff = 1;
            }
            else {
                if (dif > max)
                    max = dif;

                if (dif < min)
                    min = dif;
            }
        }

        prev_q = q;
        has_prev = 1;
        count++;
    }

    if (ferror(fp)) {
        puts("\nОшибка при чтении потока данных!");
        return 1;
    }

    if (count == 0) {
        puts("\nПоток не содержит корректных данных!");
    }
    else {
        printf("\nКоличество корректных измерений: %d", count);
        printf("\nКоличество некорректных записей: %d", invalid_count);
    }

    if (has_diff) {
        printf("\nСредний абсолютный прирост: %.2lf", sum / (count - 1));
        printf("\nМаксимальный прирост: %.2lf", max);
        printf("\nМинимальный прирост: %.2lf\n", min);
    }

    return 0;
}