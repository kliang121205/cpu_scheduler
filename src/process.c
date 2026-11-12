#include <stdlib.h>
#include <string.h>
#include "process.h"

void reset_runtime(Process *p, int n)
{
    for (int i = 0; i < n; i++) {
        p[i].remaining  = p[i].burst;
        p[i].start_time = -1;
        p[i].finished   = 0;
        p[i].completion = 0;
        p[i].turnaround = 0;
        p[i].waiting    = 0;
        p[i].response   = 0;
    }
}

Process *clone_processes(const Process *src, int n)
{
    if (n <= 0) return NULL;

    Process *copy = malloc((size_t)n * sizeof(Process));
    if (copy == NULL) return NULL;

    /* Safe because Process contains no pointers. */
    memcpy(copy, src, (size_t)n * sizeof(Process));
    return copy;
}