# CPU scheduling simulator.
#   make          builds bin/sim
#   make test     builds and runs every test in tests/
#   make clean    removes bin/

CC      = gcc
CFLAGS  = -Wall -Wextra -g -fsanitize=address,undefined -Iinclude
LDLIBS  = -lm

# everything except main.c and input.c (shared by the program and the tests)
CORE = src/process.c src/gantt.c src/metrics.c src/compare.c \
       src/schedule_fcfs.c src/schedule_sjf.c src/schedule_priority.c \
       src/schedule_rr.c src/schedule_priority_rr.c

TESTS    = fcfs sjf rr priority priority_rr compare metrics
TESTBINS = $(addprefix bin/test_,$(TESTS))

all: bin/sim

bin/sim: src/main.c src/input.c $(CORE) include/*.h | bin
	$(CC) $(CFLAGS) src/main.c src/input.c $(CORE) -o $@ $(LDLIBS)

bin/test_%: tests/test_%.c $(CORE) include/*.h | bin
	$(CC) $(CFLAGS) $< $(CORE) -o $@ $(LDLIBS)

test: $(TESTBINS)
	@for t in $(TESTBINS); do echo "=== $$t"; ./$$t || exit 1; done

bin:
	mkdir -p bin

clean:
	rm -rf bin

.PHONY: all test clean
