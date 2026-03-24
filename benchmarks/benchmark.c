#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "../src/scheduler.h"

#define NUM_TASKS 1000000

void benchmark_task(void *arg)
{
    volatile int x = 0;

    for (int i = 0; i < 1000; i++)
        x += i;
}

void run_test(int workers)
{
    scheduler_t sched;

    clock_t start = clock();

    scheduler_init(&sched, workers);

    for (int i = 0; i < NUM_TASKS; i++)
        scheduler_submit(&sched, benchmark_task, NULL, 0);

    scheduler_shutdown(&sched);

    clock_t end = clock();

    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    double throughput = NUM_TASKS / time_taken;

    printf("%d workers: %.2f tasks/sec\n", workers, throughput);
}

int main()
{
    printf("Scaling Benchmark\n");

    run_test(1);
    run_test(2);
    run_test(4);
    run_test(8);

    return 0;
}
