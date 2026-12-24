#include <stdio.h>
#include <stdlib.h>
#include "gantt.h"
#include "metrics.h"
#include "process.h"
#include "compare.h"
#include "schedule_fcfs.h"
#include "schedule_sjf.h"
#include "schedule_priority.h"
#include "schedule_rr.h"
#include "schedule_priority_rr.h"
#include "math.h"

typedef struct
{
    double time;
    int quantum;
} MinResult;

double metric_value(const Metrics *m, MetricId id)
{
    switch (id)
    {
    case M_WAITING:
        return m->avg_waiting;
    case M_TURNAROUND:
        return m->avg_turnaround;
    case M_RESPONSE:
        return m->avg_response;
    case M_UTILIZATION:
        return m->cpu_utilization;
    case M_THROUGHPUT:
        return m->throughput;
    case M_COUNT:
        break;
    }
    return 0.0;
}
int is_better(MetricId id, double a, double b)
{
    switch (id)
    {
    case M_WAITING:
        if (a < b)
        {
            return 1;
        }
        return 0;
    case M_TURNAROUND:
        if (a < b)
        {
            return 1;
        }
        return 0;
    case M_RESPONSE:
        if (a < b)
        {
            return 1;
        }
        return 0;
    case M_UTILIZATION:
        if (a > b)
        {
            return 1;
        }
        return 0;
    case M_THROUGHPUT:
        if (a > b)
        {
            return 1;
        }
        return 0;
    case M_COUNT:
        break;
    }
    return 0;
}
void compare_all(const Process *p, int n)
{
    enum
    {
        NUM = 9
    };

    const char *algnames[NUM] = {
        "First Come First Serve", "Shortest Job First", "Priority",
        "Round Robin (Min turnaround)", "Round Robin (Min response)",
        "Round Robin (Min waiting)", "Round Robin with Priority (Min turnaround)",
        "Round Robin with Priority (Min response)", "Round Robin with Priority (Min waiting)"};

    Metrics results[NUM];
    Timeline tl;
    Process *copy;

    void (*algorithms[3])(Process *, int, Timeline *) = {
        fcfs,
        sjf,
        priority,
    };

    /* ---- FCFS, SJF, Priority ---- */
    for (int i = 0; i < (int)(sizeof(algorithms) / sizeof(algorithms[0])); i++)
    {
        copy = clone_processes(p, n);
        if (copy == NULL)
            return;
        timeline_init(&tl);

        algorithms[i](copy, n, &tl);
        results[i] = compute_metrics(copy, n);

        printf("\n=== %s ===\n", algnames[i]);
        chart_print(&tl, copy, n);

        timeline_free(&tl);
        free(copy);
    }

    int max_burst = 0;
    for (int i = 0; i < n; i++)
        if (p[i].burst > max_burst)
            max_burst = p[i].burst;

    MinResult min_turnaround, min_response, min_waiting;

    /* ---- search: best quantum for Round Robin ---- */
    min_turnaround = (MinResult){0, 1};
    min_response = (MinResult){0, 1};
    min_waiting = (MinResult){0, 1};

    for (int q = 1; q <= max_burst; q++)
    {
        copy = clone_processes(p, n);
        if (copy == NULL)
            return;
        rr(copy, n, q, NULL);
        Metrics m = compute_metrics(copy, n);
        free(copy);

        if (q == 1 || m.avg_turnaround < min_turnaround.time)
        {
            min_turnaround.time = m.avg_turnaround;
            min_turnaround.quantum = q;
        }
        if (q == 1 || m.avg_response < min_response.time)
        {
            min_response.time = m.avg_response;
            min_response.quantum = q;
        }
        if (q == 1 || m.avg_waiting < min_waiting.time)
        {
            min_waiting.time = m.avg_waiting;
            min_waiting.quantum = q;
        }
    }

    /* ---- Round Robin: min turnaround ---- */
    copy = clone_processes(p, n);
    if (copy == NULL)
        return;
    timeline_init(&tl);
    rr(copy, n, min_turnaround.quantum, &tl);
    results[3] = compute_metrics(copy, n);
    printf("\n=== %s, quantum %d ===\n", algnames[3], min_turnaround.quantum);
    chart_print(&tl, copy, n);
    timeline_free(&tl);
    free(copy);

    /* ---- Round Robin: min response ---- */
    copy = clone_processes(p, n);
    if (copy == NULL)
        return;
    timeline_init(&tl);
    rr(copy, n, min_response.quantum, &tl);
    results[4] = compute_metrics(copy, n);
    printf("\n=== %s, quantum %d ===\n", algnames[4], min_response.quantum);
    chart_print(&tl, copy, n);
    timeline_free(&tl);
    free(copy);

    /* ---- Round Robin: min waiting ---- */
    copy = clone_processes(p, n);
    if (copy == NULL)
        return;
    timeline_init(&tl);
    rr(copy, n, min_waiting.quantum, &tl);
    results[5] = compute_metrics(copy, n);
    printf("\n=== %s, quantum %d ===\n", algnames[5], min_waiting.quantum);
    chart_print(&tl, copy, n);
    timeline_free(&tl);
    free(copy);

    /* ---- search: best quantum for Priority + Round Robin ---- */
    min_turnaround = (MinResult){0, 1};
    min_response = (MinResult){0, 1};
    min_waiting = (MinResult){0, 1};

    for (int q = 1; q <= max_burst; q++)
    {
        copy = clone_processes(p, n);
        if (copy == NULL)
            return;
        priority_rr(copy, n, q, NULL);
        Metrics m = compute_metrics(copy, n);
        free(copy);

        if (q == 1 || m.avg_turnaround < min_turnaround.time)
        {
            min_turnaround.time = m.avg_turnaround;
            min_turnaround.quantum = q;
        }
        if (q == 1 || m.avg_response < min_response.time)
        {
            min_response.time = m.avg_response;
            min_response.quantum = q;
        }
        if (q == 1 || m.avg_waiting < min_waiting.time)
        {
            min_waiting.time = m.avg_waiting;
            min_waiting.quantum = q;
        }
    }

    /* ---- Priority + RR: min turnaround ---- */
    copy = clone_processes(p, n);
    if (copy == NULL)
        return;
    timeline_init(&tl);
    priority_rr(copy, n, min_turnaround.quantum, &tl);
    results[6] = compute_metrics(copy, n);
    printf("\n=== %s, quantum %d ===\n", algnames[6], min_turnaround.quantum);
    chart_print(&tl, copy, n);
    timeline_free(&tl);
    free(copy);

    /* ---- Priority + RR: min response ---- */
    copy = clone_processes(p, n);
    if (copy == NULL)
        return;
    timeline_init(&tl);
    priority_rr(copy, n, min_response.quantum, &tl);
    results[7] = compute_metrics(copy, n);
    printf("\n=== %s, quantum %d ===\n", algnames[7], min_response.quantum);
    chart_print(&tl, copy, n);
    timeline_free(&tl);
    free(copy);

    /* ---- Priority + RR: min waiting ---- */
    copy = clone_processes(p, n);
    if (copy == NULL)
        return;
    timeline_init(&tl);
    priority_rr(copy, n, min_waiting.quantum, &tl);
    results[8] = compute_metrics(copy, n);
    printf("\n=== %s, quantum %d ===\n", algnames[8], min_waiting.quantum);
    chart_print(&tl, copy, n);
    timeline_free(&tl);
    free(copy);

    /* ---- comparison table ---- */
    printf("\n%-44s %8s %8s %8s %8s %8s\n", "Algorithm", "Wait", "Turn", "Resp", "CPU%", "Thru");
    for (int i = 0; i < NUM; i++)
        printf("%-44s %8.2f %8.2f %8.2f %8.2f %8.4f\n", algnames[i],
               results[i].avg_waiting, results[i].avg_turnaround, results[i].avg_response,
               results[i].cpu_utilization, results[i].throughput);

    MetricId types[] = {
        M_WAITING,
        M_TURNAROUND,
        M_RESPONSE,
        M_UTILIZATION,
        M_THROUGHPUT,
    };

    static const char *metric_names[M_COUNT] = {
        "Average waiting time",    /* M_WAITING */
        "Average turnaround time", /* M_TURNAROUND */
        "Average response time",   /* M_RESPONSE */
        "CPU utilization",         /* M_UTILIZATION */
        "Throughput"               /* M_THROUGHPUT */
    };

    for (int i = 0; i < M_COUNT; i++)
    {
        int best = 0; /* fresh start for each metric */

        for (int k = 0; k < NUM; k++)
        {
            double v = metric_value(&results[k], types[i]);
            double b = metric_value(&results[best], types[i]);

            if (is_better(types[i], v, b)) /* this metric, not types[0] */
                best = k;                  /* k = algorithm, i = metric */
        }

        double best_v = metric_value(&results[best], types[i]);

        int count = 0;        /* how many tie with the best */
        int tie_indices[NUM]; /* store indices of algorithms that tie */

        for (int k = 0; k < NUM; k++)
        {
            double v = metric_value(&results[k], types[i]);

            if (fabs(v - best_v) <= 0.005)
            {
                tie_indices[count] = k;
                count++;
            }
        }

        if (count > 1)
        {
            printf("\n  Tied for best %s:\n", metric_names[types[i]]); /* which metric is being tested */
            for (int t = 0; t < count; t++)
                printf("    - %s (%.2f)\n", algnames[tie_indices[t]],
                       metric_value(&results[tie_indices[t]], types[i])); /* one line per algorithm */
        }

        else
        {
            printf("\nBest by %s: %s (%.2f)\n", metric_names[types[i]], algnames[best],
                   metric_value(&results[best], types[i]));
        }
    }
}