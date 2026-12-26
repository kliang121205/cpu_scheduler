# CPU Scheduling Simulator

A command-line CPU scheduling simulator written in C. It runs the same set of processes through several scheduling algorithms, draws a Gantt chart for each run, and compares the results so you can see which algorithm does best for each metric.

## Features

- **Algorithms:** First Come First Serve (FCFS), Shortest Job First (SJF, non-preemptive), Priority (preemptive), Round Robin (RR), and Priority with Round Robin among equal priorities.
- **Per-process results:** completion, turnaround, waiting and response time.
- **Summary metrics:** average waiting, turnaround and response time, CPU utilization, and throughput.
- **Fair comparison:** every algorithm runs on its own copy of the input, so one run never affects another.
- **Best quantum search:** for Round Robin and Priority+RR, the program tries every quantum from 1 up to the longest burst and reports the best one for turnaround, response and waiting time.
- **Best algorithm per metric:** names the winner for each metric (lower is better for times, higher is better for utilization and throughput) and lists every algorithm that ties.
- **Gantt charts** printed as text, including idle gaps.

## Build and run

```
make            # builds bin/sim
./bin/sim       # type the processes, finish with a blank line
./bin/sim tests/processes.txt   # or read them from a file
make test       # builds and runs the unit tests
make clean      # removes bin/
```

Requires `gcc` and `make`. The build uses `-fsanitize=address,undefined`, so memory errors are reported at runtime.

## Input format

One process per line: `name arrival burst priority`. A blank line ends the input.

```
P1 0 8 2
P2 1 4 3
P3 2 9 1
P4 3 5 4
```

- `arrival` must be 0 or more, and `burst` must be at least 1.
- A **higher priority number means higher priority**.
- Lines that cannot be read are reported and skipped.

## Example output

Gantt chart for FCFS on the input above:

```
|P1    |P2    |P3    |P4    |
0      8      12     21     26
```

Comparison table (excerpt):

```
Algorithm                                        Wait     Turn     Resp     CPU%     Thru
First Come First Serve                           8.75    15.25     8.75   100.00   0.1538
Shortest Job First                               7.75    14.25     7.75   100.00   0.1538
Priority                                         7.25    13.75     3.75   100.00   0.1538
Round Robin (Min response)                      12.75    19.25     0.00   100.00   0.1538
```

Followed by the best algorithm for each metric, for example:

```
Best by Average response time: Round Robin (Min response) (0.00)
```

## How the metrics are computed

- turnaround = completion - arrival
- waiting = turnaround - burst
- response = first start - arrival
- CPU utilization = busy time / total time x 100, where total time = last completion - first arrival
- throughput = number of processes / total time

## Assumptions and limitations

- Context switches cost no time.
- Priority scheduling is preemptive. With Priority+RR, the scheduler decides at slice boundaries (end of a quantum or when a process finishes), so a higher-priority arrival waits for the current slice to end.
- Ties between equal candidates go to the process listed first in the input.
- Round Robin picks the next process by scanning the input order circularly, not by a true arrival-order ready queue, so the order can differ from a textbook queue when several processes arrive at the same moment.
- No SRTF and no non-preemptive Priority.
- Because every algorithm finishes the same total work, CPU utilization and throughput are usually identical across algorithms for the same input, so they tie.

## Project layout

```
include/   headers (process, gantt, metrics, compare, input, schedule_*)
src/       implementation (main, input, compare, gantt, metrics, process, schedule_*)
tests/     self-checking unit tests and sample inputs
Makefile
```

## Tests

`make test` runs self-checking tests for each algorithm (hand-solved cases, idle gaps, late arrivals, ties, single process), the Gantt timeline recorder, and the comparison code. The comparison test also checks that the original process array is never modified.
