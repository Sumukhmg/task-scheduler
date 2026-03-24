#ifndef TASK_QUEUE_H
#define TASK_QUEUE_H

#include <pthread.h>

typedef struct task {
    void (*function)(void *);
    void *arg;
    int priority;
    struct task *next;
} task_t;

typedef struct task_queue {
    task_t *head;
    pthread_mutex_t lock;
} task_queue_t;

void queue_init(task_queue_t *q);
void enqueue(task_queue_t *q, task_t *task);
task_t* dequeue(task_queue_t *q);

#endif
