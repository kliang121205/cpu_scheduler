#ifndef SCHEDULE_SJF_H
#define SCHEDULE_SJF_H

#include "process.h"
#include "gantt.h"

/*
 * Shortest Job First (non-preemptive).
 * Among processes that have already arrived, runs the one with the smallest
 * burst to completion. Fills in start_time, completion, turnaround, waiting
 * and response for every process.
 * Pass a CLONE, never the original input.
 */
void sjf(Process *p, int n, Timeline *tl);

#endif