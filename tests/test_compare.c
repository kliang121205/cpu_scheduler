/*
 * Try-out file for compare_all(). Not the real main().
 *
 * It runs three small cases through compare_all() and prints everything
 * (Gantt charts + the comparison table). You check the numbers by eye against
 * the "EXPECT" lines below. It also checks that compare_all() leaves the
 * original process array untouched.
 */
#include <stdio.h>
#include <string.h>
#include "process.h"
#include "compare.h"

static int failures = 0;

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

/* After compare_all, the original must look exactly like it did before. */
static void check_untouched(const Process *p, int n)
{
    for (int i = 0; i < n; i++) {
        if (p[i].completion != 0 || p[i].finished != 0 || p[i].remaining != 0) {
            printf("  FAIL  original %s was modified (completion=%d finished=%d remaining=%d)\n",
                   p[i].name, p[i].completion, p[i].finished, p[i].remaining);
            failures++;
            return;
        }
    }
    printf("  PASS  original array untouched\n");
}

int main(void)
{
    /* ---- Case 1: course data (tests/schedule.txt) ---- */
    printf("##### CASE 1: tests/schedule.txt data #####\n");
    printf("EXPECT (wait / turnaround):\n");
    printf("  FCFS      33.75 / 55.00   (response 33.75)\n");
    printf("  SJF       27.50 / 48.75\n");
    printf("  Priority  27.50 / 48.75\n");
    printf("  RR rows: the quantum differs per row; the headings show which one was used\n");
    {
        Process in[] = { make(1, "T1", 0, 20, 4), make(2, "T2", 0, 25, 3),
                         make(3, "T3", 0, 25, 3), make(4, "T4", 0, 15, 5) };
        compare_all(in, 4);
        check_untouched(in, 4);
    }

    /* ---- Case 2: idle gap ---- */
    printf("\n##### CASE 2: idle gap #####\n");
    printf("EXPECT FCFS chart: |P1    |P2    |idle  |P3    |\n");
    printf("                   0      5      8      10     14\n");
    printf("EXPECT FCFS CPU%% = 85.71, throughput = 0.2143\n");
    {
        Process in[] = { make(1, "P1", 0, 5, 1), make(2, "P2", 2, 3, 1), make(3, "P3", 10, 4, 1) };
        compare_all(in, 3);
        check_untouched(in, 3);
    }

    /* ---- Case 3: single process ---- */
    printf("\n##### CASE 3: single process #####\n");
    printf("EXPECT every row: wait 0.00, turnaround 5.00, response 0.00, CPU%% 100.00\n");
    {
        Process in[] = { make(1, "A", 0, 5, 1) };
        compare_all(in, 1);
        check_untouched(in, 1);
    }

    printf("\n%s (%d failure%s)\n", failures == 0 ? "ORIGINALS OK" : "SOME CHECKS FAILED",
           failures, failures == 1 ? "" : "s");
    return failures == 0 ? 0 : 1;
}
