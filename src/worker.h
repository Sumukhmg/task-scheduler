#ifndef WORKER_H
#define WORKER_H

#include <pthread.h>
#include "work_steal_deque.h"

struct scheduler;

typedef struct worker {

    pthread_t thread;

    int id;

    ws_deque_t deque;

    struct scheduler *sched;

} worker_t;

void *worker_loop(void *arg);

#endif
