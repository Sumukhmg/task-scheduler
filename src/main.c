#include <stdio.h>
#include <stdlib.h>

#include "scheduler.h"
#include "future.h"

/* task that returns square */
void *compute_square(void *arg)
{
    int x = *(int *)arg;

    int *result = malloc(sizeof(int));
    *result = x * x;

    free(arg);

    return result;
}

int main()
{
    scheduler_t sched;

    scheduler_init(&sched, 4);

    future_t *futures[10];

    /* submit tasks */
    for (int i = 0; i < 10; i++) {

        int *arg = malloc(sizeof(int));
        *arg = i;

        futures[i] = scheduler_submit_future(
            &sched,
            compute_square,
            arg
        );
    }

    /* retrieve results */
    for (int i = 0; i < 10; i++) {

        int *res = future_get(futures[i]);

        printf("Result %d\n", *res);

        free(res);
        free(futures[i]);
    }

    scheduler_shutdown(&sched);

    return 0;
}
