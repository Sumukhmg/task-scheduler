#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "worker.h"
#include "future.h"

typedef struct scheduler {

    int num_workers;

    worker_t *workers;

    int shutdown;

} scheduler_t;


/* initialize scheduler */
void scheduler_init(scheduler_t *sched, int workers);


/* simple fire-and-forget task */
void scheduler_submit(
    scheduler_t *sched,
    void (*func)(void *),
    void *arg,
    int priority
);


/* task that returns a result through future */
future_t *scheduler_submit_future(
    scheduler_t *sched,
    void *(*func)(void *),
    void *arg
);


/* stop workers */
void scheduler_shutdown(scheduler_t *sched);

#endif
