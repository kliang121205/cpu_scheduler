#ifndef SCHEDULE_PRIORITY_H
#define SCHEDULE_PRIORITY_H

#include "process.h"
#include "gantt.h"

/*
 * Priority scheduling.
 *
 * Convention: a HIGHER priority number means HIGHER priority
 * (same as the course files). Among ready processes with equal priority,
 * the one earlier in the array runs first.
 *
 * Both functions fill in start_time, completion, turnaround, waiting and
 * response for every process. Pass a CLONE, never the original input.
 */

/* Preemptive: whenever a higher-priority process arrives, it takes the CPU
 * from the running one, which keeps its remaining time. */
void priority(Process *p, int n, Timeline *tl);

#endif