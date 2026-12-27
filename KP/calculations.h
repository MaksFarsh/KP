#ifndef CALCULATIONS_H
#define CALCULATIONS_H
#define MAX_SAMPLES 1000
#include <stdio.h>

// Настройки контроля измерений
typedef struct {
    double q0;
    double deviation;
    double x_min;
    double x_max;
} Settings;

// Возможные состояния измерения
typedef enum {
    NORMAL,
    ALARM
} MeasurementState;
// Рассчитывает значение Q по заданному X
double calculate_q(double x);

// Определяет состояние измерения по отклонению от Q0
MeasurementState check_state(double q, Settings settings);

// Открывает файл и передаёт поток на обработку
int process_file(const char* fname, Settings settings, double* q_values, int capacity, int* out_n);

// Обрабатывает поток данных и рассчитывает статистику
int process_stream(FILE* fp, Settings settings, int stop_on_zero, double* q_values, int capacity, int* out_n);
#endif 

