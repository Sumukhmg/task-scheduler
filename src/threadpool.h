#ifndef THREADPOOL_H
#define THREADPOOL_H

#include "task_queue.h"

typedef struct threadpool {
    pthread_t *threads;
    int num_threads;
    task_queue_t queue;
    int stop;
} threadpool_t;

void threadpool_init(threadpool_t *pool, int num_threads);
void threadpool_submit(threadpool_t *pool, void (*function)(void *), void *arg, int priority);
void threadpool_destroy(threadpool_t *pool);

#endif
