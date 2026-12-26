#include "metrics.h"

Metrics compute_metrics(const Process *p, int n)
{

    Metrics m = {0, 0, 0, 0, 0, 0, 0};

    if (n == 0)
    {
        return m;
    }

    m.avg_waiting = 0;
    m.avg_response = 0;
    m.avg_turnaround = 0;
    m.busy_time = 0;
    m.throughput = 0;
    m.total_time = 0;
    m.cpu_utilization = 0;

    double max_completion = 0;
    double min_arrival = p[0].arrival;

    for (int i = 0; i < n; i++)
    {
        if (p[i].arrival < min_arrival)
        {
            min_arrival = p[i].arrival;
        }

        if (p[i].completion > max_completion)
        {
            max_completion = p[i].completion;
        }

        m.avg_waiting += p[i].waiting;
        m.avg_response += p[i].response;
        m.avg_turnaround += p[i].turnaround;
        m.busy_time += p[i].burst;
    }

    m.avg_waiting /= n;
    m.avg_response /= n;
    m.avg_turnaround /= n;
    m.total_time = max_completion - min_arrival;

    if (m.total_time > 0)
    {
        m.cpu_utilization = (m.busy_time / m.total_time) * 100;
        m.throughput = n / m.total_time;
    }

    return m;
}
