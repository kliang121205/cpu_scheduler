#ifndef SCHEDULE_PRIORITY_RR_H
#define SCHEDULE_PRIORITY_RR_H

#include "process.h"
#include "gantt.h"

/*
 * Priority scheduling with Round Robin among equal priorities.
 *
 * Convention: a HIGHER priority number means HIGHER priority.
 * The CPU always goes to the highest-priority ready process. When several
 * ready processes share that top priority, they take turns in
 * quanta of `quantum` time units, as in Round Robin.
 *
 * Decision points are the end of each time slice and the moment a process
 * finishes, so a higher-priority arrival takes over at the next
 * slice boundary, not in the middle of a slice.
 *
 * quantum must be at least 1.
 * Fills in start_time, completion, turnaround, waiting and response for
 * every process. Pass a CLONE, never the original input.
 */
void priority_rr(Process *p, int n, int quantum, Timeline *tl);

#endif