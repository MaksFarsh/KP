#ifndef STATISTICS_H
#define STATISTICS_H
// Вычисляет средний абсолютный прирост между соседними значениями Q.
double stat_mean_increment(double* q_values, int n);

// Вычисляет минимальный абсолютный прирост между соседними значениями Q.
double stat_min_increment(double* q_values, int n);

// Вычисляет максимальный абсолютный прирост между соседними значениями Q.
double stat_max_increment(double* q_values, int n);
#endif