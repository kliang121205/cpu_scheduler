#ifndef INPUT_H
#define INPUT_H

#include <stdio.h>
#include "process.h"

int parse_process_line(const char *line, Process *out);
int read_processes(FILE *in, Process **out);   /* returns how many processes, or -1 on error */

#endif