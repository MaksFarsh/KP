#include "statistics.h"
#include <math.h>

// Вычисляет средний абсолютный прирост между соседними значениями Q.
double stat_mean_increment(double* q_values, int n) {
    if (q_values == NULL || n < 2)
        return NAN;

    double sum = 0;

    for (int i = 1; i < n; i++) {
        sum += fabs(q_values[i] - q_values[i - 1]);
    }

    return sum / (n - 1);
}

// Вычисляет минимальный абсолютный прирост между соседними значениями Q.
double stat_min_increment(double* q_values, int n) {
    if (q_values == NULL || n < 2)
        return NAN;

    double min = fabs(q_values[1] - q_values[0]);

    for (int i = 2; i < n; i++) {
        double increment = fabs(q_values[i] - q_values[i - 1]);

        if (increment < min)
            min = increment;
    }

    return min;
}

// Вычисляет максимальный абсолютный прирост между соседними значениями Q.
double stat_max_increment(const double* q_values, int n) {
    if (q_values == NULL || n < 2)
        return NAN;

    double max = fabs(q_values[1] - q_values[0]);

    for (int i = 2; i < n; i++) {
        double increment = fabs(q_values[i] - q_values[i - 1]);

        if (increment > max)
            max = increment;
    }

    return max;
}