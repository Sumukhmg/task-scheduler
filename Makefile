CC = gcc
CFLAGS = -O2 -pthread

SRC = src/scheduler.c \
      src/worker.c \
      src/work_steal_deque.c \
      src/future.c

SCHED_SRC = src/main.c $(SRC)

BENCH_SRC = benchmarks/benchmark.c $(SRC)

all: scheduler benchmark

scheduler:
	$(CC) $(CFLAGS) -o scheduler $(SCHED_SRC)

benchmark:
	$(CC) $(CFLAGS) -o benchmark $(BENCH_SRC)

clean:
	rm -f scheduler benchmark
