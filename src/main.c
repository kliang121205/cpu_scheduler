#include <stdio.h>
#include <stdlib.h>
#include "input.h"
#include "process.h"
#include "compare.h"

int main(int argc, char *argv[])
{
    FILE *in = stdin;

    if (argc > 1)
    {
        in = fopen(argv[1], "r");
        if (in == NULL)
        {
            perror(argv[1]);
            return 1;
        }
    }
    else
    {
        printf("Enter processes (name arrival burst priority), blank line to finish:\n");
    }

    Process *procs = NULL;
    int n = read_processes(in, &procs);

    if (in != stdin)
    {
        fclose(in);
    }

    if (n < 0)
    {
        printf("Process File error.\n");
        return 1;
    }

    if (n == 0)
    {
        printf("No processes entered.\n");
        free(procs);
        return 1;
    }

    compare_all(procs, n);
    free(procs);
    return 0;
}