#include "calculations.h"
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

// Последовательно обрабатывает значения X из потока и рассчитывает статистику.
int process_stream(FILE* fp, Settings settings, int stop_on_zero) {
    double x, q;
    double prev_q = 0;
    double sum = 0, max = 0, min = 0, dif;
    int count = 0;
    int invalid_count = 0;
    int has_prev = 0;
    int result;
    int ch;
    int valid_line;

    while ((result = fscanf(fp, "%lf", &x)) != EOF) {

        if (result == 1 && stop_on_zero && x == 0) {
            break;
        }

        valid_line = (result == 1);

        while ((ch = fgetc(fp)) != '\n' && ch != EOF) {
            if (ch != ' ' && ch != '\t' && ch != '\r')
                valid_line = 0;
        }

        if (!valid_line) {
            puts("\nНекорректная запись — пропуск.");
            invalid_count++;
            continue;
        }

        if (x < settings.x_min || x > settings.x_max) {
            printf("\nX = %.2lf не лежит в диапазоне [%.2lf; %.2lf]",
                x, settings.x_min, settings.x_max);
            invalid_count++;
            continue;
        }

        q = calculate_q(x);

        print_result(x, q, settings);

        if (has_prev) {
            dif = fabs(q - prev_q);
            sum += dif;

            if (count == 1 || dif > max)
                max = dif;

            if (count == 1 || dif < min)
                min = dif;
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

    if (count > 1) {
        printf("\nСредний абсолютный прирост: %.2lf", sum / (count - 1));
        printf("\nМаксимальный прирост: %.2lf", max);
        printf("\nМинимальный прирост: %.2lf\n", min);
    }

    return 0;
}