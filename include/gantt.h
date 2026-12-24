#ifndef GANTT_H
#define GANTT_H

#include "process.h"

typedef struct
{
    int pid;
    int start_time;
    int end_time;
} Segment;

typedef struct
{
    int count;
    int capacity;
    Segment *segments;
} Timeline;

void timeline_init(Timeline *tl);
void timeline_free(Timeline *tl);
void timeline_add(Timeline *tl, int pid, int start, int end);
void timeline_print(const Timeline *tl, const Process *p, int n);
void chart_print(const Timeline *tl, const Process *p, int n);

#endif