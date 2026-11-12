# Builds one executable per scheduling algorithm.
# Each schedule_*.c defines add() and schedule(), so they cannot be
# linked into the same program yet. That is why there is one binary each.

CC      = gcc
CFLAGS  = -Wall -Wextra -g -Iinclude
COMMON  = src/cpu.c src/list.c src/driver.c

ALGOS   = fcfs sjf priority rr priority_rr
BINS    = $(addprefix bin/,$(ALGOS))

all: $(BINS)

bin/%: src/schedule_%.c $(COMMON) include/*.h | bin
	$(CC) $(CFLAGS) $< $(COMMON) -o $@

bin:
	mkdir -p bin

clean:
	rm -rf bin

.PHONY: all clean
