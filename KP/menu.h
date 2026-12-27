#ifndef MENU_H
#define MENU_H
#include "calculations.h"

// Запускает главное меню программы.
int run_menu();

// Выводит результат измерения и его состояние.
void print_result(double x, double q, MeasurementState state);

// Выводит статистику абсолютных приростов значений Q.
void print_statistics(double* q_values, int n);
#endif