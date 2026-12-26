/* Quick manual test for the array-based FCFS. Not the real main(). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "process.h"
#include "schedule_fcfs.h"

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

static void report(const char *title, const Process *p, int n)
{
    double w = 0, t = 0, r = 0;
    printf("%s\n  name  arr  burst  start  done  turn  wait  resp\n", title);
    for (int i = 0; i < n; i++)
    {
        printf("  %-4s %4d %6d %6d %5d %5d %5d %5d\n", p[i].name, p[i].arrival,
               p[i].burst, p[i].start_time, p[i].completion, p[i].turnaround,
               p[i].waiting, p[i].response);
        w += p[i].waiting;
        t += p[i].turnaround;
        r += p[i].response;
    }
    printf("  avg waiting %.2f | avg turnaround %.2f | avg response %.2f\n\n",
           w / n, t / n, r / n);
}

int main(void)
{
    /* Test A: arrivals with an idle gap between P2 and P3. */
    Process a[] = {make(1, "P1", 0, 5, 1), make(2, "P2", 2, 3, 1), make(3, "P3", 10, 4, 1)};
    Process *ca = clone_processes(a, 3);
    fcfs(ca, 3, NULL);
    report("Test A: idle gap", ca, 3);

    /* Test B: same data as tests/schedule.txt (all arrive at 0). */
    Process b[] = {make(1, "T1", 0, 20, 4), make(2, "T2", 0, 25, 3),
                   make(3, "T3", 0, 25, 3), make(4, "T4", 0, 15, 5)};
    Process *cb = clone_processes(b, 4);
    fcfs(cb, 4, NULL);
    report("Test B: matches course FCFS (expect 33.75 / 55.00 / 33.75)", cb, 4);

    /* Test C: input listed out of arrival order. */
    Process c[] = {make(1, "L", 8, 2, 1), make(2, "E", 0, 3, 1), make(3, "M", 4, 1, 1)};
    Process *cc = clone_processes(c, 3);
    fcfs(cc, 3, NULL);
    report("Test C: input not sorted by arrival", cc, 3);

    /* Isolation check: the originals must be untouched. */
    int untouched = 1;
    for (int i = 0; i < 3; i++)
        if (a[i].completion != 0 || a[i].finished != 0)
            untouched = 0;
    for (int i = 0; i < 4; i++)
        if (b[i].completion != 0 || b[i].finished != 0)
            untouched = 0;
    printf("Originals untouched after running on clones: %s\n", untouched ? "YES" : "NO");

    free(ca);
    free(cb);
    free(cc);
    return 0;
}
