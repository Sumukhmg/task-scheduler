#include "work_steal_deque.h"

void ws_deque_init(ws_deque_t *dq)
{
    atomic_store(&dq->top, 0);
    atomic_store(&dq->bottom, 0);
}

void ws_push_bottom(ws_deque_t *dq, task_t task)
{
    int b = atomic_load(&dq->bottom);

    dq->buffer[b % DEQUE_SIZE] = task;

    atomic_thread_fence(memory_order_release);

    atomic_store(&dq->bottom, b + 1);
}

int ws_pop_bottom(ws_deque_t *dq, task_t *task)
{
    int b = atomic_load(&dq->bottom) - 1;
    atomic_store(&dq->bottom, b);

    atomic_thread_fence(memory_order_seq_cst);

    int t = atomic_load(&dq->top);

    if (t <= b) {

        *task = dq->buffer[b % DEQUE_SIZE];

        if (t == b) {

            if (!atomic_compare_exchange_strong(
                    &dq->top, &t, t + 1))
                return 0;

            atomic_store(&dq->bottom, b + 1);
        }

        return 1;
    }

    atomic_store(&dq->bottom, b + 1);
    return 0;
}

int ws_steal_top(ws_deque_t *dq, task_t *task)
{
    int t = atomic_load(&dq->top);

    atomic_thread_fence(memory_order_seq_cst);

    int b = atomic_load(&dq->bottom);

    if (t >= b)
        return 0;

    *task = dq->buffer[t % DEQUE_SIZE];

    if (atomic_compare_exchange_strong(&dq->top, &t, t + 1))
        return 1;

    return 0;
}
