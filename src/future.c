#include "future.h"

void future_init(future_t *f)
{
    f->completed = 0;

    pthread_mutex_init(&f->mutex, NULL);
    pthread_cond_init(&f->cond, NULL);
}

void future_set(future_t *f, void *result)
{
    pthread_mutex_lock(&f->mutex);

    f->result = result;
    f->completed = 1;

    pthread_cond_signal(&f->cond);

    pthread_mutex_unlock(&f->mutex);
}

void *future_get(future_t *f)
{
    pthread_mutex_lock(&f->mutex);

    while (!f->completed)
        pthread_cond_wait(&f->cond, &f->mutex);

    void *res = f->result;

    pthread_mutex_unlock(&f->mutex);

    return res;
}
