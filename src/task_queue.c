#include "task_queue.h"
#include <stdlib.h>

void queue_init(task_queue_t *q) {
    q->head = NULL;
    pthread_mutex_init(&q->lock, NULL);
}

void enqueue(task_queue_t *q, task_t *task) {
    pthread_mutex_lock(&q->lock);

    if (!q->head || task->priority > q->head->priority) {
        task->next = q->head;
        q->head = task;
    } else {
        task_t *curr = q->head;
        while (curr->next && curr->next->priority >= task->priority)
            curr = curr->next;

        task->next = curr->next;
        curr->next = task;
    }

    pthread_mutex_unlock(&q->lock);
}

task_t* dequeue(task_queue_t *q) {
    pthread_mutex_lock(&q->lock);

    task_t *task = q->head;
    if (task)
        q->head = task->next;

    pthread_mutex_unlock(&q->lock);
    return task;
}
