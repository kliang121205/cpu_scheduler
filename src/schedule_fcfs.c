#include "schedule_fcfs.h"
#include "stdio.h"
#include "gantt.h"

/*
 * Index of the unfinished process with the earliest arrival.
 * Ties go to the lower index, so input order breaks ties.
 * Returns -1 only if every process is finished.
 */
static int pick_fcfs(const Process *p, int n)
{
    int best = -1;
    for (int i = 0; i < n; i++)
    {
        if (p[i].finished)
            continue;
        if (best == -1 || p[i].arrival < p[best].arrival)
            best = i;
    }
    return best;
}

void fcfs(Process *p, int n, Timeline *tl)
{
    reset_runtime(p, n);

    int time = 0;
    int done = 0;

    while (done < n)
    {
        int i = pick_fcfs(p, n);

        /* CPU idle: the next process has not arrived yet, so jump the
           clock forward to its arrival. */
        if (time < p[i].arrival)
        {
            if (tl != NULL)
                timeline_add(tl, -1, time, p[i].arrival);
            time = p[i].arrival;
        }
        int start = time;
        p[i].start_time = time;
        time += p[i].burst; /* non-preemptive: run to the end */

        if (tl != NULL)
            timeline_add(tl, p[i].pid, start, time);

        p[i].remaining = 0;
        p[i].finished = 1;
        p[i].completion = time;
        p[i].turnaround = p[i].completion - p[i].arrival;
        p[i].waiting = p[i].turnaround - p[i].burst;
        p[i].response = p[i].start_time - p[i].arrival;

        done++;
    }
}
