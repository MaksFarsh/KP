#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "calculations.h"
#define N 40

int process_file(char* fname);
int interface(char* fname, int size);

int main() {
	setlocale(LC_ALL, "RUS");
	char name[256] = "data.txt";
	interface(name, 256);
}
int interface(char* fname, int size) {
	int choice;
	double x;
	do {
		puts("\nМониторинг реактора: электропроводность смеси");	
		puts("Выберите действие: \n 1 - ручной ввод значений для рассчёта; \n 2 - использование файла для рассчёта; \n 3 - ввести имя своего файла; \n 0 - Выход.");
		printf("\nВаш выбор: ");
		if (scanf("%d", &choice) != 1) {
			puts("Ошибка: введите номер пункта меню.");
			int ch;
			while ((ch = getchar()) != '\n' && ch != EOF);
			continue;
		}
		if (choice < 0 || choice > 3) {
			puts("Действия нет в списке!");
			continue;
		}
		switch (choice) {
		case 0:
			puts("Завершение программы.");
			break;

		case 1:
			do {
				puts("\nВведите x(для выхода введите 0): ");
				if (scanf("%lf", &x) != 1) {
					puts("Ошибка: необходимо ввести число!");

					int ch;
					while ((ch = getchar()) != '\n' && ch != EOF);

					continue;
				}
				if (x == 0)
					break;
				if (x < 2.0 || x > 20.0) {
					puts("Недопустимое значение x!");
					continue;
				}
				if (control_Q(Q(x)) == 0)
					printf("\nX: %.2lf, Q: %.2lf, НОРМА!", x, Q(x));
				if (control_Q(Q(x)) == 1)
					printf("\nX: %.2lf, Q: %.2lf, ТРЕВОГА!", x, Q(x));

			} while (x != 0);
			break;
		case 2: 
			process_file(fname);
			break;
			
		case 3:
			printf("Введите имя файла: ");

			if (scanf("%255s", fname) == 1) {
				process_file(fname);
			}
			else {
				puts("Ошибка ввода имени файла!");
			}
			break;
		}
	} while (choice != 0);
	return 0;
}

int process_file(char* fname) {
	FILE* fp;
	char line[100];
	char* end;
	double x;
	double* q = calloc(N, sizeof(double));
	int count = 0;
	double sum = 0, max = -1000, min = 1000, dif;

	if ((fp = fopen(fname, "rt")) == NULL) {
		puts("\nФайл не удалось открыть");
		return 1;
	}

	if (q == NULL) {
		puts("Ошибка выделения памяти!");
		fclose(fp);
		return 1;
	}

	while (fgets(line, sizeof(line), fp) != NULL) {
		line[strcspn(line, "\n")] = '\0';
		x = strtod(line, &end);
		if (end == line) {
			puts("\nНекорректная строка в файле — пропуск.");
			continue;
		}

		while (*end == ' ' || *end == '\t')
			end++;

		if (*end != '\0') {
			puts("\nНекорректная строка в файле — пропуск.");
			continue;
		}

		if (x < 2 || x > 20) {
			printf("\nX = %.2lf не лежит в диапазоне [2;20]", x);
			continue;
		}

		if (count >= 40)
			break;
		q[count] = Q(x);
		count++;

		if (control_Q(q[count - 1]) == 0)
			printf("\nX: %.2lf, Q: %.2lf, НОРМА!", x, q[count - 1]);

		if (control_Q(q[count - 1]) == 1)
			printf("\nX: %.2lf, Q: %.2lf, ТРЕВОГА!", x, q[count - 1]);
	}

	if (count == 0) {
		puts("\nФайл не содержит корректных данных!");
	}
	if (count > 1) {
		min = fabs(q[1] - q[0]);
		max = min;

		for (int i = 1; i < count; i++) {
			dif = fabs(q[i] - q[i - 1]);

			sum += dif;

			if (dif > max)
				max = dif;

			if (dif < min)
				min = dif;
		}

		printf("\nСредний абсолютный прирост: %.2lf", sum / (count - 1));
		printf("\nМаксимальный прирост: %.2lf", max);
		printf("\nМинимальный прирост: %.2lf\n", min);
	}

	free(q);
	fclose(fp);
	return 0;
}