#define _GNU_SOURCE

#include <stdlib.h>
#include <pthread.h>
#include <sched.h>

#include "scheduler.h"
#include "work_steal_deque.h"


void scheduler_init(scheduler_t *sched, int workers)
{
    sched->num_workers = workers;
    sched->shutdown = 0;

    sched->workers = malloc(sizeof(worker_t) * workers);

    for (int i = 0; i < workers; i++) {

        worker_t *w = &sched->workers[i];

        w->id = i;
        w->sched = sched;

        ws_deque_init(&w->deque);

        pthread_create(&w->thread, NULL, worker_loop, w);

        /* pin worker to CPU */
        cpu_set_t cpuset;
        CPU_ZERO(&cpuset);
        CPU_SET(i, &cpuset);

        pthread_setaffinity_np(
            w->thread,
            sizeof(cpu_set_t),
            &cpuset
        );
    }
}


void scheduler_submit(
    scheduler_t *sched,
    void (*func)(void *),
    void *arg,
    int priority)
{
    task_t task;

    task.func = (void *(*)(void *))func;
    task.arg = arg;
    task.future = NULL;

    int worker = rand() % sched->num_workers;

    ws_push_bottom(
        &sched->workers[worker].deque,
        task
    );
}


future_t *scheduler_submit_future(
    scheduler_t *sched,
    void *(*func)(void *),
    void *arg)
{
    future_t *f = malloc(sizeof(future_t));

    future_init(f);

    task_t task;

    task.func = func;
    task.arg = arg;
    task.future = f;

    int worker = rand() % sched->num_workers;

    ws_push_bottom(
        &sched->workers[worker].deque,
        task
    );

    return f;
}


void scheduler_shutdown(scheduler_t *sched)
{
    sched->shutdown = 1;

    for (int i = 0; i < sched->num_workers; i++) {

        pthread_join(
            sched->workers[i].thread,
            NULL
        );
    }

    free(sched->workers);
}
