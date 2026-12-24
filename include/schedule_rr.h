#ifndef SCHEDULE_RR_H
#define SCHEDULE_RR_H

#include "process.h"
#include "gantt.h"

/*
 * Round Robin (preemptive).
 * Each process runs for at most `quantum` time units, then goes to the back
 * of the ready queue if it still has work left. Fills in start_time,
 * completion, turnaround, waiting and response for every process.
 * quantum must be at least 1.
 * Pass a CLONE, never the original input.
 */
void rr(Process *p, int n, int quantum, Timeline *tl);

#endif