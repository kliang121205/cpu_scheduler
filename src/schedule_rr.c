#include "schedule_rr.h"
#include "gantt.h"
#include "stdio.h"

static int pick_rr(const Process *p, int n, int time, int last_index)
{
    int best = -1;
    for (int i = 0; i < n; i++)
    {
        int index = (last_index + 1 + i) % n; // Round-robin: start from the next process after last_index
        if (p[index].finished)
            continue;
        if (p[index].arrival > time)
            continue;
        best = index;
        break; // Found the next process to run
    }
    return best;
}

void rr(Process *p, int n, int quantum, Timeline *tl)
{
    {
        if (quantum < 1)
        {
            // Handle invalid quantum value
            return;
        }
        reset_runtime(p, n);

        int time = 0;
        int done = 0;
        int last_index = -1; // Keep track of the last process index that ran

        while (done < n)
        {
            int i = pick_rr(p, n, time, last_index);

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

            if (p[i].start_time == -1)
                p[i].start_time = time;

            int slice = p[i].remaining > quantum ? quantum : p[i].remaining;
            int start = time;

            time += slice;
            p[i].remaining -= slice;
            last_index = i; // Update last_index to the current process

            if (tl != NULL)
                timeline_add(tl, p[i].pid, start, time); // Add to timelines

            if (p[i].remaining == 0)
            {

                last_index = i; // Update last_index to the current process
                time += p[i].remaining;
                p[i].remaining = 0;
                p[i].finished = 1;
                p[i].completion = time;
                p[i].turnaround = p[i].completion - p[i].arrival;
                p[i].waiting = p[i].turnaround - p[i].burst;
                p[i].response = p[i].start_time - p[i].arrival;
                done++;
            }
        }
    }
}