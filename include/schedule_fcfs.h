#ifndef FCFS_H
#define FCFS_H

#include "process.h"

/*
 * First Come First Serve (non-preemptive).
 * Runs on the array it is given and fills in start_time, completion,
 * turnaround, waiting and response for every process.
 * Pass a CLONE, never the original input.
 */
void fcfs(Process *p, int n);

#endif