#ifndef COMPARE_H
#define COMPARE_H

#include "process.h"
#include "metrics.h"

typedef enum
{
    M_WAITING,
    M_TURNAROUND,
    M_RESPONSE,
    M_UTILIZATION,
    M_THROUGHPUT,
    M_COUNT
} MetricId;

double metric_value(const Metrics *m, MetricId id);
int is_better(MetricId id, double a, double b); /* 1 if a beats b */
void compare_all(const Process *p, int n);

#endif