#include <stdio.h>
#include <locale.h>
#include <math.h>
#include "calculations.h"
#define _CRT_SECURE_NO_WARNINGS
#define Q0 50.0
#define N 3

double Q(double x);
double control_Q(double Q1, double Q2);
int interface(char* fname, int size);

int main() {
	setlocale(LC_ALL, "RUS");
	char name[10] = "data.txt";
	interface(name, 10);
}
int interface(char* fname, int size) {
	int choice;
	double x;
	FILE* fp;
	puts("Мониторинг реактора: электропроводность смеси");
	puts("Выберите действие: \n 1 - ручной ввод значений для рассчёта; \n 2 - использование файла для рассчёта.");
	scanf("%d", &choice);
	if ((fp = fopen(fname, "rt")) == NULL) {
		puts("Файл не удалось открыть");
		return 1;
	}

	switch (choice) {
	case 1:
		do {
			puts("\nВведите x(для выхода введите 0): ");
			getchar();
			scanf("%lf", &x);
			if (x < 2.0 || x > 20.0) {
				puts("Недопустимое значение x!");
				continue;
			}
			if (control_Q(Q(x), Q0) == 1)
				printf("\nX: %.2lf, Q: %.2lf, НОРМА!", x, Q(x));
			if (control_Q(Q(x), Q0) == 0)
				printf("\nX: %.2lf, Q: %.2lf, ТРЕВОГА!", x, Q(x));
			if (control_Q(Q(x), Q0) == 2)
				printf("\nX: %.2lf, Q: %.2lf, ПРЕДУПРЕЖДЕНИЕ!", x, Q(x));

		} while (x != 0);
		break;
	case 2:
		while (fscanf(fp, "%lf", &x) == 1) {
			getchar();
			if (x < 2 || x > 20) {
				printf("\nX = %.2lf не лежит в диапазоне[2;20]", x);
				continue;
			}
			if (control_Q(Q(x), Q0) == 1)
				printf("\nX: %.2lf, Q: %.2lf, НОРМА!", x, Q(x));
			if (control_Q(Q(x), Q0) == 0)
				printf("\nX: %.2lf, Q: %.2lf, ТРЕВОГА!", x, Q(x));
			if (control_Q(Q(x), Q0) == 2)
				printf("\nX: %.2lf, Q: %.2lf, ПРЕДУПРЕЖДЕНИЕ!", x, Q(x));
		}
		fclose(fp);
		break;
	}
	return 0;
}
