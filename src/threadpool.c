#include "threadpool.h"
#include <stdlib.h>

extern void* worker_thread(void *);

void threadpool_init(threadpool_t *pool, int num_threads) {

    pool->num_threads = num_threads;
    pool->stop = 0;

    queue_init(&pool->queue);

    pool->threads = malloc(sizeof(pthread_t) * num_threads);

    for (int i = 0; i < num_threads; i++)
        pthread_create(&pool->threads[i], NULL, worker_thread, pool);
}

void threadpool_submit(threadpool_t *pool,
                       void (*function)(void *),
                       void *arg,
                       int priority) {

    task_t *task = malloc(sizeof(task_t));

    task->function = function;
    task->arg = arg;
    task->priority = priority;
    task->next = NULL;

    enqueue(&pool->queue, task);
}

void threadpool_destroy(threadpool_t *pool) {

    pool->stop = 1;

    for (int i = 0; i < pool->num_threads; i++)
        pthread_join(pool->threads[i], NULL);

    free(pool->threads);
}
