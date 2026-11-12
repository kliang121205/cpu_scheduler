#include "schedule_sjf.h"

/*   p[i].remaining  = p[i].burst;
        p[i].start_time = -1;
        p[i].finished   = 0;
        p[i].completion = 0;
        p[i].turnaround = 0;
        p[i].waiting    = 0;
        p[i].response   = 0; 
*/

static int pick_sjf(const Process *p, int n, int time){
int best = -1;
for (int i = 0; i < n; i++) {
    if (p[i].finished) continue;
    if (p[i].arrival > time) continue;
    if (best == -1 || p[i].burst < p[best].burst)
        best = i;
}
return best;
}

void sjf(Process *p, int n){
    reset_runtime(p, n);

    int time = 0;
    int done = 0;

    while (done < n) {
        int i = pick_sjf(p, n, time);

        /* CPU idle: the next process has not arrived yet, so jump the
           clock forward to its arrival. */
        if (i == -1) {
            int next_arrival = -1;
            for (int j = 0; j < n; j++) {
                if (!p[j].finished && (next_arrival == -1 ||p[j].arrival < next_arrival))
                    next_arrival = p[j].arrival;
            }
            time = next_arrival;
            continue;
        }

        p[i].start_time = time;
        time += p[i].burst;             /* non-preemptive: run to the end */

        p[i].remaining  = 0;
        p[i].finished   = 1;
        p[i].completion = time;
        p[i].turnaround = p[i].completion - p[i].arrival;
        p[i].waiting    = p[i].turnaround - p[i].burst;
        p[i].response   = p[i].start_time - p[i].arrival;

        done++;
    }
}