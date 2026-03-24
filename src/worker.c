#include <unistd.h>

#include "worker.h"
#include "scheduler.h"
#include "future.h"

void *worker_loop(void *arg)
{
    worker_t *self = (worker_t *)arg;
    scheduler_t *sched = self->sched;

    task_t task;

    while (1) {

        /* if scheduler shutting down, exit */
        if (sched->shutdown)
            break;

        /* try local queue first */
        if (ws_pop_bottom(&self->deque, &task)) {

            void *res = task.func(task.arg);

            if (task.future)
                future_set(task.future, res);

            continue;
        }

        /* steal work */
        for (int i = 0; i < sched->num_workers; i++) {

            if (i == self->id)
                continue;

            worker_t *victim = &sched->workers[i];

            if (ws_steal_top(&victim->deque, &task)) {

                void *res = task.func(task.arg);

                if (task.future)
                    future_set(task.future, res);

                break;
            }
        }

        /* avoid busy spinning */
        usleep(50);
    }

    return NULL;
}
