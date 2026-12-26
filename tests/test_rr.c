/*
 * Self-checking tests for the array-based Round Robin. Not the real main().
 *
 * Every test except the last follows standard Round Robin AND is also
 * produced by a circular scan over the array. The last test only passes with
 * a real ready queue (arrivals join in the order they arrive). It is skipped
 * unless you compile with -DSTRICT_QUEUE_ORDER.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "process.h"
#include "schedule_rr.h"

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

static double avg_response(const Process *p, int n)
{
    double s = 0;
    for (int i = 0; i < n; i++)
        s += p[i].response;
    return s / n;
}

int main(void)
{
    /* ---- Test 1: hand-solved basic case ---- */
    printf("Test 1: A=5, B=3, all arrive at 0, quantum 2 (timeline A A B B A A B A)\n");
    {
        Process in[] = {make(1, "A", 0, 5, 1), make(2, "B", 0, 3, 1)};
        Process *p = clone_processes(in, 2);
        rr(p, 2, 2, NULL);
        expect("A start", p[0].start_time, 0); /* catches overwritten start_time */
        expect("A completion", p[0].completion, 8);
        expect("A waiting", p[0].waiting, 3);
        expect("A response", p[0].response, 0);
        expect("B start", p[1].start_time, 2);
        expect("B completion", p[1].completion, 7);
        expect("B waiting", p[1].waiting, 4);
        expect("B response", p[1].response, 2);
        free(p);
    }

    /* ---- Test 2: course data, quantum 10 (old RR gave 51.25 / 72.50 / 15.00) ---- */
    printf("\nTest 2: tests/schedule.txt data, quantum 10\n");
    {
        Process in[] = {make(1, "T1", 0, 20, 4), make(2, "T2", 0, 25, 3),
                        make(3, "T3", 0, 25, 3), make(4, "T4", 0, 15, 5)};
        Process *p = clone_processes(in, 4);
        rr(p, 4, 10, NULL);
        expect_avg("avg waiting", avg_waiting(p, 4), 51.25);
        expect_avg("avg turnaround", avg_turnaround(p, 4), 72.50);
        expect_avg("avg response", avg_response(p, 4), 15.00);
        free(p);
    }

    /* ---- Test 3: quantum bigger than every burst must behave like FCFS ---- */
    printf("\nTest 3: quantum 100 on the same data behaves like FCFS\n");
    {
        Process in[] = {make(1, "T1", 0, 20, 4), make(2, "T2", 0, 25, 3),
                        make(3, "T3", 0, 25, 3), make(4, "T4", 0, 15, 5)};
        Process *p = clone_processes(in, 4);
        rr(p, 4, 100, NULL);
        expect_avg("avg waiting", avg_waiting(p, 4), 33.75);
        expect_avg("avg turnaround", avg_turnaround(p, 4), 55.00);
        expect_avg("avg response", avg_response(p, 4), 33.75);
        free(p);
    }

    /* ---- Test 4: quantum 1 ---- */
    printf("\nTest 4: A=2, B=2, quantum 1 (timeline A B A B)\n");
    {
        Process in[] = {make(1, "A", 0, 2, 1), make(2, "B", 0, 2, 1)};
        Process *p = clone_processes(in, 2);
        rr(p, 2, 1, NULL);
        expect("A completion", p[0].completion, 3);
        expect("B completion", p[1].completion, 4);
        expect("A waiting", p[0].waiting, 1);
        expect("B waiting", p[1].waiting, 2);
        expect("B response", p[1].response, 1);
        free(p);
    }

    /* ---- Test 5: burst exactly equal to the quantum ---- */
    printf("\nTest 5: burst equals quantum (A=4, B=4, quantum 4)\n");
    {
        Process in[] = {make(1, "A", 0, 4, 1), make(2, "B", 0, 4, 1)};
        Process *p = clone_processes(in, 2);
        rr(p, 2, 4, NULL);
        expect("A completion", p[0].completion, 4);
        expect("B start", p[1].start_time, 4);
        expect("B completion", p[1].completion, 8);
        free(p);
    }

    /* ---- Test 6: single process ---- */
    printf("\nTest 6: single process (burst 5, quantum 2)\n");
    {
        Process in[] = {make(1, "A", 0, 5, 1)};
        Process *p = clone_processes(in, 1);
        rr(p, 1, 2, NULL);
        expect("completion", p[0].completion, 5);
        expect("waiting", p[0].waiting, 0);
        expect("response", p[0].response, 0);
        free(p);
    }

    /* ---- Test 7: everyone arrives late, in increasing order ---- */
    printf("\nTest 7: late arrivals (A at 5, B at 7), quantum 2\n");
    {
        Process in[] = {make(1, "A", 5, 3, 1), make(2, "B", 7, 2, 1)};
        Process *p = clone_processes(in, 2);
        rr(p, 2, 2, NULL);
        expect("A start (clock must jump to 5, not 7)", p[0].start_time, 5);
        expect("A completion", p[0].completion, 10);
        expect("A waiting", p[0].waiting, 2);
        expect("B start", p[1].start_time, 7);
        expect("B completion", p[1].completion, 9);
        expect("B waiting", p[1].waiting, 0);
        free(p);
    }

    /* ---- Test 8: idle gaps with arrivals NOT in array order ---- */
    printf("\nTest 8: gaps after processes finish, array order A(0), B(10), C(6)\n");
    {
        Process in[] = {make(1, "A", 0, 2, 1), make(2, "B", 10, 3, 1), make(3, "C", 6, 1, 1)};
        Process *p = clone_processes(in, 3);
        rr(p, 3, 2, NULL);
        expect("A completion", p[0].completion, 2);
        expect("C start (jump to earliest arrival 6)", p[2].start_time, 6);
        expect("C completion", p[2].completion, 7);
        expect("B start", p[1].start_time, 10);
        expect("B completion", p[1].completion, 13);
        free(p);
    }

    /* ---- Test 9: the original array must not change ---- */
    printf("\nTest 9: originals untouched (burst must not be used up)\n");
    {
        Process in[] = {make(1, "A", 0, 5, 1), make(2, "B", 0, 3, 1)};
        Process *p = clone_processes(in, 2);
        rr(p, 2, 2, NULL);
        expect("original A burst", in[0].burst, 5);
        expect("original A remaining", in[0].remaining, 0);
        expect("original B finished", in[1].finished, 0);
        free(p);
    }

#ifdef STRICT_QUEUE_ORDER
    /* ---- Test 10: real ready-queue order ----
     * P0 and P2 both arrive at time 3, while P1 is running. A queue puts P0
     * ahead of P2 (arrival order, then input order). A circular scan reaches
     * P2 first, because it sits after P1 in the array. */
    printf("\nTest 10: ready-queue order (needs a real queue)\n");
    {
        Process in[] = {make(1, "P0", 3, 6, 1), make(2, "P1", 1, 6, 1), make(3, "P2", 3, 3, 1)};
        Process *p = clone_processes(in, 3);
        rr(p, 3, 1);
        expect("P2 completion", p[2].completion, 11);
        expect("P1 completion", p[1].completion, 14);
        expect("P0 completion", p[0].completion, 16);
        free(p);
    }
#else
    printf("\nTest 10 skipped (queue-order test). Compile with -DSTRICT_QUEUE_ORDER to run it.\n");
#endif

    printf("\n%s (%d failure%s)\n", failures == 0 ? "ALL TESTS PASSED" : "SOME TESTS FAILED",
           failures, failures == 1 ? "" : "s");
    return failures == 0 ? 0 : 1;
}
