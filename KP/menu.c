#include "menu.h"
#include "statistics.h"
#include <stdio.h>

// Организует взаимодействие с пользователем и настройку параметров программы.
int run_menu() {
	int choice;
	double q_values[MAX_SAMPLES];
	int n = 0;
	char name[256] = "data.txt";
	Settings settings = {
	50.0,
	10.0,
	2.0,
	20.0
	};
	do {
		puts("\nМониторинг реактора: электропроводность смеси");
		puts("Выберите действие: \n 1 - ввод данных из стандартного потока; \n 2 - использование файла для расчёта; \n 3 - ввести имя своего файла; \n 4 - настройка параметров контроля; \n 5 - настройка допустимого диапазона X; \n 6 - просмотр текущих настроек; \n 0 - Выход.");
		printf("\nВаш выбор: ");
		if (scanf("%d", &choice) != 1) {
			puts("Ошибка: введите номер пункта меню.");
			int ch;
			while ((ch = getchar()) != '\n' && ch != EOF);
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
			puts("\nВведите значения X.");
			puts("Для завершения введите 0.");
			if (process_stream(stdin, settings, 1, q_values, MAX_SAMPLES, &n) == 0) {
				print_statistics(q_values, n);
			}
			puts("\nВвод завершён.");
			break;

		case 2:
			if (process_file(name, settings, q_values, MAX_SAMPLES, &n) == 0)
				print_statistics(q_values, n);
			break;

		case 3:
			printf("Введите имя файла: ");

			if (scanf("%255s", name) == 1) {
				if (process_file(name, settings, q_values, MAX_SAMPLES, &n) == 0) {
					print_statistics(q_values, n);
				}
			}
			else {
				puts("Ошибка ввода имени файла!");
			}
			break;

		case 4: {
			double new_q0, new_deviation;

			printf("\nТекущее базовое значение Q0: %.2lf", settings.q0);
			printf("\nВведите новое значение Q0: ");

			if (scanf("%lf", &new_q0) != 1) {
				puts("Ошибка: необходимо ввести число!");
				int ch;
				while ((ch = getchar()) != '\n' && ch != EOF);
				break;
			}

			printf("\nТекущий допуск dQ: %.2lf", settings.deviation);
			printf("\nВведите новый допуск dQ: ");

			if (scanf("%lf", &new_deviation) != 1 || new_deviation < 0) {
				puts("Ошибка: допуск должен быть неотрицательным числом!");
				int ch;
				while ((ch = getchar()) != '\n' && ch != EOF);
				break;
			}

			settings.q0 = new_q0;
			settings.deviation = new_deviation;

			puts("\nПараметры контроля обновлены.");
			break;
		}

		case 5: {
			double new_x_min, new_x_max;

			printf("\nТекущая минимальная граница X: %.2lf", settings.x_min);
			printf("\nВведите новую минимальную границу X: ");

			if (scanf("%lf", &new_x_min) != 1) {
				puts("Ошибка: необходимо ввести число!");
				int ch;
				while ((ch = getchar()) != '\n' && ch != EOF);
				break;
			}

			printf("\nТекущая максимальная граница X: %.2lf", settings.x_max);
			printf("\nВведите новую максимальную границу X: ");

			if (scanf("%lf", &new_x_max) != 1) {
				puts("Ошибка: необходимо ввести число!");
				int ch;
				while ((ch = getchar()) != '\n' && ch != EOF);
				break;
			}

			if (new_x_min < 2 || new_x_max <= new_x_min) {
				puts("Ошибка: минимальная граница должна быть не меньше 2, а максимальная — больше минимальной.");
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
			printf("Допустимое отклонение dQ: %.2lf\n", settings.deviation);
			printf("Минимальное значение X: %.2lf\n", settings.x_min);
			printf("Максимальное значение X: %.2lf\n", settings.x_max);
			break;
		}
	} while (choice != 0);
	return 0;
}

// Выводит значение Q и состояние измерения.
void print_result(double x, double q, MeasurementState state) {
	if (state == NORMAL)
		printf("\nX: %.2lf, Q: %.2lf, НОРМА!\n", x, q);
	else
		printf("\nX: %.2lf, Q: %.2lf, ТРЕВОГА!\n", x, q);
}

// Выводит статистику абсолютных приростов значений Q.
void print_statistics(double* q_values, int n) {
	if (n < 2) {
		puts("\nНедостаточно данных для расчёта статистики приростов.");
		return;
	}

	printf("\nСредний абсолютный прирост: %.2lf", stat_mean_increment(q_values, n));

	printf("\nМаксимальный прирост: %.2lf", stat_max_increment(q_values, n));

	printf("\nМинимальный прирост: %.2lf\n", stat_min_increment(q_values, n));
}