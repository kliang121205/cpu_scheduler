/*
File: driver.c
Purpose: Reads tasks from a text file and hands them to the scheduler.

Input format, one task per line:
    name,priority,burst
Example:
    T1,4,20

Usage:
    ./fcfs schedule.txt
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "task.h"
#include "list.h"
#include "schedulers.h"

#define LINE_SIZE 100
#define NAME_SIZE 50

int main(int argc, char *argv[])
{
    /* 1. Check the command line: we need exactly one filename. */
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <task_file>\n", argv[0]);
        return 1;
    }

    /* 2. Open the file and check that it actually opened. */
    FILE *in = fopen(argv[1], "r");
    if (in == NULL) {
        perror("Could not open task file");
        return 1;
    }

    char line[LINE_SIZE];
    int line_number = 0;
    int tasks_added = 0;

    while (fgets(line, sizeof(line), in) != NULL) {
        line_number++;

        char name_buf[NAME_SIZE];
        int priority;
        int burst;

        /* 3. sscanf returns how many fields it filled in.
              If it is not 3, the line is malformed, so we skip it
              instead of crashing. %49[^,] means: read up to 49
              characters that are not a comma (prevents overflow). */
        if (sscanf(line, " %49[^,],%d,%d", name_buf, &priority, &burst) != 3) {
            fprintf(stderr, "Line %d skipped: expected name,priority,burst\n",
                    line_number);
            continue;
        }

        /* 4. Basic validation. */
        if (burst <= 0) {
            fprintf(stderr, "Line %d skipped: burst must be positive\n",
                    line_number);
            continue;
        }

        /* 5. add() stores the pointer it is given, so each task needs
              its own permanent copy of the name. name_buf is reused on
              every loop pass, so we cannot pass it directly. */
        char *name = malloc(strlen(name_buf) + 1);
        if (name == NULL) {
            fprintf(stderr, "Out of memory\n");
            fclose(in);
            return 1;
        }
        strcpy(name, name_buf);

        add(name, priority, burst);
        tasks_added++;
    }

    fclose(in);

    if (tasks_added == 0) {
        fprintf(stderr, "No valid tasks found in %s\n", argv[1]);
        return 1;
    }

    /* 6. Run the scheduler once all tasks are loaded. */
    schedule();

    return 0;
}
