#ifndef METRICS_H
#define METRICS_H

#include "process.h"

typedef struct
{
    double avg_waiting;
    double avg_turnaround;
    double avg_response;
    double cpu_utilization; /* percent: busy time / total time * 100 */
    double throughput;      /* processes completed per time unit */
    double busy_time;       /* sum of all bursts */
    double total_time;      /* length of the whole run (see decision below) */
} Metrics;

Metrics compute_metrics(const Process *p, int n);

#endif // METRICS_H
