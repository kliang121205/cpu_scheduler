#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "process.h"
#include "schedule_fcfs.h"
#include "metrics.h"

static Process make(int pid, const char *name, int arrival, int burst, int priority)
{
    Process p;
    memset(&p, 0, sizeof p);
    p.pid = pid;
    strncpy(p.name, name, NAME_LEN - 1);
    p.arrival = arrival;
    p.burst = burst;
    p.priority = priority;
    return p;
}

int main(void)
{
    /* Case 1: idle gap */
    Process in[] = {make(1, "P1", 0, 5, 1), make(2, "P2", 2, 3, 1), make(3, "P3", 10, 4, 1)};
    int n = 3;

    Process *p = clone_processes(in, n); /* never run on the original */
    fcfs(p, n);                          /* fills in completion, waiting, ... */
    Metrics m = compute_metrics(p, n);   /* summarize the finished run */

    printf("avg waiting %.2f | turnaround %.2f | response %.2f\n",
           m.avg_waiting, m.avg_turnaround, m.avg_response);
    printf("busy %.0f | total %.0f | utilization %.2f | throughput %.4f\n",
           m.busy_time, m.total_time, m.cpu_utilization, m.throughput);

    free(p);
    return 0;
}