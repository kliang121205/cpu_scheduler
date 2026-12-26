/*
 * Self-checking tests for preemptive priority scheduling (priority).
 * Not the real main().
 *
 * Convention used throughout: a HIGHER priority number means HIGHER priority.
 * Ties between equal priorities go to the process earlier in the array.
 * If you switch to "lower number = higher priority", flip the priorities in
 * the tests below (and update the header comment).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "process.h"
#include "schedule_priority.h"

static int failures = 0;

static Process make(int pid, const char *name, int arrival, int burst, int priority)
{
    Process p;
    memset(&p, 0, sizeof p);
    p.pid = pid;
    strncpy(p.name, name, NAME_LEN - 1);
    p.name[NAME_LEN - 1] = '\0';
    p.arrival = arrival;
    p.burst = burst;
    p.priority = priority;
    return p;
}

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

static void expect_avg(const char *label, double got, double want)
{
    if (fabs(got - want) < 0.005)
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
    double s = 0;
    for (int i = 0; i < n; i++)
        s += p[i].waiting;
    return s / n;
}

static double avg_turnaround(const Process *p, int n)
{
    double s = 0;
    for (int i = 0; i < n; i++)
        s += p[i].turnaround;
    return s / n;
}

int main(void)
{
    /* ---- Test 1: a higher-priority arrival preempts ---- */
    printf("Test 1: A(arr 0, burst 5, pri 2), B(arr 1, burst 3, pri 5)\n");
    printf("        timeline: A, then B from 1 to 4, then A resumes until 8\n");
    {
        Process in[] = {make(1, "A", 0, 5, 2), make(2, "B", 1, 3, 5)};
        Process *p = clone_processes(in, 2);
        priority(p, 2, NULL);
        expect("A start (must stay 0 even though A resumes at 4)", p[0].start_time, 0);
        expect("A completion", p[0].completion, 8);
        expect("A waiting", p[0].waiting, 3);
        expect("A response", p[0].response, 0);
        expect("B start", p[1].start_time, 1);
        expect("B completion", p[1].completion, 4);
        expect("B waiting", p[1].waiting, 0);
        free(p);
    }

    /* ---- Test 2: a LOWER-priority arrival must not preempt ---- */
    printf("\nTest 2: A(arr 0, burst 5, pri 5), B(arr 1, burst 3, pri 2)\n");
    {
        Process in[] = {make(1, "A", 0, 5, 5), make(2, "B", 1, 3, 2)};
        Process *p = clone_processes(in, 2);
        priority(p, 2, NULL);
        expect("A completion", p[0].completion, 5);
        expect("B start", p[1].start_time, 5);
        expect("B completion", p[1].completion, 8);
        expect("B waiting", p[1].waiting, 4);
        expect("B response", p[1].response, 4);
        free(p);
    }

    /* ---- Test 3: equal priority, earlier in the array keeps the CPU ---- */
    printf("\nTest 3: equal priority, A listed first\n");
    {
        Process in[] = {make(1, "A", 0, 4, 3), make(2, "B", 1, 2, 3)};
        Process *p = clone_processes(in, 2);
        priority(p, 2, NULL);
        expect("A completion", p[0].completion, 4);
        expect("B start", p[1].start_time, 4);
        expect("B completion", p[1].completion, 6);
        free(p);
    }

    /* ---- Test 4: chain of preemptions ---- */
    printf("\nTest 4: A(0,6,pri1), B(2,4,pri3), C(3,1,pri5), chain of preemptions\n");
    printf("        timeline: A 0-2, B 2-3, C 3-4, B 4-7, A 7-11\n");
    {
        Process in[] = {make(1, "A", 0, 6, 1), make(2, "B", 2, 4, 3), make(3, "C", 3, 1, 5)};
        Process *p = clone_processes(in, 3);
        priority(p, 3, NULL);
        expect("C completion", p[2].completion, 4);
        expect("B completion", p[1].completion, 7);
        expect("A completion", p[0].completion, 11);
        expect("A waiting", p[0].waiting, 5);
        expect("B waiting", p[1].waiting, 1);
        expect("C waiting", p[2].waiting, 0);
        expect("B start (first run, not its resume at 4)", p[1].start_time, 2);
        expect_avg("avg waiting", avg_waiting(p, 3), 2.00);
        free(p);
    }

    /* ---- Test 5: all arrive at 0, priorities decide the order ---- */
    printf("\nTest 5: all arrive at 0: A(burst 3, pri 1), B(2, pri 9), C(4, pri 5)\n");
    {
        Process in[] = {make(1, "A", 0, 3, 1), make(2, "B", 0, 2, 9), make(3, "C", 0, 4, 5)};
        Process *p = clone_processes(in, 3);
        priority(p, 3, NULL);
        expect("B completion", p[1].completion, 2);
        expect("C completion", p[2].completion, 6);
        expect("A completion", p[0].completion, 9);
        expect_avg("avg waiting", avg_waiting(p, 3), 2.67);
        free(p);
    }

    /* ---- Test 6: idle gap at the start, then a preemption ---- */
    printf("\nTest 6: A(arr 5, burst 4, pri 1), B(arr 7, burst 2, pri 9)\n");
    {
        Process in[] = {make(1, "A", 5, 4, 1), make(2, "B", 7, 2, 9)};
        Process *p = clone_processes(in, 2);
        priority(p, 2, NULL);
        expect("A start (clock must jump to 5)", p[0].start_time, 5);
        expect("B start", p[1].start_time, 7);
        expect("B completion", p[1].completion, 9);
        expect("A completion", p[0].completion, 11);
        expect("A waiting", p[0].waiting, 2);
        free(p);
    }

    /* ---- Test 7: idle gaps after processes finish, arrivals out of array order ---- */
    printf("\nTest 7: A(arr 0, burst 2), B(arr 10, burst 3), C(arr 6, burst 1), equal priority\n");
    {
        Process in[] = {make(1, "A", 0, 2, 1), make(2, "B", 10, 3, 1), make(3, "C", 6, 1, 1)};
        Process *p = clone_processes(in, 3);
        priority(p, 3, NULL);
        expect("A completion", p[0].completion, 2);
        expect("C start (jump to earliest arrival 6)", p[2].start_time, 6);
        expect("C completion", p[2].completion, 7);
        expect("B start", p[1].start_time, 10);
        expect("B completion", p[1].completion, 13);
        free(p);
    }

    /* ---- Test 8: single process ---- */
    printf("\nTest 8: single process\n");
    {
        Process in[] = {make(1, "A", 0, 5, 1)};
        Process *p = clone_processes(in, 1);
        priority(p, 1, NULL);
        expect("completion", p[0].completion, 5);
        expect("waiting", p[0].waiting, 0);
        expect("response", p[0].response, 0);
        free(p);
    }

    /* ---- Test 9: with all arrivals at 0, same result as non-preemptive priority ---- */
    printf("\nTest 9: tests/schedule.txt data (old priority gave 27.50 / 48.75)\n");
    {
        Process in[] = {make(1, "T1", 0, 20, 4), make(2, "T2", 0, 25, 3),
                        make(3, "T3", 0, 25, 3), make(4, "T4", 0, 15, 5)};
        Process *p = clone_processes(in, 4);
        priority(p, 4, NULL);
        expect_avg("avg waiting", avg_waiting(p, 4), 27.50);
        expect_avg("avg turnaround", avg_turnaround(p, 4), 48.75);
        free(p);
    }

    /* ---- Test 10: originals untouched ---- */
    printf("\nTest 10: originals untouched\n");
    {
        Process in[] = {make(1, "A", 0, 5, 2), make(2, "B", 1, 3, 5)};
        Process *p = clone_processes(in, 2);
        priority(p, 2, NULL);
        expect("original A burst", in[0].burst, 5);
        expect("original A remaining", in[0].remaining, 0);
        expect("original B finished", in[1].finished, 0);
        free(p);
    }

    printf("\n%s (%d failure%s)\n", failures == 0 ? "ALL TESTS PASSED" : "SOME TESTS FAILED",
           failures, failures == 1 ? "" : "s");
    return failures == 0 ? 0 : 1;
}
