#include "calculations.h"
#include <stdio.h>
#include <math.h>

// Вычисляет значение Q по заданной электропроводности X.
double calculate_q(double x) {
	if (x >= 2 && x < 3)
		return 6 * sqrt(x - 3 + 1) + 5;
	if (x >= 3 && x <= 10)
		return 2 * (x - 6.5) + 50;
	if (x > 10)
		return 0.25 * pow((x - 10), 2) + 55;
	return NAN;
}

// Определяет состояние измерения по отклонению Q от базового значения Q0.
MeasurementState check_state(double q, Settings settings) {
	double dif = fabs(q - settings.q0);

	if (dif <= settings.deviation)
		return NORMAL;

	return ALARM;
}



