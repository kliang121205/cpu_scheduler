#include "input.h"
#include <string.h>
#include <stdlib.h>

int parse_process_line(const char *line, Process *out)
{
    char name[NAME_LEN];
    int arrival, burst, priority;

    if (sscanf(line, "%15s %d %d %d", name, &arrival, &burst, &priority) != 4)
    {
        return 0;
    }

    if (arrival < 0 || burst < 1)
        return 0;

    memset(out, 0, sizeof *out);
    strcpy(out->name, name);
    out->arrival = arrival;
    out->burst = burst;
    out->priority = priority;
    return 1;
}

int read_processes(FILE *in, Process **out)
{

    char line[128];
    int count = 0;
    int capacity = 0;
    Process *list = NULL;

    while (fgets(line, sizeof line, in) != NULL)
    {
        if (line[0] == '\n')
        {
            break;
        }

        Process p;
        if (!parse_process_line(line, &p))
        {
            printf("Wrong Process format.\n");
            continue;
        }

        if (count == capacity)
        {
            int new_capacity = capacity == 0 ? 8 : capacity * 2;
            Process *new_list = realloc(list, new_capacity * sizeof(Process));
            if (new_list == NULL)
            {
                fprintf(stderr, "Failed to allocate memory for process list\n");
                free(list);
                return -1;
            }
            list = new_list;
            capacity = new_capacity;
        }
        p.pid = count + 1;
        list[count] = p;
        count++;
    }

    *out = list;
    return count;
}