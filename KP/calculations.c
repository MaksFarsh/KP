#include "calculations.h"
double Q(double x) {
	if (x >= 2 && x < 3)
		return 6 * sqrt(x - 3 + 1) + 5;
	if (x >= 3 && x <= 10)
		return 2 * (x - 6.5) + 50;
	if (x > 10)
		return 0.25 * pow((x - 10), 2) + 55;
}

double control_Q(double Q1, double Q2) {
	double dif = fabs(Q2 - Q1);
	if (dif <= 10)
		return 1;
	if (dif > 10 && dif < 30)
		return 2;
	if (dif >= 30)
		return 0;
}