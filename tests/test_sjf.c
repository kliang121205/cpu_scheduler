/* Self-checking tests for the array-based SJF. Not the real main(). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "process.h"
#include "schedule_sjf.h"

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

/* Compare one value and print the result. */
static void expect(const char *label, int got, int want)
{
    if (got == want)
    {
        printf("  PASS  %s = %d\n", label, got);
    }
    else
    {
        printf("  FAIL  %s: got %d, expected %d\n", label, got, want);
        failures++;
    }
}

/* Compare an average (as a double) to two decimal places. */
static void expect_avg(const char *label, double got, double want)
{
    if (got - want < 0.005 && want - got < 0.005)
    {
        printf("  PASS  %s = %.2f\n", label, got);
    }
    else
    {
        printf("  FAIL  %s: got %.2f, expected %.2f\n", label, got, want);
        failures++;
    }
}

static double avg_waiting(const Process *p, int n)
{
    double sum = 0;
    for (int i = 0; i < n; i++)
        sum += p[i].waiting;
    return sum / n;
}

static double avg_turnaround(const Process *p, int n)
{
    double sum = 0;
    for (int i = 0; i < n; i++)
        sum += p[i].turnaround;
    return sum / n;
}

int main(void)
{
    /* ---- Test 1: all arrive at 0 (same data as tests/diff.txt) ---- */
    printf("Test 1: all arrive at 0 (A=5, B=30, C=10), order should be A, C, B\n");
    {
        Process in[] = {make(1, "A", 0, 5, 1), make(2, "B", 0, 30, 9), make(3, "C", 0, 10, 5)};
        Process *p = clone_processes(in, 3);
        sjf(p, 3, NULL);
        expect("A start", p[0].start_time, 0);
        expect("C start", p[2].start_time, 5);
        expect("B start", p[1].start_time, 15);
        expect("B completion", p[1].completion, 45);
        expect_avg("avg waiting", avg_waiting(p, 3), 6.67);
        free(p);
    }

    /* ---- Test 2: non-preemptive trap ---- */
    printf("\nTest 2: P1 starts first and is NOT interrupted by shorter jobs\n");
    {
        Process in[] = {make(1, "P1", 0, 8, 1), make(2, "P2", 1, 2, 1), make(3, "P3", 2, 1, 1)};
        Process *p = clone_processes(in, 3);
        sjf(p, 3, NULL);
        expect("P1 completion", p[0].completion, 8);
        expect("P3 completion", p[2].completion, 9);
        expect("P2 completion", p[1].completion, 11);
        expect("P2 waiting", p[1].waiting, 8);
        expect_avg("avg waiting", avg_waiting(p, 3), 4.67);
        free(p);
    }

    /* ---- Test 3: idle gap AFTER something finished (clock must not go backwards) ---- */
    printf("\nTest 3: idle gap after P1 finishes\n");
    {
        Process in[] = {make(1, "P1", 0, 5, 1), make(2, "P2", 10, 3, 1)};
        Process *p = clone_processes(in, 2);
        sjf(p, 2, NULL);
        expect("P1 completion", p[0].completion, 5);
        expect("P2 start", p[1].start_time, 10);
        expect("P2 completion", p[1].completion, 13);
        expect("P2 waiting", p[1].waiting, 0);
        free(p);
    }

    /* ---- Test 4: everyone arrives late (idle gap at the very start) ---- */
    printf("\nTest 4: everyone arrives late (arrivals 5, 7, 9)\n");
    {
        Process in[] = {make(1, "P1", 5, 3, 1), make(2, "P2", 7, 2, 1), make(3, "P3", 9, 1, 1)};
        Process *p = clone_processes(in, 3);
        sjf(p, 3, NULL);
        expect("P1 start", p[0].start_time, 5);
        expect("P1 completion", p[0].completion, 8);
        expect("P2 completion", p[1].completion, 10);
        expect("P3 completion", p[2].completion, 11);
        expect_avg("avg waiting", avg_waiting(p, 3), 0.67);
        free(p);
    }

    /* ---- Test 5: tie on burst goes to the earlier one in the array ---- */
    printf("\nTest 5: tie on burst, X listed before Y\n");
    {
        Process in[] = {make(1, "X", 0, 10, 1), make(2, "Y", 0, 10, 1)};
        Process *p = clone_processes(in, 2);
        sjf(p, 2, NULL);
        expect("X start", p[0].start_time, 0);
        expect("Y start", p[1].start_time, 10);
        free(p);
    }

    /* ---- Test 6: course data, must match the old linked-list SJF ---- */
    printf("\nTest 6: tests/schedule.txt data (old SJF gave 27.50 / 48.75)\n");
    {
        Process in[] = {make(1, "T1", 0, 20, 4), make(2, "T2", 0, 25, 3),
                        make(3, "T3", 0, 25, 3), make(4, "T4", 0, 15, 5)};
        Process *p = clone_processes(in, 4);
        sjf(p, 4, NULL);
        expect_avg("avg waiting", avg_waiting(p, 4), 27.50);
        expect_avg("avg turnaround", avg_turnaround(p, 4), 48.75);
        free(p);
    }

    /* ---- Test 7: the original array must not change ---- */
    printf("\nTest 7: originals untouched\n");
    {
        Process in[] = {make(1, "A", 0, 5, 1), make(2, "B", 0, 30, 9)};
        Process *p = clone_processes(in, 2);
        sjf(p, 2, NULL);
        expect("original A completion", in[0].completion, 0);
        expect("original B finished", in[1].finished, 0);
        free(p);
    }

    printf("\n%s (%d failure%s)\n", failures == 0 ? "ALL TESTS PASSED" : "SOME TESTS FAILED",
           failures, failures == 1 ? "" : "s");
    return failures == 0 ? 0 : 1;
}
