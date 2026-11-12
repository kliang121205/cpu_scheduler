#ifndef PROCESS_H
#define PROCESS_H

#define NAME_LEN 16

/*
 * One process. No pointers inside, so copying the struct (or a whole
 * array of them with memcpy) is automatically a deep copy.
 */
typedef struct {
    /* ---- input: set once, never changed by an algorithm ---- */
    int  pid;
    char name[NAME_LEN];   /* text stored inside the struct, not a char * */
    int  arrival;
    int  burst;
    int  priority;         /* higher number = higher priority */

    /* ---- working state: changes while an algorithm runs ---- */
    int  remaining;        /* CPU time still needed (SRTF, RR use this) */
    int  start_time;       /* first time on CPU, -1 = has not run yet */
    int  finished;         /* 0 = still needs the CPU, 1 = done */

    /* ---- results: filled in when the process finishes ---- */
    int  completion;
    int  turnaround;       /* completion - arrival */
    int  waiting;          /* turnaround - burst */
    int  response;         /* start_time - arrival */
} Process;

/* Reset working state and results so an algorithm starts from a clean slate. */
void reset_runtime(Process *p, int n);

/* Return a new heap copy of src[0..n-1]. Caller must free() it. NULL on failure. */
Process *clone_processes(const Process *src, int n);

#endif