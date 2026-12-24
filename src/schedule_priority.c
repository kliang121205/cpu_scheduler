#include "schedule_priority.h"
#include "gantt.h"
#include "stdio.h"

static int pick_priority(const Process *p, int n, int time)
{
    int best = -1;
    for (int i = 0; i < n; i++)
    {
        if (p[i].finished)
            continue;
        if (p[i].arrival > time)
            continue;
        if (best == -1 || p[i].priority > p[best].priority)
            best = i;
    }
    return best;
}

void priority(Process *p, int n, Timeline *tl)
{
    reset_runtime(p, n);

    int time = 0;
    int done = 0;

    while (done < n)
    {
        int i = pick_priority(p, n, time);

        /* CPU idle: the next process has not arrived yet, so jump the
           clock forward to its arrival. */
        if (i == -1)
        {
            int next_arrival = -1;
            for (int j = 0; j < n; j++)
            {
                if (!p[j].finished && (next_arrival == -1 || p[j].arrival < next_arrival))
                    next_arrival = p[j].arrival;
            }
            if (tl != NULL)
                timeline_add(tl, -1, time, next_arrival); // record first
                                                          // then move the clock
            time = next_arrival;
            continue;
        }

        p[i].remaining--; // run one unit
        time++;

        /* Preemptive: update start time if not already set */
        if (p[i].start_time == -1)
            p[i].start_time = time - 1;

        if (tl != NULL)
            timeline_add(tl, p[i].pid, time - 1, time);

        if (p[i].remaining == 0)
        {
            p[i].finished = 1;
            p[i].completion = time;
            p[i].turnaround = p[i].completion - p[i].arrival;
            p[i].waiting = p[i].turnaround - p[i].burst;
            p[i].response = p[i].start_time - p[i].arrival;

            done++;
        }
    }
}