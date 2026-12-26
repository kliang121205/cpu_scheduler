/*
 * Self-checking tests for priority scheduling with Round Robin among equal
 * priorities (priority_rr). Not the real main().
 *
 * Rules these tests assume (same as the header comment):
 *   - a HIGHER priority number means HIGHER priority
 *   - the CPU goes to the highest-priority ready process
 *   - processes with the same top priority take turns in quanta
 *   - decisions happen only at slice boundaries (end of a quantum, or when a
 *     process finishes), so a higher-priority arrival waits for the current
 *     slice to end
 *
 * Every test except the last also passes with a circular scan over the
 * array. The last one needs a real ready queue and only runs when you compile
 * with -DSTRICT_QUEUE_ORDER.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "process.h"
#include "schedule_priority_rr.h"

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

int main(void)
{
    /* ---- Test 1: equal priorities share the CPU, lower one waits ---- */
    printf("Test 1: A(burst 5, pri 5), B(3, pri 5), C(4, pri 2), all at 0, quantum 2\n");
    printf("        timeline: A 0-2, B 2-4, A 4-6, B 6-7, A 7-8, then C 8-12\n");
    {
        Process in[] = {make(1, "A", 0, 5, 5), make(2, "B", 0, 3, 5), make(3, "C", 0, 4, 2)};
        Process *p = clone_processes(in, 3);
        priority_rr(p, 3, 2, NULL);
        expect("A completion", p[0].completion, 8);
        expect("B completion", p[1].completion, 7);
        expect("C completion", p[2].completion, 12);
        expect("A start", p[0].start_time, 0); /* must not be overwritten on later turns */
        expect("B response", p[1].response, 2);
        expect("C response", p[2].response, 8);
        expect_avg("avg waiting", avg_waiting(p, 3), 5.00);
        free(p);
    }

    /* ---- Test 2: priority beats array order ---- */
    printf("\nTest 2: A(burst 4, pri 1), B(4, pri 9), all at 0, quantum 2\n");
    {
        Process in[] = {make(1, "A", 0, 4, 1), make(2, "B", 0, 4, 9)};
        Process *p = clone_processes(in, 2);
        priority_rr(p, 2, 2, NULL);
        expect("B start", p[1].start_time, 0);
        expect("B completion (keeps the CPU while it is top priority)", p[1].completion, 4);
        expect("A start", p[0].start_time, 4);
        expect("A completion", p[0].completion, 8);
        free(p);
    }

    /* ---- Test 3: all the same priority is plain Round Robin ---- */
    printf("\nTest 3: A(5), B(3), same priority, quantum 2 (plain RR)\n");
    {
        Process in[] = {make(1, "A", 0, 5, 3), make(2, "B", 0, 3, 3)};
        Process *p = clone_processes(in, 2);
        priority_rr(p, 2, 2, NULL);
        expect("A completion", p[0].completion, 8);
        expect("B completion", p[1].completion, 7);
        expect("A waiting", p[0].waiting, 3);
        expect("B waiting", p[1].waiting, 4);
        expect("A response", p[0].response, 0);
        expect("B response", p[1].response, 2);
        free(p);
    }

    /* ---- Test 4: a higher-priority arrival waits for the slice boundary ---- */
    printf("\nTest 4: A(arr 0, burst 6, pri 1), B(arr 3, burst 2, pri 5), quantum 2\n");
    printf("        B arrives at 3, in the middle of A's slice 2-4, so B starts at 4\n");
    {
        Process in[] = {make(1, "A", 0, 6, 1), make(2, "B", 3, 2, 5)};
        Process *p = clone_processes(in, 2);
        priority_rr(p, 2, 2, NULL);
        expect("B start (slice boundary, not 3)", p[1].start_time, 4);
        expect("B completion", p[1].completion, 6);
        expect("B waiting", p[1].waiting, 1);
        expect("A completion", p[0].completion, 8);
        expect("A waiting", p[0].waiting, 2);
        free(p);
    }

    /* ---- Test 5: a lower-priority arrival never interrupts ---- */
    printf("\nTest 5: A(arr 0, burst 4, pri 5), B(arr 1, burst 2, pri 1), quantum 2\n");
    {
        Process in[] = {make(1, "A", 0, 4, 5), make(2, "B", 1, 2, 1)};
        Process *p = clone_processes(in, 2);
        priority_rr(p, 2, 2, NULL);
        expect("A completion", p[0].completion, 4);
        expect("B start", p[1].start_time, 4);
        expect("B completion", p[1].completion, 6);
        expect("B waiting", p[1].waiting, 3);
        free(p);
    }

    /* ---- Test 6: single process ---- */
    printf("\nTest 6: single process (burst 5, quantum 2)\n");
    {
        Process in[] = {make(1, "A", 0, 5, 1)};
        Process *p = clone_processes(in, 1);
        priority_rr(p, 1, 2, NULL);
        expect("completion", p[0].completion, 5);
        expect("waiting", p[0].waiting, 0);
        expect("response", p[0].response, 0);
        free(p);
    }

    /* ---- Test 7: huge quantum acts like non-preemptive priority ---- */
    printf("\nTest 7: tests/schedule.txt data, quantum 100 (old priority gave 27.50 / 48.75)\n");
    {
        Process in[] = {make(1, "T1", 0, 20, 4), make(2, "T2", 0, 25, 3),
                        make(3, "T3", 0, 25, 3), make(4, "T4", 0, 15, 5)};
        Process *p = clone_processes(in, 4);
        priority_rr(p, 4, 100, NULL);
        expect_avg("avg waiting", avg_waiting(p, 4), 27.50);
        expect_avg("avg turnaround", avg_turnaround(p, 4), 48.75);
        free(p);
    }

    /* ---- Test 8: everyone arrives late ---- */
    printf("\nTest 8: A(arr 5, burst 3), B(arr 7, burst 2), same priority, quantum 2\n");
    {
        Process in[] = {make(1, "A", 5, 3, 1), make(2, "B", 7, 2, 1)};
        Process *p = clone_processes(in, 2);
        priority_rr(p, 2, 2, NULL);
        expect("A start (clock must jump to 5)", p[0].start_time, 5);
        expect("B start", p[1].start_time, 7);
        expect("B completion", p[1].completion, 9);
        expect("A completion", p[0].completion, 10);
        expect("A waiting", p[0].waiting, 2);
        free(p);
    }

    /* ---- Test 9: idle gaps after processes finish, arrivals out of array order ---- */
    printf("\nTest 9: A(arr 0, burst 2), B(arr 10, burst 3), C(arr 6, burst 1), quantum 2\n");
    {
        Process in[] = {make(1, "A", 0, 2, 1), make(2, "B", 10, 3, 1), make(3, "C", 6, 1, 1)};
        Process *p = clone_processes(in, 3);
        priority_rr(p, 3, 2, NULL);
        expect("A completion", p[0].completion, 2);
        expect("C start (jump to earliest arrival 6)", p[2].start_time, 6);
        expect("C completion", p[2].completion, 7);
        expect("B start", p[1].start_time, 10);
        expect("B completion", p[1].completion, 13);
        free(p);
    }

    /* ---- Test 10: originals untouched ---- */
    printf("\nTest 10: originals untouched\n");
    {
        Process in[] = {make(1, "A", 0, 5, 5), make(2, "B", 0, 3, 5)};
        Process *p = clone_processes(in, 2);
        priority_rr(p, 2, 2, NULL);
        expect("original A burst", in[0].burst, 5);
        expect("original A remaining", in[0].remaining, 0);
        expect("original B finished", in[1].finished, 0);
        free(p);
    }

#ifdef STRICT_QUEUE_ORDER
    /* ---- Test 11: real ready-queue order among equal priorities ----
     * P0 and P2 both arrive at time 3 while P1 is running. A queue puts P0
     * ahead of P2 (arrival order, then input order). A circular scan reaches
     * P2 first because it follows P1 in the array. */
    printf("\nTest 11: ready-queue order among equal priorities (needs a real queue)\n");
    {
        Process in[] = {make(1, "P0", 3, 6, 1), make(2, "P1", 1, 6, 1), make(3, "P2", 3, 3, 1)};
        Process *p = clone_processes(in, 3);
        priority_rr(p, 3, 1);
        expect("P2 completion", p[2].completion, 11);
        expect("P1 completion", p[1].completion, 14);
        expect("P0 completion", p[0].completion, 16);
        free(p);
    }
#else
    printf("\nTest 11 skipped (queue-order test). Compile with -DSTRICT_QUEUE_ORDER to run it.\n");
#endif

    printf("\n%s (%d failure%s)\n", failures == 0 ? "ALL TESTS PASSED" : "SOME TESTS FAILED",
           failures, failures == 1 ? "" : "s");
    return failures == 0 ? 0 : 1;
}
