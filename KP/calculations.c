#include "calculations.h"
#include <math.h>
double Q(double x) {
	if (x >= 2 && x < 3)
		return 6 * sqrt(x - 3 + 1) + 5;
	if (x >= 3 && x <= 10)
		return 2 * (x - 6.5) + 50;
	if (x > 10)
		return 0.25 * pow((x - 10), 2) + 55;
}

int control_Q(double Q) {
	double dif = fabs(Q - 50.0);
	if (dif <= 10)
		return 0;
	return 1;
}