#include "gantt.h"
#include <stdio.h>
#include <stdlib.h>
#include "metrics.h"
#include "schedule_fcfs.h"
#include "schedule_priority.h"
#include "schedule_rr.h"
#include "schedule_sjf.h"
#include "schedule_rr.h"
#include "schedule_priority_rr.h"

#define CELL 7
#define PER_ROW 10

void timeline_init(Timeline *tl)
{
    tl->count = 0;
    tl->capacity = 0;
    tl->segments = NULL;
}

void timeline_free(Timeline *tl)
{
    free(tl->segments);
    tl->count = 0;
    tl->capacity = 0;
    tl->segments = NULL;
}

void timeline_add(Timeline *tl, int pid, int start, int end)
{

    if (tl->count > 0 && pid == tl->segments[tl->count - 1].pid &&
        tl->segments[tl->count - 1].end_time == start)
    {
        tl->segments[tl->count - 1].end_time = end;
        return;
    }

    if (tl->count == tl->capacity)
    {
        int temp_capacity = tl->capacity == 0 ? 8 : tl->capacity * 2;
        Segment *temp = realloc(tl->segments, temp_capacity * sizeof(Segment));
        if (temp == NULL)
        {
            fprintf(stderr, "Failed to allocate memory for timeline segments\n");
            return;
        }
        tl->segments = temp;
        tl->capacity = temp_capacity;
    }
    tl->segments[tl->count].pid = pid;
    tl->segments[tl->count].start_time = start;
    tl->segments[tl->count].end_time = end;
    tl->count++;
}

static const char *name_of(int pid, const Process *p, int n)
{
    if (pid == -1)
        return "idle";
    for (int i = 0; i < n; i++)
        if (p[i].pid == pid)
            return p[i].name;
    return "?";
}

void chart_print(const Timeline *tl, const Process *p, int n)
{
    if (tl == NULL || tl->count == 0)
    {
        printf("(empty timeline)\n");
        return;
    }

    for (int first = 0; first < tl->count; first += PER_ROW)
    {
        int last = first + PER_ROW;
        if (last > tl->count)
            last = tl->count;

        for (int i = first; i < last; i++)
            printf("|%-*.*s", CELL - 1, CELL - 1, name_of(tl->segments[i].pid, p, n));
        printf("|\n");

        for (int i = first; i < last; i++)
            printf("%-*d", CELL, tl->segments[i].start_time);
        printf("%d\n\n", tl->segments[last - 1].end_time);
    }
}