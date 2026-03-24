#ifndef WS_DEQUE_H
#define WS_DEQUE_H

#include <stdatomic.h>

#define DEQUE_SIZE 1024
#include "future.h"
typedef struct {

    void *(*func)(void *);

    void *arg;

    future_t *future;

} task_t;

typedef struct {

    atomic_int top;
    atomic_int bottom;

    task_t buffer[DEQUE_SIZE];

} ws_deque_t;

void ws_deque_init(ws_deque_t *dq);
void ws_push_bottom(ws_deque_t *dq, task_t task);
int ws_pop_bottom(ws_deque_t *dq, task_t *task);
int ws_steal_top(ws_deque_t *dq, task_t *task);

#endif
